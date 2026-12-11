import sys
import unittest
from unittest.mock import call, patch

import fast_close


class FastCloseTest(unittest.TestCase):
    def test_candidate_filter_drops_generated_temp_and_test_units(self):
        self.assertEqual(fast_close.viable_candidate_names(
            ['Recovered.cpp', '_tmp_rc_trial.cpp', 'test_004a8b60_v1.cpp']), ['Recovered.cpp'])

    def test_provider_filter_keeps_only_objects_defining_current_missing_symbols(self):
        self.assertEqual(fast_close.providers_with_hits(
            ['Owner.cpp', 'NoHit.cpp'], {'Missing::call()'}, {
                'Owner': {'Missing::call()'}, 'NoHit': {'Other::call()'},
            }), ['Owner.cpp'])

    def test_fast_mode_uses_cached_link_and_both_candidate_scans(self):
        argv = sys.argv[:]
        try:
            sys.argv = ['fast_close.py', '--fast', '--jobs', '2', '--candidate-limit', '500']
            with patch.object(fast_close, 'link', return_value=(0, 0)) as link, \
                 patch.object(fast_close, 'load', return_value={'sources': []}), \
                 patch.object(fast_close, 'source_candidates', return_value=[]) as source_candidates, \
                 patch.object(fast_close, 'outside_candidates') as outside_candidates, \
                 patch.object(fast_close, 'compile_candidates', return_value=set()):
                fast_close.main()
            self.assertEqual(link.call_args_list, [call(skip_probe=True), call(skip_probe=True)])
            source_candidates.assert_called_once_with(500)
            outside_candidates.assert_called_once_with()
        finally:
            sys.argv = argv


if __name__ == '__main__':
    unittest.main()
