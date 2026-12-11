// =============================================================================
// AutoRecover_005a8ea0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005a8ea0.cpp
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

// INFERRED: no class headers were available. This is a minimal stand-in layout in which
// FactoryProduct<ScriptContext, Instance, sScriptContext> has a secondary polymorphic base
// at offset 16. The compiler then emits the `vector deleting destructor'`adjustor{16}'
// thunk (sub ecx,0x10; jmp real vector deleting dtor) when the vtable is emitted.
// The thunk cannot be written directly in C++.
// INFERRED: an explicit constructor is provided so the explicit instantiation emits the
// vtable and with it the deleting-destructor thunks.

namespace RBX
{

extern char* sScriptContext;

class Instance {
public:
    Instance() {}
    virtual ~Instance() {}
protected:
    int pad[3]; // INFERRED: Instance + ScriptContext occupy 16 bytes up to the second base
};

class ScriptContext : public Instance {
public:
    ScriptContext() {}
    virtual ~ScriptContext() {}
};

// INFERRED: secondary base with a virtual destructor (the factory/creatable interface)
class FactoryBase {
public:
    FactoryBase() {}
    virtual ~FactoryBase() {}
};

template<class T, class B, char*& name>
class FactoryProduct : public T, public FactoryBase {
public:
    FactoryProduct() {}
protected:
    virtual ~FactoryProduct() {}
};

template class FactoryProduct<ScriptContext, Instance, sScriptContext>;

} // namespace RBX
