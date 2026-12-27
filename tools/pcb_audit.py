"""Read-only Rev B sensor hub layout checks. Run with KiCad 10's Python."""
import argparse
from collections import defaultdict
from dataclasses import dataclass
from hashlib import sha256
from heapq import heappop, heappush
from itertools import combinations
from math import ceil, dist, inf
from pathlib import Path
import re
import sys

HUB = Path(__file__).resolve().parents[1] / "devices/ble-sensor-node/pcb/tub-sensor-hub"
# Explicit pairings prevent a nearby capacitor on a shared rail masking a bad route.
BYPASS = {
    "U1.8": ["C1"], "U2.10": ["C2"], "U2.6": ["C3", "C4"],
    "U3.5": ["C10"], "U4.4": ["C11"], "U5.5": ["C20"], "U6.5": ["C30"],
    "U7.8": ["C48"], "U8.8": ["C49"], "U9.1": ["C50"], "U9.2": ["C51"],
}
POWER = {"+3V3", "VIN5", "VIN_LINK", "V_USB", "V_BATT", "FB_VIN", "FB_3V3",
         "PWR_VIN_OR", "SW_5V", "SW_5V_L1", "SW_5V_L2", "OW_VCC"}
EDGE = re.compile(r".*_(?:SCL|SDA|PULSE)$|PULSE\d+$|SW_5V_L[12]$")
# Review thresholds, millimetres. Not electrical specifications.
CAP_ROUTE, CAP_VIA, STITCH = 3.0, 1.5, 3.0
POWER_WIDTH, GAP, DETOUR = 0.30, 0.20, 1.6
STEP = 0.05


@dataclass(frozen=True)
class Trace:
    net: str
    side: str
    a: tuple
    b: tuple
    width: float

    @property
    def length(self):
        return dist(self.a, self.b)


def xy(v):
    return v.x / 1e6, v.y / 1e6


def fmt(p):
    return f"({p[0]:.2f}, {p[1]:.2f})"


def nearest(p, points):
    return min((dist(p, q) for q in points), default=inf)


def tree_length(points):
    """Euclidean minimum spanning tree of pad centres, ignoring obstacles."""
    todo = set(points)
    if len(todo) < 2:
        return 0
    seen = {todo.pop()}
    length = 0
    while todo:
        d, p = min((nearest(p, seen), p) for p in todo)
        length += d
        todo.remove(p)
        seen.add(p)
    return length


def shortest(graph, start):
    best = {start: 0}
    queue = [(0, start)]
    while queue:
        d, p = heappop(queue)
        if d > best[p]:
            continue
        for q, cost in graph.get(p, ()):
            if d + cost < best.get(q, inf):
                best[q] = d + cost
                heappush(queue, (d + cost, q))
    return best


def local_routes(traces, pads, vias):
    """Front copper only. Join ends within a pad, plus collinear T junctions."""
    graph = defaultdict(list)
    radii = defaultdict(int)
    for t in traces:
        for p in (t.a, t.b):
            radii[p] = max(radii[p], round(t.width * 500000))
    points = set(radii) | set(vias)
    points.update(xy(p.GetPosition()) for p in pads)

    def join(a, b):
        graph[a].append((b, dist(a, b)))
        graph[b].append((a, dist(a, b)))

    for t in traces:
        line = sorted(p for p in points if abs(dist(t.a, p) + dist(p, t.b) - t.length) < 1e-9)
        for a, b in zip(line, line[1:]):
            join(a, b)
    for pad in pads:
        center = xy(pad.GetPosition())
        for p in points:
            if p != center and pad.HitTest(vector(p), radii[p]):
                join(center, p)
    return graph


def vector(p):
    return k.VECTOR2I(round(p[0] * 1e6), round(p[1] * 1e6))


