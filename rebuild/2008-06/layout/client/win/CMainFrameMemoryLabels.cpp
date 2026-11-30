// =============================================================================
// MainFrm__CMainFrameMemoryLabels.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/win/MainFrm__CMainFrameMemoryLabels.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "CMainFrame.h"
#include "util/Log.h"
#include <GLG3D/Texture.h>
#include <GLG3D/VARArea.h>

void CMainFrame::handle_42ed20(CCmdUI* ui)
{
    std::string value = RBX::Log::formatMem(G3D::VARArea::sizeOfAllVARAreasInMemory());
    CString text;
    text.Format("VAR %s", value.c_str());
    ui->SetText(text);
}

void CMainFrame::handle_42edd0(CCmdUI* ui)
{
    std::string value = RBX::Log::formatMem(G3D::Texture::sizeOfAllTexturesInMemory());
    CString text;
    text.Format("TEX %s", value.c_str());
    ui->SetText(text);
}
