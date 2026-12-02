// =============================================================================
// ChatEnter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/ChatEnter.cpp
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

#include "ChatEnter.h"

ChatEnter::ChatEnter() {}
ChatEnter::~ChatEnter() {}

// 2008-06 native ChatEnter::process (inactive), the GuiTarget::process override of the chat widget (ChatEnter.h).
// It sits with CChatPrompt in the application range 00411000 (ChatEnter ctor / dtor in ChatEnter.cpp).
#include "CChatPrompt.h"

// 00411300: thiscall on the GuiTarget subobject (owner at +0x14 = GuiTarget vptr +4, GuiItem focus +8, guiSize +0x10,
// ChatEnter::owner after them), hidden GuiResponse return, `ret 8`. A KEY_DOWN (10) of SDLK_SLASH (0x2f) posts
// WM_USER + 0x68 (0x468, CChatPrompt::OnFocusMessage in its message map) to the prompt window (m_hWnd +0x20) and
// returns GuiResponse::used() {USED, NULL}; anything else returns notUsed() {NOT_USED, NULL}.
RBX::GuiResponse ChatEnter::process(const RBX::GuiEvent& event)
{
	if (event.eventType == RBX::UIEvent::KEY_DOWN && event.key == SDLK_SLASH)
	{
		owner->PostMessage(WM_USER + 0x68, 0, 0);
		return RBX::GuiResponse::used();
	}
	return RBX::GuiResponse::notUsed();
}
