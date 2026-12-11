# API parity scorecard

`python codex_feature_scorecard.py` runs the legacy scorecard and a separate Lua/Roblox API comparison. Use `--skip-api` for legacy tests only. The API pass can run independently:

```
python api_parity_scorecard.py
python api_parity_scorecard.py --category lua_core
python api_parity_scorecard.py --exe run/RobloxQTMixedAudit.exe
```

The catalog currently contains 161 behavioral checks, grouped into batches to limit script errors and crashes. Each batch runs on both the original and rebuilt clients in temporary client sessions; no external server is contacted. Results are written incrementally to `auto/api_parity_scorecard.json` with a case-by-case status and raw batch results.

- `pass`: original and client both passed.
- `fail`: original passed and client failed its assertion or encountered a caught Lua error.
- `original_failed`: original failed the assertion or encountered a caught Lua error; this alone does not establish that the API is unavailable.
- `original_unknown`: original result missing, invalid, or crashed.
- `client_unknown`: original passed, client result missing, invalid, or crashed.

API percentage uses only `pass + fail`; unknown and original-failed checks are reported separately. It is a score for listed checks, not all possible APIs, arguments, return values, crashes, visual behavior, or compatibility. Legacy scorecard includes survival checks and known missing-stage limitations; it is reported separately and should not be called an overall client percentage.

To add coverage, add uniquely named `(case_id, Lua body)` entries to `api_parity_cases.py`. Each case must return true on success, use fresh objects, avoid permanent writes and external network access, and be safe in both versions. Review any intentionally asynchronous, destructive, rendering, or network test separately: this harness is not sufficient for these. Tests run inside `pcall` because old native APIs are unstable, but native exceptions can still terminate the process and leave a batch unknown.

Run `python -m unittest test_api_parity_scorecard.py -v` to check classification, missing stages, case names, and command length.
