// =============================================================================
// CMainFramePropertyGrid.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/CMainFramePropertyGrid.cpp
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

#include "CMainFrame.h"
#include "v8datamodel/ToolsPart.h"
#include <Controls/XTColorDialog.h>
#include <G3D/Color3uint8.h>

void CMainFrame::handle_431160(NMHDR*, LRESULT*)
{
	G3D::Color3uint8 rgb(RBX::FillTool::color.get().color3());
	unsigned long color = (((unsigned long)rgb.b << 8) | rgb.g) << 8;
	color |= rgb.r;
	CXTColorDialog dialog(color, color, CPS_XT_SHOW3DSELECTION, this);
	if (dialog.DoModal() == 1) {
		COLORREF selectedColor = dialog.GetColor();
		RBX::FillTool::color.set(RBX::BrickColor::closest(G3D::Color3uint8(GetRValue(selectedColor), GetGValue(selectedColor), GetBValue(selectedColor))));
	}
}
