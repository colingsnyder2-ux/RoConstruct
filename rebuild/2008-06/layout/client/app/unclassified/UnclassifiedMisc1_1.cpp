// =============================================================================
// AutoRecover_00402220.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00402220.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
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
