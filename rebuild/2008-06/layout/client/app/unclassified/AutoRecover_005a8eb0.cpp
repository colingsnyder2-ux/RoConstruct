// =============================================================================
// AutoRecover_005a8eb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a8eb0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: The target is a compiler-generated adjustor thunk: it subtracts 20 from

namespace RBX
{

extern char* sScriptContext;
char* sScriptContext = 0;

// INFERRED: primary base occupying 20 bytes (vptr + 16 bytes of data)
struct InstanceBase1 {
    int pad[4];
    InstanceBase1() {}
    virtual ~InstanceBase1() {}
};

// INFERRED: secondary base at offset 20, whose virtual destructor
// is reached through the adjustor thunk
struct InstanceBase2 {
    int pad2;
    InstanceBase2() {}
    virtual ~InstanceBase2() {}
};

class Instance : public InstanceBase1, public InstanceBase2 {
public:
    Instance() {}
    virtual ~Instance() {}
};

class ScriptContext;

// INFERRED: the mangled name encodes the non-type argument as the address of the
// char* variable sScriptContext ($1?sScriptContext@...), so a pointer parameter is used.
template<class T, class Base, char** Name>
class FactoryProduct : public Base {
public:
    // INFERRED: an explicit constructor forces the vtable to be emitted, and with it
    // the vector deleting destructor and its adjustor{20} thunk.
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

// The explicit instantiation emits the constructor, the vtable, the vector
// deleting destructor and the adjustor{20} thunk.
template class FactoryProduct<ScriptContext, Instance, &sScriptContext>;

} // namespace RBX
