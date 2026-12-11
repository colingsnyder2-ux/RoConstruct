// =============================================================================
// AutoRecover_00583840.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_00583840.cpp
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

// INFERRED: the target is a compiler-generated adjustor thunk: it subtracts 16 from `this`
// INFERRED: no native headers were found, so minimal local stand-in declarations are used.
// INFERRED: layout is a 16-byte polymorphic primary base (vptr + 12 bytes), followed by a
// INFERRED: MSVC only puts the vector deleting destructor (??_E) in the vftable, instead of

namespace RBX
{

    // Declaration only: the definition is char sModel[] = "Model" (NativeWorkspaceClassNames.cpp); a second
    // null char* definition here broke ODR (auto/odrdiff.json: sizes 4 vs 10/47) and could win at link time.
    extern char* sModel; // INFERRED: non-const char* variable used as the template argument

    class Instance {
    public:
        Instance() {}
        virtual ~Instance() {}
        int instancePad[3];
    };

    class PVInstance : public Instance {
    public:
        PVInstance() {}
    };

    class ModelInstance : public PVInstance {
    public:
        ModelInstance() {}
    };

    class DtorBase {
    public:
        DtorBase() {}
        virtual ~DtorBase() {}
    };

    template<class T, class Base, char*& name>
    class FactoryProduct : public T, public DtorBase {
    public:
        FactoryProduct() {}
        // INFERRED: helper that forces vector deleting destructor generation
        static void destroyArray(FactoryProduct* p) { delete[] p; }
    protected:
        virtual ~FactoryProduct() {}
    };

    template class FactoryProduct<ModelInstance, PVInstance, sModel>;
}
