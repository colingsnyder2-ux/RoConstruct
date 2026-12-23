// =============================================================================
// CXTPControlWindowList_ConstructCaption.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/CXTPControlWindowList_ConstructCaption.cpp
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

#include <afx.h>
#include <mbctype.h>

#pragma inline_depth(0)

// INFERRED: Control flow follows the vendor implementation. Byte-exact codegen
// remains unverified; the target has a security cookie despite the required /GS-.
extern "C" CString __cdecl fn_006f4e60(const CString& text, int number)
{
    CString escaped;
    const char* src = text;
    char* dst = escaped.GetBuffer(text.GetLength() * 2);

    while (*src != 0)
    {
        if (*src == '&')
            *dst++ = '&';

        if (_ismbblead(*src))
            *dst++ = *src++;
        *dst++ = *src++;
    }

    *dst = 0;
    escaped.ReleaseBuffer();

    CString result;

    if (number == 0)
        return escaped;

    if (number < 10)
        result.Format("&%i %s", number, (const char*)escaped);
    else if (number == 10)
        result.Format("1&0 %s", (const char*)escaped);
    else
        result.Format("%i %s", number, (const char*)escaped);

    return result;
}
