"""Run with python -m unittest discover -s tools -p test_pcb_audit.py."""
import unittest

from pcb_audit import (Trace, local_routes, merged, overlap, plane_links,
                       routing_checks, shortest, spans, tree_length)


class GeometryTests(unittest.TestCase):
    def test_overlap_distinguishes_layers_and_crossings(self):
        t = Trace("NTC", "F.Cu", (1, 0), (1, 3), .2)
        self.assertAlmostEqual(overlap(t, Trace("NTC", "F.Cu", (1.05, 4), (1.05, 1), .2)), 2)
        for other in [Trace("NTC", "B.Cu", t.a, t.b, .2),
                      Trace("DQ", "F.Cu", t.a, t.b, .2),
                      Trace("NTC", "F.Cu", (0, 2), (2, 2), .2),
                      Trace("NTC", "F.Cu", t.b, (1, 5), .2)]:
            self.assertEqual(overlap(t, other), 0)

    def test_plane_chain_stops_at_intermediate_via(self):
        runs = [Trace("GND", "F.Cu", (0, 0), (4, 0), .3),
                Trace("GND", "F.Cu", (4, 0), (4, 1), .3)]
        links = list(plane_links(runs, {(0, 0), (2, 0), (4, 1), (4, 2)}))
        self.assertEqual(links, [((0, 0), (2, 0), 2), ((2, 0), (4, 1), 3)])

    def test_direction_is_advisory_and_layer_specific(self):
        runs = [Trace("DQ", side, (0, 0), p, .2)
                for side in ("F.Cu", "B.Cu") for p in ((6, 0), (0, 7))]
        prompts = []
        routing_checks(({}, {}, {"DQ": runs}, {}, {}, {}, set()),
                       lambda *args: prompts.append(args))
        self.assertEqual(len(prompts), 2)
        self.assertIn("vertical", prompts[0][2])
        self.assertIn("horizontal", prompts[1][2])

    def test_t_junction_and_unconnected_nearby_via(self):
        traces = [Trace("V", "F.Cu", (0, 0), (4, 0), .2),
                  Trace("V", "F.Cu", (2, 0), (2, 3), .2)]
        graph = local_routes(traces, [], [(0, 1), (2, 3)])
        paths = shortest(graph, (0, 0))
        self.assertEqual(paths[2, 3], 5)
        self.assertNotIn((0, 1), paths)

    def test_plane_gap_in_middle(self):
        trace = Trace("SCL", "B.Cu", (0, 0), (4, 0), .2)
        runs = list(spans(trace, .05, lambda p: "void" if 2 < p[0] < 2.3 else None))
        self.assertEqual(len(runs), 1)
        self.assertAlmostEqual(runs[0][3], .3)

    def test_gap_at_bend(self):
        runs = [((0, 0), (.15, 0), .15), ((.15, .15), (.15, 0), .15)]
        self.assertEqual([size for _, size in merged(runs)], [.3])

    def test_pad_tree_includes_branches_once(self):
        self.assertEqual(tree_length([(0, 0), (3, 0), (3, 4), (3, 0)]), 7)

    def test_no_gap(self):
        trace = Trace("SDA", "F.Cu", (0, 0), (3, 4), .2)
        self.assertEqual(list(spans(trace, .05, lambda p: None)), [])
