// =============================================================================
// AutoRecover_00565550.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00565550.cpp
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

// INFERRED: the target is a compiler-generated adjustor thunk (ecx -= 16, then jmp to the
// INFERRED: the layout is a 16-byte primary base (Item) followed by a secondary base

namespace RBX
{

extern const char* const sDebugSettings;

class DebugSettings;

namespace GlobalSettings
{
    // INFERRED: primary base occupying bytes 0..15 (vptr plus 12 bytes of data)
    class Item {
        int data[3];
    public:
        virtual ~Item() {}
    };
}

// INFERRED: secondary base with its own vptr at offset 16
template<class T>
class FactoryProduct {
    int pad;
public:
    virtual ~FactoryProduct() {}
};

// INFERRED: the template argument is the address of the string constant, which matches
// the "$1?sDebugSettings@2@3QBDB" mangling.
template<class T, class Base, const char* const* Name>
class DescribedCreatable : public Base, public FactoryProduct<T> {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

// The explicit instantiation emits the vtable, the deleting destructors and the {16} adjustor thunk.
template class DescribedCreatable<DebugSettings, GlobalSettings::Item, &sDebugSettings>;

} // namespace RBX
