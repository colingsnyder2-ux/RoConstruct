// =============================================================================
// NetworkMiscP.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscP.cpp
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

// 00492a90: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "Network/Player.h"

namespace boost {

template<class Target, class Source>
Target polymorphic_cast(Source* x);

template<>
RBX::Network::Player* polymorphic_cast<RBX::Network::Player*, RBX::Reflection::DescribedBase>(RBX::Reflection::DescribedBase* x)
{
	RBX::Network::Player* tmp = dynamic_cast<RBX::Network::Player*>(x);
	if (tmp == 0)
		throw std::bad_cast("bad cast");
	return tmp;
}

}

// INFERRED: Src/Dst are opaque polymorphic types; real names unknown (TDs 0x92907c / 0x92e15c).
// Src has a parent pointer at +0x104 (vptr + 0x100 bytes of unknown members).
struct Dst;
struct Src {
    virtual ~Src() {}
    char pad[0x100];
    Src* parent; // +0x104
};
struct Dst : Src {
};

extern "C" void* __fastcall fn_004530f0(Dst* self, int unusedEdx);

// INFERRED: cdecl; walks the parent chain to the first Dst ancestor-or-self, then tail-calls fn_004530f0.
extern "C" void* fn_00492e00(Src* node)
{
    for (; node; node = node->parent) {
        Dst* d = dynamic_cast<Dst*>(node);
        if (d)
            return fn_004530f0(d, 0);
    }
    return 0;
}
