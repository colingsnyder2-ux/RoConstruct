// =============================================================================
// Chunk__AutoRecover_004e7a70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Chunk__AutoRecover_004e7a70.cpp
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

// INFERRED: Unverified draft; byte-exact code generation is not established.

namespace RBX { namespace RenderBase { class AggregateChunk; } }
namespace PlayerNativeMaterial { class MaterialBase; }

namespace G3D
{

class WeakReferenceCountedPointerBase {
public:
    virtual ~WeakReferenceCountedPointerBase() {}
};

template<class T>
class WeakReferenceCountedPointer;

template<>
class WeakReferenceCountedPointer<PlayerNativeMaterial::MaterialBase> {
public:
    void zeroPointer();
};

template<class T>
class WeakReferenceCountedPointer : public WeakReferenceCountedPointerBase {
    T* pointer;

public:
    virtual ~WeakReferenceCountedPointer() {
        reinterpret_cast<
            WeakReferenceCountedPointer<PlayerNativeMaterial::MaterialBase>*
        >(this)->zeroPointer();
    }
};

template class WeakReferenceCountedPointer<RBX::RenderBase::AggregateChunk>;

}
