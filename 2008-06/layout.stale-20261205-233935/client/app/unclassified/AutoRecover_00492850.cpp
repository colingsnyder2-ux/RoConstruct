// =============================================================================
// AutoRecover_00492850.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00492850.cpp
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

// INFERRED: no headers were provided for this class. The target is a compiler-generated
// `vector deleting destructor'`adjustor{16}' thunk (sub ecx,16 ; jmp real vdtor).
// It cannot be written by hand, so this declares a layout whose virtual destructor
// overrides a secondary-base virtual destructor at offset 16, and the compiler then
// emits the thunk itself. The base names and sizes are guesses.

namespace RBX
{

namespace Network
{
    // Mangled as ?sPlayer@Network@RBX@@3PADA, i.e. a plain char*.
    extern char* sPlayer;
}

// INFERRED: primary base, 16 bytes (vptr + 3 dwords)
class Instance {
public:
    int pad0, pad1, pad2;
    Instance() : pad0(0), pad1(0), pad2(0) {}
    virtual ~Instance() {}
    virtual void instanceVirtual() {}
};

// INFERRED: secondary base at offset 16 with its own virtual destructor
class SecondaryBase {
public:
    SecondaryBase() {}
    virtual ~SecondaryBase() {}
    virtual void secondaryVirtual() {}
};

namespace Network
{
    class Player : public Instance, public SecondaryBase {
    public:
        Player() {}
        virtual ~Player() {}
    };
}

// INFERRED: the third template parameter is a pointer to the name variable (char**),
// matching the $1?sPlayer@23@3PADA mangling.
template<class T, class Base, char** name>
class FactoryProduct : public T {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

template class FactoryProduct<Network::Player, Instance, &Network::sPlayer>;

} // namespace RBX
