import unittest
from frame_report import summarize


class FrameReportTests(unittest.TestCase):
    def test_cluster_is_not_an_individual_cause_for_every_frame(self):
        result = summarize([
            "+59.90s FRAME id=1-3 n=3 max=55.1 over25=2 over50=1",
            "  SPIKE worst_id=3 ms=55.1 events=0 sim=1 audio=0 submit=1 present=53 cap_wait=0",
            "  NEAR id=3 ms=55.1 present=53",
            "+61.04s FRAME id=4-8 n=5 max=30 over25=1 over50=0",
            "  SPIKE worst_id=7 ms=30 events=25 sim=0 audio=1 submit=3 present=1 cap_wait=0",
            "+61.04s END status=ok frames=8 fps=49.0 over25=3 over50=1",
        ])
        self.assertEqual(result["late_by_log_minute"], {0: 2, 1: 1})
        self.assertEqual(result["stages"], {"present": 1, "events": 1})
        self.assertEqual(result["unclassified"], 1)
        self.assertEqual(result["peaks"][0]["frame"], 3)

    def test_changes_exclude_resize_and_initial_load(self):
        result = summarize([
            "+0.9s STATE next_id=1 weather=clear time=day",
            "+1.0s STATE next_id=2 weather=clear time=dusk",
            "+1.1s STATE next_id=3 weather=clear time=dusk render=960x540",
            "+1.2s FRAME id=1-5 n=5 max=52 over25=1 over50=1",
            "  SPIKE worst_id=5 ms=52 events=0 sim=1 audio=0 submit=1 present=50 cap_wait=0",
        ])
        self.assertEqual(result["peaks"][0]["frames_since_change"], 3)

    def test_late_gpu_sample_uses_trigger_id(self):
        result = summarize([
            "+0.8s STATE next_id=1 weather=clear time=day",
            "+1.0s STATE next_id=3 weather=rain time=day",
            "+1.1s STATE next_id=4 weather=snow time=dusk",
            "+1.2s GPU_SKY id=3 ms=1.84 passes=0.32/0.19/0.10",
            "+1.2s GPU_SKY id=3 ms=1.84 passes=0.32/0.19/0.10",
            "+1.2s GPU_LATE id=3 ms=1.84 passes=0.32/0.19/0.10",
            "+1.3s FRAME id=1-5 n=5 max=17 over25=0 over50=0",
        ])
        self.assertEqual(result["sky"]["weather"], {
            "changes": 1, "samples": 1, "gpu_median_ms": 1.84, "setup_probe_median_ms": 0.51})
        self.assertEqual(result["sky"]["combined"], {"changes": 1, "samples": 0})

    def test_incomplete_capture(self):
        result = summarize(["+1.00s FRAME id=1-60 n=60 max=17 over25=0 over50=0"])
        self.assertEqual(result["status"], "incomplete")
        self.assertIsNone(result["fps"])

    def test_truncated_or_inconsistent_capture(self):
        with self.assertRaises(ValueError):
            summarize(["+1.00s VIEW id=5"])
        with self.assertRaises(ValueError):
            summarize(["+1.00s FRAME id=1-60 n=60 max=17 over25=0 over50=0",
                       "+1.01s END status=ok frames=61 fps=60 over25=0 over50=0"])


if __name__ == "__main__":
    unittest.main()
