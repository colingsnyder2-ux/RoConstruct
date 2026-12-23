// =============================================================================
// Atl.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/libraries/mfc/atl/atlmfc/src/atl/Atl.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: ATL CRegParser::SkipAssignment (thiscall member, ecx = this, ret 4).
// INFERRED: fn_00402060 is CRegParser::NextToken; it is called with ecx = this
// INFERRED: fn_00402000 is CRegParser::SkipWhiteSpace.
extern "C" int __fastcall fn_00402060(void* self, int unusedEdx, char* token);
extern "C" int __fastcall fn_00402000(void* self, int unusedEdx);

#define FAILED(hr) (((long)(hr)) < 0)

extern "C" long __fastcall fn_00402220(void* self, int unusedEdx, char* szToken)
{
    char szValue[4096];
    long hr;

    if (*szToken == '=')
    {
        if (FAILED(hr = fn_00402060(self, 0, szToken)))
            return hr;
        fn_00402000(self, 0);
        if (FAILED(hr = fn_00402060(self, 0, szValue)))
            return hr;
        if (FAILED(hr = fn_00402060(self, 0, szToken)))
            return hr;
    }
    return 0;
}