def read_board(board):
    if board.GetCopperLayerCount() != 4:
        raise ValueError("Expected the four-layer sensor hub with In1 ground and In2 power.")
    pads, vias, traces, fills, relief = (defaultdict(list) for _ in range(5))
    pins, dnp = {}, set()
    for f in board.GetFootprints():
        ref = f.GetReference()
        if f.IsDNP():
            dnp.add(ref)
        for pad in f.Pads():
            net = pad.GetNetname().lstrip("/")
            if not net:
                continue
            pins[ref + "." + pad.GetNumber()] = (net, xy(pad.GetPosition()))
            pads[net].append(pad)
            if pad.GetAttribute() == k.PAD_ATTRIB_PTH:
                sx, sy = xy(pad.GetSize())
                relief[net].append((xy(pad.GetPosition()), max(sx, sy)/2 + 0.30))
    for t in board.GetTracks():
        net = t.GetNetname().lstrip("/")
        if isinstance(t, k.PCB_VIA):
            if (t.TopLayer(), t.BottomLayer()) != (k.F_Cu, k.B_Cu):
                raise ValueError("Blind/buried via needs a layer-specific return check.")
            p = xy(t.GetPosition())
            vias[net].append(p)
            relief[net].append((p, t.GetWidth(k.F_Cu)/2e6 + 0.30))
        elif isinstance(t, k.PCB_ARC) or t.GetLayer() not in (k.F_Cu, k.B_Cu):
            raise ValueError("Expected straight outer-layer traces only.")
        else:
            traces[net].append(Trace(net, t.GetLayerName(), xy(t.GetStart()),
                                      xy(t.GetEnd()), t.GetWidth()/1e6))
    for z in board.Zones():
        if z.GetIsRuleArea():
            continue
        net = z.GetNetname().lstrip("/")
        if not z.IsFilled() or z.GetLayer() != (k.In1_Cu if net == "GND" else k.In2_Cu):
            raise ValueError(f"Refill zones or review changed stack at {z.GetZoneName()}")
        fills[net].append(z.GetFilledPolysList(z.GetLayer()))
    if not {"GND", "+3V3", "OW_VCC", "SW_5V"} <= fills.keys():
        raise ValueError("Missing required plane fills.")
    return pads, vias, traces, fills, relief, pins, dnp


def cap_checks(data, add):
    pads, vias, traces, fills, _, pins, dnp = data
    graphs = {}
    rows = []
    for pin, caps in BYPASS.items():
        net, pinpos = pins[pin]
        for cap in caps:
            supply, pos = pins[cap + ".1"]
            ground, gpos = pins[cap + ".2"]
            if (supply, ground) != (net, "GND"):
                raise ValueError(f"Review pairing {pin} to {cap} after net change.")
            optional = cap in dnp or pin.split(".")[0] in dnp
            if (cap in dnp) != (pin.split(".")[0] in dnp):
                add("priority", cap, f"Population differs from {pin}")
            results = []
            for rail, start in [(net, pos), ("GND", gpos)]:
                if rail not in graphs:
                    graphs[rail] = local_routes([t for t in traces[rail] if t.side == "F.Cu"],
                                               [p for p in pads[rail] if p.IsOnLayer(k.F_Cu)], vias[rail])
                lengths = shortest(graphs[rail], start)
                if rail == net:
                    routed = lengths.get(pinpos, inf)
                if rail in fills:
                    local = min((lengths.get(v, inf) for v in vias[rail]), default=inf)
                    results.append(local)
                    if local > CAP_VIA:
                        msg = f"{rail} via route {mm(local)}, nearest centre {mm(nearest(start, vias[rail]))}"
                        add("optional" if optional else ("priority" if local > 2*CAP_VIA else "review"), cap, msg + f" at {fmt(start)}")
                else:
                    results.append(None)
            if routed > CAP_ROUTE and cap != "C4":
                add("optional" if optional else ("priority" if routed > 2*CAP_ROUTE else "info"), cap,
                    f"{pin} front route {mm(routed)} at {fmt(pos)}")
            rows.append((pin, cap, net, dist(pos, pinpos), routed, *results, optional))
    for pin, (net, pos) in sorted(pins.items()):
        cap = pin.split(".")[0]
        if net == "GND" and cap.startswith("C") and not any(cap in v for v in BYPASS.values()):
            paths = shortest(graphs["GND"], pos)
            via = min((paths.get(v, inf) for v in vias["GND"]), default=inf)
            if via > CAP_VIA:
                add("review", cap, f"Filter ground via route {mm(via)} at {fmt(pos)}")
    for pin, (net, _) in pins.items():
        if pin.startswith("U") and net in POWER and pin not in BYPASS:
            pad = next(p for p in pads[net] if p.GetParentFootprint().GetReference() + "." + p.GetNumber() == pin)
            if pad.GetPinFunction().split("_")[0] in ("VCC", "VDD", "VIN", "AVDD"):
                add("priority", pin, "Supply pin missing from BYPASS map")
    return rows


def mm(d):
    return "no local path" if d == inf else f"{d:.2f} mm"

