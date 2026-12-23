import unittest

from wake_report import analyze


class WakeReportTests(unittest.TestCase):
    log = "PLAY target_fps=60 refreshes=2 present_sync=1\n" + "".join(
        f"Forced after={n} late_ms=5\n" for n in range(180, 3401, 140))

    @staticmethod
    def samples(missing=0):
        rows = ["id,qpc,frequency,accumulated,submit_qpc,input_qpc"]
        for i in range(1, 3521):
            if i == missing:
                continue
            stamp = i * 1000 + (300 if i == 181 else 0)
            rows.append(f"{i},{stamp + 180},60000,1,{stamp + 30},{stamp}")
        return "\n".join(rows)

    def test_boundaries(self):
        result = analyze(self.log, self.samples())
        self.assertEqual(result["forced"]["desktop"]["count"], 24)
        self.assertEqual(result["forced"]["desktop"]["long"], 1)
        self.assertEqual(result["recovery"]["desktop"]["short"], 1)
        self.assertEqual(result["recovery"]["desktop"]["count"], 288)
        self.assertAlmostEqual(result["recovery"]["input_interval_error"]["max_ms"], 5)
        self.assertEqual(result["settled"]["desktop"]["count"], 24 * 107)

    def test_no_bridging_missing_frames(self):
        result = analyze(self.log, self.samples(181))
        self.assertEqual(result["forced"]["missing_pairs"], 1)
        self.assertEqual(result["recovery"]["missing_pairs"], 1)
        self.assertEqual(result["recovery"]["desktop"]["short"], 0)

    def test_reject_incomplete_trial(self):
        with self.assertRaises(ValueError):
            analyze(self.log.split("Forced after=3400")[0], self.samples())


if __name__ == "__main__":
    unittest.main()
