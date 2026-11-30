// =============================================================================
// AutoRecover_00551d50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00551d50.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the class layout is unknown. The original is a compiler-generated
#include <new>

namespace RBX
{
class TextureProxyBase {
public:
    virtual ~TextureProxyBase();
};
}

namespace PlayerNativeMaterial
{
class TextureProxyBase : public RBX::TextureProxyBase {
};
}

extern "C" void* __fastcall fn_00551d50(PlayerNativeMaterial::TextureProxyBase* self, int unusedEdx, unsigned int flags)
{
    // INFERRED: explicit non-virtual call to the destructor at 0x551cf0
    self->RBX::TextureProxyBase::~TextureProxyBase();
    if (flags & 1)
        ::operator delete(self);
    return self;
}
