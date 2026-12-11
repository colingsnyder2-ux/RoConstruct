import unittest
from batch_imports import select_patches, select_zero_calls

class SelectionTest(unittest.TestCase):
    def candidate(self, **changes):
        row = dict(site=100, before=b'\xff\x15\x01\x00\x00\x00', displacement=2,
                   current=1, target=2, import_count=1, whole_function_masked=True,
                   instruction_match=True, target_known=True)
        row.update(changes)
        return row
    def test_accepts_same_shape_unique_import(self):
        selected, skipped = select_patches([self.candidate()])
        self.assertEqual(len(selected), 1)
        self.assertEqual(skipped, {})
    def test_rejects_uncertain_inputs(self):
        for change in (dict(import_count=0), dict(import_count=2),
                       dict(whole_function_masked=False), dict(instruction_match=False),
                       dict(target_known=False), dict(current=2)):
            selected, _ = select_patches([self.candidate(**change)])
            self.assertFalse(selected, change)
    def test_rejects_conflicting_patch_targets(self):
        selected, skipped = select_patches([self.candidate(), self.candidate(target=3)])
        self.assertEqual(selected, [])
        self.assertEqual(skipped['conflict'], 2)
    def test_deduplicates_agreeing_sites(self):
        selected, _ = select_patches([self.candidate(), self.candidate()])
        self.assertEqual(len(selected), 1)

class ZeroCallTest(unittest.TestCase):
    def test_accepts_known_unique_masked_target(self):
        valid = dict(site=100, current=0, target=200, caller_masked=True, callee_masked=True, unique=True)
        selected, skipped = select_zero_calls([valid])
        self.assertEqual(selected, [valid])
        self.assertEqual(skipped, {})
    def test_rejects_unverified_or_nonzero_targets(self):
        valid = dict(site=100, current=0, target=200, caller_masked=True, callee_masked=True, unique=True)
        for changes in (dict(current=8), dict(target=0), dict(caller_masked=False), dict(callee_masked=False), dict(unique=False)):
            self.assertFalse(select_zero_calls([dict(valid,**changes)])[0])

if __name__ == '__main__': unittest.main()
