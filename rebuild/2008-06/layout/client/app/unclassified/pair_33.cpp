// =============================================================================
// AutoRecover_00540fb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00540fb0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <ios>
#include <new>

// INFERRED: minimal declaration of RakNet::BitStream; only GetWriteOffset is needed here.
namespace RakNet
{
class BitStream {
public:
    int GetWriteOffset() const;
};
}

extern "C" int __fastcall fn_00542770(void* self, int unusedEdx, int a1);

// INFERRED: the class derives from std::ios_base (ios_base ctor is called first),
// then its vtable is set, the dword at +4 is cleared, and an init helper is called
// with the BitStream write offset.
struct Fn00540fb0Stream : public std::ios_base {
    Fn00540fb0Stream(RakNet::BitStream* bs)
        : std::ios_base()
    {
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 4) = 0;
        fn_00542770(this, 0, bs->GetWriteOffset());
    }
    virtual ~Fn00540fb0Stream() {}
};

extern "C" void* __fastcall fn_00540fb0(void* self, int unusedEdx, RakNet::BitStream* bs)
{
    return new (self) Fn00540fb0Stream(bs);
}
