// =============================================================================
// AutoRecover_00428050.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00428050.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <afx.h>
#include <shlwapi.h>
#include <string>
#include <new>
#include <string.h>

// INFERRED: layout of the owning object; only the std::string at +0x30 is used.
struct LogOwner {
    char pad[0x30];
    std::string name;
};

// Free stdcall function returning a CString through a hidden pointer.
// The disassembly loads ecx with this+4 before the call; that is probably dead, so it is ignored here.
CString __stdcall logDirectory();

// INFERRED: arg1 is the hidden return slot (std::string*), arg2 is the suffix (const char*).
extern "C" std::string* __fastcall fn_00428050(LogOwner* self, int unusedEdx,
                                               std::string* out, const char* suffix)
{
    CString path = logDirectory();

    std::string fileName("log_");
    fileName += self->name;
    fileName.erase(12, std::string::npos);
    fileName.erase(4, 3);
    fileName += suffix;
    fileName += ".txt";

    const char* file = fileName.c_str();
    int need = (int)strlen(file) + path.GetLength() + 1;
    PathAppendA(path.GetBuffer(need), file);
    path.ReleaseBuffer(-1);

    new (out) std::string((LPCSTR)path);
    return out;
}
