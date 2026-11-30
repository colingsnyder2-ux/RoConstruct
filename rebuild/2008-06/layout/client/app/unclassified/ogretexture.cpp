// =============================================================================
// 006ba510.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/006ba510.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <windows.h>

struct CComCtlWrapperLayout {
    char padding[0x9c];
    FARPROC m_pfnImageList_GetImageInfo;
};

void __fastcall sub_006ba510(CComCtlWrapperLayout* self, void* /*edx*/, FARPROC* result)
{
    if (!self->m_pfnImageList_GetImageInfo)
        self->m_pfnImageList_GetImageInfo = ::GetProcAddress(::GetModuleHandleA("comctl32.dll"), "ImageList_GetImageInfo");
    *result = self->m_pfnImageList_GetImageInfo;
}
