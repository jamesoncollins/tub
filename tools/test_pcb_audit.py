"""Run with python -m unittest discover -s tools -p test_pcb_audit.py."""
import unittest

from pcb_audit import Trace, local_routes, merged, shortest, spans, tree_length


class GeometryTests(unittest.TestCase):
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
