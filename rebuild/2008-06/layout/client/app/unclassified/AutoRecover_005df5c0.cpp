// =============================================================================
// AutoRecover_005df5c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005df5c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: no headers were shown, so the types below are minimal local stand-ins.

namespace RBX
{

class Script;
extern char* sScript;

// INFERRED: stand-in for the real RBX::Instance; the real one has several vtable subobjects.
class Instance {
public:
    Instance();
    virtual ~Instance() {}
};

template<class T, class Base, char** Name>
class FactoryProduct : public Base {
protected:
    FactoryProduct() : Base() {}
};

} // namespace RBX

// Force emission of the constructor for this instantiation.
template RBX::FactoryProduct<RBX::Script, RBX::Instance, &RBX::sScript>::FactoryProduct();
