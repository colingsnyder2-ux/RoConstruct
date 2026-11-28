# Guarded import-reference batch

This experiment scans the frozen 2026-11-28 audit snapshot and produces candidate fixes for static absolute references to PE imports. The scan is limited to paired ordinary functions in that snapshot. It does not cover every reference or prove inferred function identities. Matching masked function bytes and instruction shapes are evidence, not proof that a patch is semantically correct. Main build inputs and executable are unchanged.

Requirements: Python 3, pefile, capstone, and the sibling linked-audit-20261128 snapshot and reports.

- `python batch_imports.py` writes `batch-report.json` and does not create an executable.
- `python batch_imports.py --apply` additionally creates `clientwide-import-test.exe`; it refuses to overwrite that file.
- `python -m unittest discover -s . -v` checks selection and conflict behavior.
- `python check_output.py` verifies import identities and checks for unrelated byte changes in the output.

The snapshot binaries and map are SHA-256 checked against inputs.json. Re-audit a new build before applying this method to it; this script is not yet a general-purpose fresh-build pipeline. The output must remain experimental until source/link integration and targeted runtime testing are complete. One candidate was skipped because RectVisible was not imported. The output does not contain the separately tested nine error-handler edits.

Feature smoke test: frozen baseline and candidate each reported R1 50 passes and R2 55 passes, with the same `children` failure. This does not exercise every modified path.
