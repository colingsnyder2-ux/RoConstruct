// =============================================================================
// DxUserInput__DonorCtx_004672a0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DxUserInput__DonorCtx_004672a0.cpp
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

#include "util/DxUserInput.h"

namespace RBX
{
	UIEvent::UIEvent(UserInputBase* userInput, EventType eventType, G3D::Vector2int16 windowSize)
		: eventType(eventType),
		  userInput(userInput),
		  mousePosition(0, 0),
		  mouseDelta(0, 0),
		  windowSize(windowSize)
	{
	}

	bool DxUserInput::sub_00467380() const
	{
		CRect rect;
		window->GetClientRect(&rect);

		CPoint clientOrigin = rect.TopLeft();
		CPoint screenOrigin = clientOrigin;
		window->ClientToScreen(&screenOrigin);

		if (screenOrigin == clientOrigin)
			return true;
		return false;
	}

	G3D::Rect2D DxUserInput::sub_004673f0() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		return G3D::Rect2D(G3D::Vector2(rect.Width(), rect.Height()));
	}

	G3D::Vector2int16 DxUserInput::sub_00467440() const
	{
		G3D::Rect2D rect = sub_004673f0();
		return G3D::Vector2int16((G3D::int16)rect.width(), (G3D::int16)rect.height());
	}
}
