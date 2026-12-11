// =============================================================================
// Roblox__CRobloxCommandLineInfo.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/Roblox__CRobloxCommandLineInfo.cpp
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

#include "CRobloxCommandLineInfo.h"
#include "util/standardout.h"
#include <stdlib.h>

extern CString applicationBaseUrlText;
void nativeCommandLineBaseUrl(CString value)
{
    applicationBaseUrlText = value;
}

void CRobloxCommandLineInfo::ParseParam(const char* parameter, BOOL flag, BOOL last)
{
    if (flag28) {
        nativeCommandLineBaseUrl(parameter);
        flag28 = false;
        ParseLast(last);
        return;
    }
    if (flag29) {
        { std::string value(parameter); files.push_back(value); }
        flag29 = false;
        ParseLast(last);
        return;
    }
    if (flag) {
        if (CString("No3D").CompareNoCase(parameter) == 0) {
            noStartPage = true; ParseLast(last); return;
        }
        if (CString("Browser").CompareNoCase(parameter) == 0) {
            embeddedIde = true; ParseLast(last); return;
        }
        if (CString("BaseUrl").CompareNoCase(parameter) == 0) {
            flag28 = true; ParseLast(last); return;
        }
        if (CString("Script").CompareNoCase(parameter) == 0) {
            flag29 = true; ParseLast(last); return;
        }
    }
    CCommandLineInfo::ParseParam(parameter, flag, last);
}

CRobloxCommandLineInfo::CRobloxCommandLineInfo()
    : flag28(false), flag29(false), flag2a(false), flag2b(false),
      flag2c(false), flag2d(false), embeddedIde(false), noStartPage(false)
{
    if (__argc > 0) {
        std::string command;
        for (int i = 0; i < __argc; ++i) {
            if (i) command += " ";
            command += __argv[i];
        }
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_INFO, command.c_str());
    }
}

void destroyCommandLineInfo(CRobloxCommandLineInfo* info)
{
    info->CRobloxCommandLineInfo::~CRobloxCommandLineInfo();
}
