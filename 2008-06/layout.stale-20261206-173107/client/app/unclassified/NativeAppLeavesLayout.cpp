// =============================================================================
// Exact_NativeAppLeaves2008Layout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Exact_NativeAppLeaves2008Layout.cpp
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

#include <stddef.h>
#include "AppLeaves2008/RbxDocTemplates2008.h"
#include "AppLeaves2008/EventHandler2008.h"
#include "AppLeaves2008/RobloxCrashReporter2008.h"

struct RbxPlayDocTemplateLayout : CRbxPlayDocTemplate {
    static void check();
};
void RbxPlayDocTemplateLayout::check()
{
    typedef char DocSize[sizeof(CRbxDocTemplate) == 0x90 ? 1 : -1];
    typedef char MultiSize[sizeof(CMultiDocTemplate) == 0x90 ? 1 : -1];
    typedef char PlaySize[sizeof(CRbxPlayDocTemplate) == 0x98 ? 1 : -1];
    typedef char PlayDocument[offsetof(RbxPlayDocTemplateLayout, playDocument) == 0x90 ? 1 : -1];
    typedef char LastError[offsetof(RbxPlayDocTemplateLayout, lastError) == 0x94 ? 1 : -1];
    typedef char Untitled[offsetof(RbxPlayDocTemplateLayout, m_nUntitledCount) == 0x8c ? 1 : -1];
}

CDocTemplate* NativeAppLeaves2008MakeDocTemplate(UINT id, CRuntimeClass* doc, CRuntimeClass* frame, CRuntimeClass* view)
{
    return new CRbxDocTemplate(id, doc, frame, view);
}
CDocTemplate* NativeAppLeaves2008MakePlayDocTemplate(UINT id, CRuntimeClass* doc, CRuntimeClass* frame, CRuntimeClass* view)
{
    return new CRbxPlayDocTemplate(id, doc, frame, view);
}

struct EventHandlerLayout : EventHandler {
    static void check();
};
void EventHandlerLayout::check()
{
    typedef char Size[sizeof(EventHandler) == 0x30 ? 1 : -1];
    typedef char Handler[offsetof(EventHandlerLayout, handler) == 0x08 ? 1 : -1];
    typedef char RefCount[offsetof(EventHandlerLayout, refCount) == 0x28 ? 1 : -1];
}

struct RobloxCrashReporterLayout : RobloxCrashReporter {
    static void check();
};
void RobloxCrashReporterLayout::check()
{
    typedef char Size[sizeof(RobloxCrashReporter) == 0x7d0 ? 1 : -1];
    typedef char Controls[offsetof(RobloxCrashReporterLayout, controls) == 0x04 ? 1 : -1];
    typedef char AppName[offsetof(RobloxCrashReporterLayout, controls.appName) == 0x08 ? 1 : -1];
    typedef char AppVersion[offsetof(RobloxCrashReporterLayout, controls.appVersion) == 0x88 ? 1 : -1];
    typedef char Path[offsetof(RobloxCrashReporterLayout, controls.pathToMinidump) == 0x108 ? 1 : -1];
    typedef char Type[offsetof(RobloxCrashReporterLayout, controls.minidumpType) == 0x7cc ? 1 : -1];
}
