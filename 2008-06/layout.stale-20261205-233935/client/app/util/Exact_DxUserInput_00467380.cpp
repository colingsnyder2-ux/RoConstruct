// =============================================================================
// Exact_DxUserInput_00467380.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Exact_DxUserInput_00467380.cpp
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
	// INFERRED: 00467380 belongs to DxUserInput, not CSettingsDialog: its caller is
	bool DxUserInput::sub_00467380() const
	{
		CRect rect;
		window->GetClientRect(&rect);
		CPoint point(rect.left, rect.top);
		long x = point.x;
		long y = point.y;
		window->ClientToScreen(&point);

		if (point.x != x || point.y != y)
			return false;
		return true;
	}
}
