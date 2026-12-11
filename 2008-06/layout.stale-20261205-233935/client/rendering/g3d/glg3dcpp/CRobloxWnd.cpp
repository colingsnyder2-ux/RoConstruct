// =============================================================================
// CRobloxWnd.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/CRobloxWnd.cpp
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

#include "CRobloxView.h"
#include "GLG3D/GWindow.h"
// RBX::ContentProvider: only the name is needed (CRobloxView.h already sees util/ContentProvider.h).
#include "v8datamodel/DataModel.h"

namespace RBX
{
	extern ContentProvider* guiContentProvider;   // 00974d74
	class Adorn;
	class ContentProvider;
}

void CRobloxWnd::finishAttach()
{
	adorn->makeCurrent();
	RBX::ContentProvider* provider;
	if (dataModelPtr)
		provider = dataModelPtr->create<RBX::ContentProvider>();
	else
		provider = NULL;
	RBX::guiContentProvider = provider;
	// INFERRED: +0xb4 (CRobloxView.h slot_b4) is the Adorn* that 005756e0 DataModel::buildGui takes.
	dataModelPtr->buildGui(slot_b4.get());
	RBX::guiContentProvider = NULL;
}