def spans(t, step, classify):
    """Return consecutive samples, including short spans for joining at bends."""
    count = max(1, ceil(t.length / step))
    def point(i):
        return tuple(a + (b-a)*i/count for a, b in zip(t.a, t.b))
    start, prev = 0, None
    for i in range(count + 1):
        label = classify(point(i + 0.5)) if i < count else None
        if label != prev:
            if prev:
                yield prev, point(start), point(i), (i-start)*t.length/count
            start, prev = i, label


def merged(parts):
    # Combine contiguous uncovered bits of the same net across track bends.
    pending = list(parts)
    while pending:
        a, b, size = pending.pop()
        ends = {a, b}
        while True:
            for i, (x, y, d) in enumerate(pending):
                if x in ends or y in ends:
                    ends.update((x, y))
                    size += d
                    pending.pop(i)
                    break
            else:
                break
        yield a, size


def plane_checks(data, add):
    pads, vias, traces, fills, relief, _, _ = data
    def covered(n, v):
        return any(g.Contains(v) for g in fills[n])

    stats = defaultdict(list)
    switchpads = [p for n in ("SW_5V_L1", "SW_5V_L2") for p in pads[n]]
    for net, tracks in sorted(traces.items()):
        if net == "GND":
            continue
        parts = defaultdict(list)
        projected = set()
        for t in tracks:
            def classify(p):
                if any(dist(p, center) <= r for center, r in relief[net]):
                    return None
                v = vector(p)
                if t.side == "B.Cu" and net not in POWER:
                    for pad in switchpads:
                        if pad.HitTest(v):
                            projected.add(pad.GetParentFootprint().GetReference() + "." + pad.GetNumber())
                if not covered("GND", v):
                    return "In1 ground void"
                if t.side == "B.Cu" and not any(covered(n, v) for n in fills if n != "GND"):
                    return "In2 power gap"
                return None
            for reason, a, b, size in spans(t, STEP, classify):
                parts[t.side, reason].append((a, b, size))
        if projected:
            add("review", net, "B.Cu passes under switch pads " + ", ".join(sorted(projected)))
        for (side, reason), runs in parts.items():
            hits = []
            for point, size in merged(runs):
                stats[reason].append(size)
                if size >= GAP - 1e-8:
                    hits.append(f"~{mm(size)} near {fmt(point)}")
            if hits:
                level = "priority" if EDGE.match(net) else "review"
                add(level, net, f"{side} over {reason} · " + ", ".join(sorted(hits)))
        sides = {t.side for t in tracks}
        if len(sides) > 1 and net not in POWER:
            changes = []
            for p in sorted(vias[net]):
                if not all(any(t.side == layer and min(dist(t.a,p), dist(t.b,p)) < 0.001
                               for t in tracks) for layer in sides):
                    continue
                d = nearest(p, vias["GND"])
                if d > STITCH:
                    changes.append((d, p))
            if changes:
                d, p = max(changes)
                add("info", net,
                    f"Layer changes farther than {STITCH:g} mm from a GND via — {len(changes)}, "
                    f"worst {mm(d)} at {fmt(p)}")
    return stats


def overlap(a, b):
    """Shared projected length of parallel, overlapping same-net copper in mm."""
    if (a.net, a.side) != (b.net, b.side) or not a.length or not b.length:
        return 0
    ux, uy = ((end-start)/a.length for start, end in zip(a.a, a.b))
    x, y = a.a
    offsets = [ux*(py-y) - uy*(px-x) for px, py in (b.a, b.b)]
    if abs(offsets[0]-offsets[1]) > 1e-6 or abs(offsets[0]) >= (a.width+b.width)/2:
        return 0
    lo, hi = sorted(ux*(px-x) + uy*(py-y) for px, py in (b.a, b.b))
    return max(0, min(a.length, hi) - max(0, lo))


def plane_links(tracks, contacts):
    """Shortest surface links between successive plane contacts, including bends."""
    graph = local_routes(tracks, [], contacts)
    for start in sorted(contacts):
        # Stop at other contacts so a daisy chain produces only adjacent pairs.
        paths = shortest({p: edges for p, edges in graph.items()
                          if p == start or p not in contacts}, start)
        for end in sorted(contacts):
            if start < end and end in paths:
                yield start, end, paths[end]


