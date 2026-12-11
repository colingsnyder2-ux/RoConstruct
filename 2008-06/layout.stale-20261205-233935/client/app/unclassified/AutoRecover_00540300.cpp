// =============================================================================
// AutoRecover_00540300.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540300.cpp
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

#include <new>

// INFERRED: the original unit was compiled without optimization (ebp frame,
// "this" spilled to [ebp-4]), so optimization is turned off for this code.
#pragma optimize("", off)

namespace RBX
{
namespace RenderNew
{
// INFERRED: minimal class declaration; the real header was not provided.
// The destructor is only declared, not defined, so the compiler emits a
// call to ??1TextureProxy@RenderNew@RBX@@UAE@XZ (0x7ae3b0) from the
// compiler-generated deleting destructor (the target function).
class TextureProxy {
public:
    TextureProxy() {}
    virtual ~TextureProxy();
};
}
}

namespace {
// INFERRED: file-local helper that odr-uses the inline constructor, forcing the
// compiler to emit TextureProxy's vtable and with it the compiler-generated
// __thiscall deleting destructor (this function). Not a definition of the target.
RBX::RenderNew::TextureProxy* emitTextureProxyVtable(void* mem)
{
    return new (mem) RBX::RenderNew::TextureProxy();
}

// Keep the helper referenced so it (and the vtable) is not discarded.
RBX::RenderNew::TextureProxy* (* volatile s_keepTextureProxyVtable)(void*) = &emitTextureProxyVtable;
}
