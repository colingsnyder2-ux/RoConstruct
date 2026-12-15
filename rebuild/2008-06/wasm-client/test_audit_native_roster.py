import tempfile
import unittest
from pathlib import Path

import audit_native_roster


class AuditNativeRosterTest(unittest.TestCase):
    def test_reads_undefined_symbols_from_failed_wasm_link(self):
        with tempfile.TemporaryDirectory() as directory:
            log = Path(directory) / 'link.log'
            log.write_text(
                'wasm-ld: error: app.o: undefined symbol: RBX::Missing::run()\n'
                "em++: error: wasm-ld.exe returned 1\n"
            )
            self.assertEqual(audit_native_roster.symbols(log),
                             ({'RBX::Missing::run()'}, set()))

    def test_rejects_failure_before_wasm_linker_runs(self):
        with tempfile.TemporaryDirectory() as directory:
            log = Path(directory) / 'link.log'
            log.write_text('em++: error: unsupported linker option\n')
            with self.assertRaisesRegex(RuntimeError, 'wasm-ld did not run'):
                audit_native_roster.symbols(log)


if __name__ == '__main__':
    unittest.main()
