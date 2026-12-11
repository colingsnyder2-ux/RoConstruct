// =============================================================================
// AutoRecover_0048bc20.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048bc20.cpp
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

// INFERRED: disassembly builds a 0x16c-byte object via malloc + ctor and hands it to
#include <stdlib.h>
#include <new>
#include <boost/shared_ptr.hpp>

namespace RBX
{
    class Instance { public: virtual ~Instance() {} };
    class BodyVelocity : public Instance { char pad[0x168]; public: BodyVelocity(); };

    template<class T> struct Creatable {
        struct Deleter {
            template<class U> void operator()(U* p) const { delete p; }
        };
        template<class U> static boost::shared_ptr<U> create();
    };

    template<> template<>
    boost::shared_ptr<BodyVelocity> Creatable<Instance>::create<BodyVelocity>()
    {
        Creatable<Instance>::Deleter d;
        void* mem = malloc(0x16c);
        BodyVelocity* p = mem ? new (mem) BodyVelocity() : 0;
        return boost::shared_ptr<BodyVelocity>(p, d);
    }
}
