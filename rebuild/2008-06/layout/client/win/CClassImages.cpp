// =============================================================================
// CClassImages.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/CClassImages.cpp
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

#include "CClassImages.h"
#include <XTToolkitPro.h>
#include <stdexcept>
#include <string>

CClassImages::CClassImages()
{
	BOOL alpha = FALSE;
	HBITMAP handle = CXTPImageManagerIcon::LoadBitmapFromResource(MAKEINTRESOURCE(133), &alpha);
	CBitmap bitmap;
	bitmap.Attach(handle);
	if (alpha) {
		if (!Create(16, 16, ILC_COLOR32, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, &bitmap) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	} else {
		if (!Create(16, 16, 0xff, 0, 0))
			throw std::runtime_error("Unable to create CClassImages");
		if (Add(&bitmap, RGB(255, 0, 255)) == -1)
			throw std::runtime_error("Unable to add IDB_CLASSIMAGES");
	}
}

CClassImages::~CClassImages() {}
