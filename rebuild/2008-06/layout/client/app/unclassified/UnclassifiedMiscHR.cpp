// =============================================================================
// AutoRecover_007fde30.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_007fde30.cpp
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

// INFERRED: local stand-ins for the real headers; the compiler generates the

namespace RBX
{
    class TextureId {};
    namespace Reflection
    {
        // INFERRED: base descriptor with a vtable (its pointer is reset in the destructor)
        class PropDescriptorBase {
        public:
            PropDescriptorBase() {}
            virtual __forceinline ~PropDescriptorBase() {}
            int pad[5];
        };

        // INFERRED: owned heap buffer at offset 0x18
        struct OwnedBuffer {
            char* p;
            OwnedBuffer() : p(0) {}
            __forceinline ~OwnedBuffer() { if (p) delete p; }
        };

        template<class T, int B>
        class BoundProp : public PropDescriptorBase {
        public:
            OwnedBuffer heapData;
            BoundProp() {}
            virtual __forceinline ~BoundProp() {}
        };
    }
    class Sky {
    public:
        static Reflection::BoundProp<TextureId, 1> prop_SkyRt;
    };
    Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt;
}
