// =============================================================================
// Exact_NativeMouseLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Exact_NativeMouseLayout.cpp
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

#include <stddef.h>
#include "v8datamodel/Mouse.h"

struct NativeMouseLayout
{
	static size_t mouseSize() { return sizeof(RBX::Mouse); }
	static size_t lastEvent() { return offsetof(RBX::Mouse, lastEvent); }
	static size_t icon() { return offsetof(RBX::Mouse, icon); }
	static size_t command() { return offsetof(RBX::Mouse, command); }
};

size_t nativeMouseSize() { return NativeMouseLayout::mouseSize(); }
size_t nativeMouseLastEvent() { return NativeMouseLayout::lastEvent(); }
size_t nativeMouseIcon() { return NativeMouseLayout::icon(); }
size_t nativeMouseCommand() { return NativeMouseLayout::command(); }
size_t nativeUIEventSize() { return sizeof(RBX::UIEvent); }
size_t nativeTextureIdSize() { return sizeof(RBX::TextureId); }
size_t nativeInstanceSize() { return sizeof(RBX::Instance); }
