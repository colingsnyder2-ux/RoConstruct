// =============================================================================
// AutoRecover_005a8eb0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a8eb0.cpp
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
