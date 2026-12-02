// =============================================================================
// AutoRecover_005c9ac0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005c9ac0.cpp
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

// INFERRED: no headers were available, so the layout is a local analog. Bases are
namespace RBX
{
extern char* sScript;
class Script;
class Instance;

namespace Stats
{
class Item {
public:
    Item();
    virtual ~Item();
    char pad[0x0c];
};
}

struct B10 { virtual void f10(); };
struct B14 { virtual void f14(); };
struct B20 { virtual void f20(); };
struct B24 { virtual void f24(); char p[0x1c]; };
struct B44 { virtual void f44(); char p[0x1c]; };
struct B64 { virtual void f64(); char p[0x1c]; };
struct B84 { virtual void f84(); char p[0x1c]; };
struct BA4 { virtual void fa4(); char p[0x1c]; };
struct BC4 { virtual void fc4(); char p[0x1c]; };

template<class T, class Base, char*& Name>
class FactoryProduct : public Stats::Item {
protected:
    FactoryProduct();
    B10 b10; B14 b14; B20 b20; B24 b24; B44 b44; B64 b64; B84 b84; BA4 ba4; BC4 bc4;
};

template<class T, class Base, char*& Name>
FactoryProduct<T, Base, Name>::FactoryProduct() : Stats::Item() {}

template class FactoryProduct<Script, Instance, sScript>;
}
