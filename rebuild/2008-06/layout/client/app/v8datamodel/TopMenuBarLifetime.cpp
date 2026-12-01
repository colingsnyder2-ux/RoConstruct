// =============================================================================
// GuiBuilder__TopMenuBarLifetime.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GuiBuilder__TopMenuBarLifetime.cpp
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

#include "gui/Gui.h"
#include "gui/GUI.h"
#include "util/object.h"

namespace RBX
{
TopMenuBar::TopMenuBar(const std::string& name, Layout::Style style, bool translucent)
{
	layoutStyle = Layout::HORIZONTAL;
	backdropColor = G3D::Color4::clear();
	visible = true;
	setName(name);
	layoutStyle = style;
	if (translucent) {
		// INFERRED: guarded local static (guard 00974e50 bit 0, storage 00974e40); the same 0.6f grey as
		static G3D::Color4 c(0.6f, 0.6f, 0.6f, 0.6f);
		backdropColor = c;
	}
}
}
