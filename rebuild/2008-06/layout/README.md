# 2008-06 client source layout

Recovered C++ source for the 2008-06 Roblox client, placed at best-guess original paths.

    client/       application and engine units (app/, network/, rendering/, win/, rbxview/, ...)
    libraries/    third-party and runtime library units (G3D, Lua, RakNet, zlib, XTP, MFC/ATL, CRT, ...)
    evidence.json per-file build flags and recovery notes (target addresses, proof remarks)
    receipt.json  per-file status of the last export
    organized.json, authentic.json, coverage.json  bookkeeping used by the layout tools

## Verification

The source-only gate (`work/native-client/link/srcgate.py`) compiles every unit here with the recorded
flags and links them with the 12 library recipes into one executable. A clean gate has no unresolved
symbols, no duplicate definitions, zero function-byte differences against the 2008-06 binary
(bdiff), zero data differences (datascan), and a passing Play Solo run.

Headers: `rebuild/2008-06/native-headers` is the include root. Headers here that differ from it
overlay it at compile time.

## Names and paths

No 2008 PDB exists, so folder and file names are inferred. Where a 2007 client PDB lists a source file, the unit
follows that path and file name. A name that rests on evidence outside the
binary is marked `// INFERRED:`. Hex numbers in comments are addresses in the 2008-06 binary.
Units whose only evidence is an address keep a temporary name (`func_<addr>`, `Class__<addr>`) until their role is known.

This is a recovery of the shipped binary, not the original repository.