def routing_checks(data, add):
    pads, vias, traces, fills, _, _, _ = data
    for net, tracks in sorted(traces.items()):
        for side in ("F.Cu", "B.Cu"):
            runs = [t for t in tracks if t.side == side]
            if not runs:
                continue
            for a, b in combinations(runs, 2):
                length = overlap(a, b)
                if length > .25:
                    add("review", net, f"{side} parallel overlap {mm(length)} near "
                        f"{fmt(min((a,b), key=lambda t: t.length).a)}")
            if net in fills:
                contacts = set(vias[net]) | {xy(p.GetPosition()) for p in pads[net]
                                              if p.GetAttribute() == k.PAD_ATTRIB_PTH}
                for fill in fills[net]:
                    covered = {p for p in contacts if fill.Contains(vector(p))}
                    for a, b, length in plane_links(runs, covered):
                        if length >= 1:
                            add("info", net, f"{side} links plane contacts {fmt(a)} to "
                                f"{fmt(b)} over {mm(length)}. Check local bypass needs")
                if side == "F.Cu":
                    distant = [p for p in pads[net] if p.GetAttribute() == k.PAD_ATTRIB_SMD
                               and p.IsOnLayer(k.F_Cu) and nearest(xy(p.GetPosition()), contacts) > 4]
                    if distant:
                        pad = max(distant, key=lambda p: nearest(xy(p.GetPosition()), contacts))
                        point = xy(pad.GetPosition())
                        under = any(fill.Contains(vector(point)) for fill in fills[net])
                        hint = "check for a closer via" if under else "outside local plane fill"
                        add("info", net, f"{len(distant)} pad{'s' if len(distant) != 1 else ''} "
                            f"over 4 mm from a plane contact, farthest "
                            f"{mm(nearest(point, contacts))} at {fmt(point)} ({hint})")
            elif net not in POWER:
                axis = 0 if side == "F.Cu" else 1
                wrong = [t for t in runs if t.a[axis] == t.b[axis] and t.length >= 6]
                if wrong:
                    longest = max(wrong, key=lambda t: t.length)
                    add("info", net, f"{side} {len(wrong)} long "
                        f"{'vertical' if axis == 0 else 'horizontal'} run{'s' if len(wrong) > 1 else ''}, "
                        f"longest {mm(longest.length)} at {fmt(longest.a)}")


def trace_checks(data, add):
    pads, vias, traces, fills, _, _, _ = data
    rows = []
    for net, tracks in sorted(traces.items()):
        length = sum(t.length for t in tracks)
        direct = tree_length(xy(p.GetPosition()) for p in pads[net])
        ratio = length / direct if direct and net not in fills else None
        minimum = min(t.width for t in tracks)
        count = len(vias[net])
        rows.append((net, length, minimum, count, ratio))
        if ratio and ratio > DETOUR and length - direct > 5:
            level = "review" if net in POWER or EDGE.match(net) else "info"
            add(level, net, f"Total {mm(length)} vs pad tree {mm(direct)} ({ratio:.2f}x)")
        if net in POWER or net == "GND":
            thin = [t for t in tracks if t.width < POWER_WIDTH]
            if thin:
                worst = max(thin, key=lambda t: t.length)
                add("review" if sum(t.length for t in thin) > 1 else "info", net,
                    f"{mm(sum(t.length for t in thin))} below {POWER_WIDTH} mm, "
                    f"min {mm(minimum)}, longest narrow segment starts {fmt(worst.a)}")
        if count >= 3 and net not in fills:
            add("review" if EDGE.match(net) else "info", net, f"{count} vias on {mm(length)} of track")
    return rows


def switch_checks(data, add):
    _, vias, traces, _, _, pins, _ = data
    ground = pins["U2.8"][1]
    rows = []
    for cap, supply, switch, coil in [("C2","10","9","1"), ("C3","6","7","2")]:
        net, a = pins["U2." + switch]
        b = pins["L1." + coil][1]
        length = sum(t.length for t in traces[net])
        if length > 4 or vias[net]:
            add("priority", net, f"Switch node {mm(length)}, {len(vias[net])} vias")
        # Straight return through the closest ground vias is a proxy, not current simulation.
        cg = pins[cap + ".2"][1]
        vg, vu = [min(vias["GND"], key=lambda v: dist(v, p)) for p in (cg, ground)]
        loop = [pins["U2." + supply][1], pins[cap + ".1"][1], cg, vg, vu, ground]
        area = abs(sum(x*y2 - y*x2 for (x,y),(x2,y2) in zip(loop,loop[1:]+loop[:1]))) / 2
        rows.append((net, length, dist(a,b), cap, dist(vg,vu), area))
    return rows

