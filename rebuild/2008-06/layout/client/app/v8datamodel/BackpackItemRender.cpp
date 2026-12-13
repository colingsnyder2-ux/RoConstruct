// =============================================================================
// BackpackItemRender.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/BackpackItemRender.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// 2008-06 native RBX::BackpackItem::render2d 005d05d0 (inactive), a row of the Hopper unit (class in the read-only
// native v8datamodel/Hopper.h: guiImageDraw +0x148, textureId +0x180; Widget::widgetState +0x144).
// Evidence (original 005d05d0, 830 bytes):
//   ServiceProvider::find<Workspace>(this) 00491e50; when it is set and its int at +0x43c (the native Workspace.h
//   imageServerViewHack, after the five CodeProfiler scoped_ptrs at +0x428..+0x438) is non-zero, the item fills the
//   canvas (Rect(GuiRoot::canvasSize 00974d78), low = Vector2::zero 00509ba0) and the backdrop is skipped; otherwise
//   getMyRect 00573310. GuiRoot::normalizedFontSize(12) 00573770; the number square is fromLowSize(low.x + 2,
//   high.y - 2 - side) with side = size().x * 0.2f (008249f8), as in LocalBackpackItem::render2d 005fb900.
//   Unless hacked: rect2d (Adorn slot 0x2c) of the item with translucentBackdrop 00573290. When isEnabled (slot 0x78):
//   rect2d of the number square in Color3::gray (00514a20, ICF with Vector3::minFinite), then drawFont2D (slot 0x34) of
//   StringConverter<int>::convertToString 005bdef0 of getParent()->findChildIndex(this) + 1 (00558ac0 on parent +0x104,
//   -1 without a parent) at the square centre, Color4(Color3::white 00514a60), Color4::clear 007baf10, XALIGN_CENTER,
//   YALIGN_CENTER, PROPORTIONAL_SPACING. drawSelected (slot 0x80) -> outlineRect2d (slot 0x28) 3.0f (0081e380)
//   Color3::green 005148e0. guiImageDraw.setImage(adorn, textureId) 00642750 -> GuiDrawImage::render2d 00642de0 with
//   isEnabled() || hacked and the rect inset by the font size; else Widget::render2d 00642520.
// PENDING: Instance::findChildIndex(const Instance*) const (00558ac0) is not declared by the core native
// v8tree/Instance.h (same blocker and proposal as LocalBackpackItem::render2d in LocalBackpack2008.cpp), so the body
// builds only with NATIVE_BACKPACK_ITEM_PENDING against a header carrying that declaration.
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Workspace.h"
#include "util/Utilities.h"

namespace RBX
{
#ifdef NATIVE_BACKPACK_ITEM_PENDING
	// 005d05d0. PARKED: a trial build with the findChildIndex declaration gave 840 of 830 bytes with the same calls,
	// branches and arithmetic; only the frame (0x8c vs 0x84) and the slots of rect / the getMyRect temporary differ
	// (tried the ternary with the flag set inside it and the flag set by a separate if: identical code).
// render2d body removed: exact copy provided by BackpackItemFix2008.obj (server src/2008-06/005d05d0.cpp)
#endif
}
