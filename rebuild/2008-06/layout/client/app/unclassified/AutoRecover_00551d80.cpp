// =============================================================================
// AutoRecover_00551d80.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00551d80.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no class header is available for TextureProxy, so this is written as an
#include <new>

namespace RBX { namespace Render { class TextureProxy; } }

extern "C" void __fastcall fn_00551db0(RBX::Render::TextureProxy* self, int unusedEdx);

extern "C" void* __fastcall fn_00551d80(RBX::Render::TextureProxy* self, int unusedEdx, unsigned int flags)
{
    fn_00551db0(self, 0);
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}
