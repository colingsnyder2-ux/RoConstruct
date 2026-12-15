import tempfile
import unittest
from pathlib import Path
from build_cache import dependencies, include_tree, record, valid


class BuildCacheTest(unittest.TestCase):
    def test_new_header_invalidates_include_tree(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            before = include_tree([root])
            (root / 'new.h').write_text('header')
            self.assertNotEqual(before, include_tree([root]))

    def test_invalidates_changed_header_object_and_command(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root / 'source.cpp'
            header = root / 'header with space.h'
            obj = root / 'out.o'
            dep = root / 'out.d'
            receipt = root / 'out.json'
            source.write_text('source')
            header.write_text('header')
            obj.write_bytes(b'object')
            escape = lambda p: str(p).replace(' ', '\\ ')
            dep.write_text('target: ' + escape(source) + ' \\\n ' + escape(header) + '\n')
            self.assertEqual(dependencies(dep.read_text()), [source, header])
            record(receipt, ['compiler'], obj, dep)
            self.assertTrue(valid(receipt, ['compiler'], obj))
            self.assertFalse(valid(receipt, ['other'], obj))
            header.write_text('changed')
            self.assertFalse(valid(receipt, ['compiler'], obj))
            header.write_text('header')
            obj.write_bytes(b'corrupt')
            self.assertFalse(valid(receipt, ['compiler'], obj))


if __name__ == '__main__':
    unittest.main()
