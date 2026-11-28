import unittest
import json
from pathlib import Path
from api_parity_scorecard import classify, build_lua, group_cases

class ParityTests(unittest.TestCase):
    def test_baseline_controls_eligibility(self):
        cases=[('a','return true'),('b','return true'),('c','return true')]
        ref={'R1':{'pass':2,'fail':['b']}}
        mine={'R1':{'pass':2,'fail':['c']}}
        result=classify(cases,ref,mine)
        self.assertEqual(result,{'a':'pass','b':'original_failed','c':'fail'})
    def test_missing_or_crashed_runs_are_unknown(self):
        cases=[('a','return true'),('b','return true')]
        self.assertEqual(set(classify(cases,{},{}).values()),{'original_unknown'})
        self.assertEqual(set(classify(cases,{'R1':{'pass':2,'fail':[]}},{'_exit':'CRASH'}).values()),{'client_unknown'})
    def test_inconsistent_counts_are_unknown(self):
        cases=[('a','return true'),('b','return true')]
        self.assertEqual(set(classify(cases,{'R1':{'pass':1,'fail':[]}},{'R1':{'pass':2,'fail':[]}}).values()),{'original_unknown'})
    def test_lua_contains_each_named_check(self):
        script=build_lua([('a','return 2+2==4'),('b','return false')])
        self.assertIn('check("a"',script)
        self.assertIn('check("b"',script)
        self.assertIn('R1 pass=',script)
    def test_chunk_limit(self):
        self.assertEqual([len(x) for x in group_cases([('x','return true')]*7,3)],[3,3,1])

class CatalogTests(unittest.TestCase):
    def test_unique_names_and_command_length(self):
        from api_parity_cases import CASES
        cases=[case for group in CASES.values() for case in group]
        self.assertEqual(len(cases),len(set(name for name,_ in cases)))
        for group in CASES.values():
            for batch in group_cases(group,10):
                self.assertLess(len(build_lua(batch)),6000)

class CliTests(unittest.TestCase):
    def test_category_cli_runs_cases(self):
        import tempfile, types, sys
        from unittest.mock import patch
        import api_parity_scorecard as suite
        fake = types.SimpleNamespace(ieclean=types.SimpleNamespace(clean=lambda:None),
             run=lambda exe,lua,wait: {'R1':{'pass':lua.count('check("'),'fail':[]}})
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)/'result.json'
            with patch.dict(sys.modules, {'codex_scripttest':fake}):
                self.assertEqual(suite.main(['--category','lua_core','--batch-size','10',
                    '--wait','10','--exe',sys.executable,'--original',sys.executable,'--output',str(output)]),0)
            data=json.loads(output.read_text())
            self.assertTrue(data['complete'])
            self.assertEqual(data['catalog_total'],len(data['cases']))
            self.assertEqual(data['counts']['pass'],data['catalog_total'])
            self.assertEqual(data['catalog_total'],20)

if __name__ == '__main__':unittest.main()
