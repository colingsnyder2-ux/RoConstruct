// =============================================================================
// AutoRecover_005b2d00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005b2d00.cpp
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

// INFERRED: no class headers were available. The target is a compiler-generated

namespace RBX
{

extern const char* const sHat;

class Accoutrement {
public:
    Accoutrement() {}
    virtual ~Accoutrement() {}
    // INFERRED: pad so that the secondary base starts at offset 196 (vptr + 192)
    char pad[192];
};

class Hat : public Accoutrement {
public:
    Hat() {}
    virtual ~Hat() {}
};

// INFERRED: secondary polymorphic base placed after Hat at offset 196
class IFactoryBase {
public:
    IFactoryBase() {}
    virtual ~IFactoryBase() {}
};

template<class T, class Base, const char* const* Name>
class FactoryProduct : public T, public IFactoryBase {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

const char* const sHat = "Hat";

template class FactoryProduct<Hat, Accoutrement, &sHat>;

} // namespace RBX
