// =============================================================================
// CComCtlWrapperRecovery_00422000.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CComCtlWrapperRecovery_00422000.cpp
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

int keep_CComCtlWrapperRecovery_00422000() {
    CComCtlWrapper w;
    CComCtlWrapper::ImageList_EndDrag_Type (CComCtlWrapper::*p0)() = &CComCtlWrapper::GetProcAddress_ImageList_EndDrag;
    CComCtlWrapper::ImageList_DragEnter_Type (CComCtlWrapper::*p1)() = &CComCtlWrapper::GetProcAddress_ImageList_DragEnter;
    CComCtlWrapper::ImageList_DragLeave_Type (CComCtlWrapper::*p2)() = &CComCtlWrapper::GetProcAddress_ImageList_DragLeave;
    CComCtlWrapper::ImageList_DragMove_Type (CComCtlWrapper::*p3)() = &CComCtlWrapper::GetProcAddress_ImageList_DragMove;
    CComCtlWrapper::ImageList_DragShowNolock_Type (CComCtlWrapper::*p4)() = &CComCtlWrapper::GetProcAddress_ImageList_DragShowNolock;
    (w.*p0)();
    (w.*p1)();
    (w.*p2)();
    (w.*p3)();
    (w.*p4)();
    return 0;
}
