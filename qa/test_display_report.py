import unittest
from display_report import summarize


OLD = "id,qpc,frequency,accumulated"
NEW = OLD + ",submit_qpc,input_qpc"


class DisplayReportTests(unittest.TestCase):
    def test_gaps_never_count_as_single_frames(self):
        r = summarize([OLD, "11,20,1000,1", "13,120,1000,1", "14,145,1000,1"])
        self.assertEqual((r["first_id"], r["missing_between"]), (11, 1))
        self.assertEqual(r["interval"]["count"], 1)
        self.assertEqual(r["interval"]["over25"], 0)
        self.assertIsNone(r["submit_to_desktop"])

    def test_distinct_latency_and_update_counts(self):
        r = summarize([NEW, "1,100,1000,1,99,95", "2,126,1000,2,123,120",
                       "3,142,1000,1,140,137", "4,159,1000,1,157,152"])
        self.assertEqual(r["interval"]["over25"], 1)
        self.assertEqual(r["uncoalesced"]["count"], 1)
        self.assertEqual(r["submit_to_desktop"]["max_ms"], 3)
        self.assertEqual(r["input_to_desktop"]["max_ms"], 7)

    def test_invalid_or_unobservable_samples(self):
        for last in ["1,117,1000,1,115,114", "3,117,1000,1,115,114",
                     "2,117,1000,1,118,114", "2,117,1000,1,114,115",
                     "2,117,999,1,110,109", "2,117,1000,1"]:
            with self.subTest(last=last), self.assertRaises(ValueError):
                summarize([NEW, "1,100,1000,1,96,95", last])

    def test_first_120_require_consecutive_ids(self):
        data = [f"{i},{20*i},1000,1" for i in range(1, 130)]
        self.assertEqual(summarize([OLD, *data])["first_120"]["count"], 119)
        del data[27]
        self.assertEqual(summarize([OLD, *data])["first_120"]["count"], 117)
        self.assertIsNone(summarize([OLD, *data[-8:]])["first_120"])

    def test_desktop_gap_boundaries(self):
        r = summarize([OLD, "1,1,10000,1", "2,125,10000,1", "3,250,10000,1",
                       "4,458,10000,1", "5,708,10000,1", "6,959,10000,1"])
        self.assertEqual(r["first_120"]["short"], 1)
        self.assertEqual(r["first_120"]["long"], 3)
        self.assertEqual(r["first_120"]["over25"], 1)


if __name__ == "__main__":
    unittest.main()
