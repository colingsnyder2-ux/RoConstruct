// =============================================================================
// LogManager__AppLeaves2008CrashReporter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/LogManager__AppLeaves2008CrashReporter.cpp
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

#include <afxwin.h>
#include <string.h>
#include <atlbase.h>
#include "AppLeaves2008/RobloxCrashReporter2008.h"
#include "VersionInfo.h"

inline CrashReporter::CrashReporter()
{
    singleton = this;
}

RobloxCrashReporter::RobloxCrashReporter(const char* pathToMinidump, const char* appName, MINIDUMP_TYPE minidumpType)
{
    controls.minidumpType = minidumpType;
    controls.actionToTake = 0xc;
    strcpy(controls.pathToMinidump, pathToMinidump);
    strcpy(controls.appName, appName);
    CVersionInfo info;
    info.Load(ATL::_AtlBaseModule.GetModuleInstance());
    CString version = info.GetFileVersionAsString();
    strcpy(controls.appVersion, version);
}

LONG RobloxCrashReporter::ProcessException(EXCEPTION_POINTERS* ExceptionInfo)
{
    LONG result = CrashReporter::ProcessException(ExceptionInfo);
    static bool messageShown = silentCrashReport;
    if (!messageShown)
    {
        messageShown = true;
        MessageBoxA(NULL, "An unexpected error occurred and ROBLOX needs to quit.  We're sorry!", "ROBLOX Crash", MB_OK);
    }
    return result;
}