def audit(board):
    data = read_board(board)
    findings = []
    def add(level, name, detail):
        findings.append((level, name, detail))
    caps = cap_checks(data, add)
    routing_checks(data, add)
    routes = trace_checks(data, add)
    switch = switch_checks(data, add)
    stats = plane_checks(data, add)
    return caps, routes, switch, stats, sorted(findings, key=lambda r: (
        ["priority","review","optional","info"].index(r[0]), r[1], r[2]))


def val(x):
    if x is None:
        return "—"
    return "unresolved" if x == inf else f"{x:.2f}"


def report(path, result):
    caps, routes, switch, stats, findings = result
    lines = [
        "# Rev B sensor hub layout audit", "",
        f"Board `{path.name}` · SHA-256 `{sha256(path.read_bytes()).hexdigest()}`", "",
        "Dimensions in mm, measured from KiCad's absolute origin. Review prompts only. "
        "See [audit notes](README.md#layout-audit) for thresholds and limitations.", "",
        "## Findings", "",
        "Priority marks the first items to inspect. Info includes conservative thresholds and "
        "via spacing, which alone cannot establish return quality.", ""]
    for level in ("priority", "review", "optional", "info"):
        group = defaultdict(list)
        for kind, name, msg in findings:
            if kind == level:
                group[name].append(msg)
        if group:
            lines += [f"### {level.title()} ({len(group)})", ""]
            lines.extend(f"- **{n}** " + ". ".join(msgs) for n, msgs in group.items())
            lines.append("")
    if not findings:
        lines += ["No thresholds exceeded.", ""]
    lines += ["## Local capacitor paths", "",
              "Distances are centre to centre. Via columns follow front copper. "
              "A dash indicates a rail without an assigned plane.", "",
              "| Pin | Cap | Rail | Direct | Routed | Supply via | GND via |",
              "|---|---|---|---:|---:|---:|---:|"]
    for pin, cap, net, direct, routed, power, ground, optional in caps:
        suffix = " (DNP)" if optional else ""
        lines.append(f"| {pin} | {cap}{suffix} | {net} | {val(direct)} | {val(routed)} | "
                     f"{val(power)} | {val(ground)} |")
    lines += ["", "## TPS63802 geometry", "",
              "| Switch net | Track | Direct to L1 | Local cap | GND via spacing | Projected loop proxy (mm²) |",
              "|---|---:|---:|---|---:|---:|"]
    for net, length, direct, cap, gap, area in switch:
        lines.append(f"| {net} | {length:.2f} | {direct:.2f} | {cap} | {gap:.2f} | {area:.2f} |")
    lines += ["", "## Saved plane coverage", "",
              f"Centreline sample pitch ≤{STEP} mm. Same-net drill reliefs excluded.", ""]
    for reason in ["In1 ground void", "In2 power gap"]:
        runs = stats[reason]
        lines.append(f"- {reason} · {sum(x >= GAP-1e-8 for x in runs)} runs ≥{GAP} mm, "
                     f"longest sampled {max(runs, default=0):.2f} mm")
    lines += ["", "## Routed copper", "",
              "Totals include branches and optional routing. Zone copper and via barrels are excluded.", "",
              "| Net | Track length | Min width | Vias | Length / pad tree |",
              "|---|---:|---:|---:|---:|"]
    for net, length, width, count, ratio in routes:
        lines.append(f"| {net} | {length:.2f} | {width:.2f} | {count} | {val(ratio)} |")
    return "\n".join(lines) + "\n"


def main():
    global k
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("board", nargs="?", type=Path, default=HUB / "tub-sensor-hub.kicad_pcb")
    parser.add_argument("-o", "--output", type=Path, help="Write Markdown instead of printing it")
    args = parser.parse_args()
    try:
        import pcbnew as k
    except ImportError:
        parser.error("Use KiCad 10's bundled Python with pcbnew.")
    if args.output and args.output.suffix.lower() != ".md":
        parser.error("Use a .md output file.")
    board = k.LoadBoard(str(args.board.resolve()))
    result = audit(board)
    text = report(args.board, result)
    if args.output:
        args.output.write_text(text, encoding="utf-8")
        print(f"{len(result[-1])} prompts written to {args.output}")
    else:
        sys.stdout.buffer.write(text.encode("utf-8"))


if __name__ == "__main__":
    main()

