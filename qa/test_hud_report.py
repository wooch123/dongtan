import unittest

from hud_report import correlate


HUD = ["id,rows,paint_us,transfer_us,tag_start_qpc,submit_qpc,input_qpc,frequency",
       "1,0,0,0,5,6,3,1000", "2,260,1200,250,26,27,23,1000",
       "3,0,0,0,43,44,42,1000", "4,972,3500,390,67,68,63,1000"]
DISPLAY = ["id,qpc,frequency,accumulated,submit_qpc,input_qpc",
           "1,9,1000,1,6,3", "2,35,1000,1,27,23", "3,51,1000,1,44,42", "4,73,1000,1,68,63"]


class HudTests(unittest.TestCase):
    def test_cost_and_gap_end_at_current_tag(self):
        data = correlate(HUD, DISPLAY)
        self.assertEqual(data["unobserved"], 0)
        new = data["updated"]
        self.assertEqual((new["frames"], new["rows"]), (2, 1232))
        self.assertEqual((new["desktop"]["long"], new["desktop"]["over25"]), (2, 1))
        self.assertEqual(new["hud"]["max_ms"], 3.89)
        self.assertEqual(new["tag"]["max_ms"], 1)
        self.assertEqual(new["input_to_submit"]["max_ms"], 5)
        self.assertEqual(data["reused"]["desktop"]["count"], 1)

    def test_missing_tags_excluded_from_gaps_only(self):
        data = correlate(HUD, DISPLAY[:2] + DISPLAY[3:])
        self.assertEqual(data["unobserved"], 1)
        self.assertEqual(data["updated"]["frames"], 2)
        self.assertEqual(data["updated"]["desktop"]["count"], 1)
        self.assertIsNone(data["reused"]["desktop"])
        self.assertEqual(correlate(HUD, DISPLAY[:3])["unobserved"], 2)

    def test_mismatch_or_damaged_trace(self):
        for bad in ("2,260,200,50,26,28,23,1000", "2,0,220,0,26,27,23,1000",
                    "2,260,2800,400,26,27,23,1000", "2,260,0,0,22,27,23,1000",
                    "2,260,0,0,26,27,23,1010", "3,260,0,0,26,27,23,1000", "2,260,0,0"):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                correlate(HUD[:2] + [bad] + HUD[3:], DISPLAY)
        with self.assertRaises(ValueError):
            correlate(HUD[:-1], DISPLAY)


if __name__ == "__main__":
    unittest.main()
