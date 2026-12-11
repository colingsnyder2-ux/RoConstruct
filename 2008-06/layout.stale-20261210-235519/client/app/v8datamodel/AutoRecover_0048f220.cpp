// =============================================================================
// AutoRecover_0048f220.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_0048e000-0048ffff.cpp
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

#include <stdlib.h>
#include <new>

// INFERRED: no headers were provided, so the minimal declarations are local.
namespace boost
{
    template<class T> class shared_ptr {
    public:
        T* px;
        void* pn;
        template<class Y, class D> shared_ptr(Y* p, D d);
    };
}

namespace RBX
{

class Instance {};

// INFERRED: the callee at 0x5d30c0 is named SpawnerService::SpawnerService in
// the disassembly, so DebrisService is constructed through that symbol.
// INFERRED: a class-level operator new calling malloc gives the EH state
// around the new-expression seen in the original.
class DebrisService : public Instance {
public:
    char data[0x14c];
    DebrisService();
    static void* operator new(size_t n) { return malloc(n); }
    static void operator delete(void* p) { free(p); }
};

template<class Base>
class Creatable {
public:
    // INFERRED: Deleter is a 4-byte by-value object whose constructor zeroes
    // the full dword and then the first byte (the original emits both stores
    // before the malloc call).
    class Deleter { // INFERRED: exe/defining units mangle Deleter as class (V)
    public:
        union { int i; char c; } u;
        Deleter() { u.i = 0; u.c = 0; }
    };

    template<class T>
    static boost::shared_ptr<T> create();
};

template<>
template<>
boost::shared_ptr<DebrisService> Creatable<Instance>::create<DebrisService>()
{
    Deleter d;
    return boost::shared_ptr<DebrisService>(new DebrisService(), d);
}

} // namespace RBX
