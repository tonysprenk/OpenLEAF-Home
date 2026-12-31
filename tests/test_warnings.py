import unittest

from tools.warning_replay import WarningReplay


class WarningTests(unittest.TestCase):
    def run_trace(self, trace):
        replay = WarningReplay()
        return [(i, s) for i, sample in enumerate(trace)
                if (s := replay.observe(i, sample))]

    def test_require_baseline_and_repeated_sector(self):
        self.assertEqual(self.run_trace([set()] * 4 + [{"front"}] * 2), [])
        self.assertEqual(self.run_trace([set()] * 5 + [
            {"front"}, {"rear"}, {"rear", "left"}, {"rear"}
        ]), [(7, {"rear"})])

    def test_single_alert_until_fifteen_clear(self):
        pair = [{"right"}] * 2
        trace = [set()] * 5 + pair + [set()] * 14 + pair + [set()] * 15 + pair
        self.assertEqual(self.run_trace(trace), [(6, {"right"}), (39, {"right"})])

    def test_gap_and_unavailable_clear_pending_warning(self):
        pair = [{"left"}] * 2
        self.assertEqual(self.run_trace([set()] * 5 + pair[:1] + [None] + pair), [])
        replay = WarningReplay()
        for i in range(5):
            replay.observe(i, set())
        replay.observe(5, {"front"})
        self.assertFalse(replay.observe(7, {"front"}))
        self.assertFalse(replay.armed)

    def test_unknown_flag_and_bad_tick_fail_closed(self):
        replay = WarningReplay()
        for i in range(5):
            replay.observe(i, set())
        with self.assertRaises(ValueError):
            replay.observe(5, {"near"})
        self.assertFalse(replay.armed)
        with self.assertRaises(ValueError):
            replay.observe(-1, set())
