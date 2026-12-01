// =============================================================================
// Http__HttpResultCheck.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Http__HttpResultCheck.cpp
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

#include <windows.h>
#include <stdexcept>
#include <G3D/format.h>
#include "util/Http.h"

void RBX::Http::checkHttpResult(bool success, const char* message)
{
    if (!success) {
        DWORD error = GetLastError();
        char text[256];
        if (!FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, error, MAKELANGID(LANG_NEUTRAL, SUBLANG_SYS_DEFAULT), text, sizeof(text), NULL))
            throw std::runtime_error(G3D::format("%s: %s, err=0x%X", url.c_str(), message, error));
        throw std::runtime_error(G3D::format("%s: %s, %s", url.c_str(), message, text));
    }
}
