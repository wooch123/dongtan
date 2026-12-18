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


if __name__ == "__main__":
    unittest.main()
