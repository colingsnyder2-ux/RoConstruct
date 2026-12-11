// =============================================================================
// AutoRecover_004ef150.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004ef150.cpp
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

// INFERRED: local declarations stand in for headers; the layout is guessed from the disassembly.
#include <stddef.h>
#include <new>

namespace G3D { class Vector3 { public: float x, y, z; }; }
namespace RBX
{
class GuidRegistryMutex { public: void lock(); void unlock(); };
enum NormalId { NORMAL_X_POS }; // INFERRED: exe ctor ??0CylinderAlongXMesh@ViewNew@RBX@@QAE@ABVVector3@G3D@@W4NormalId@2@@Z
namespace ViewNew
{
class CylinderAlongXMesh {
public:
    CylinderAlongXMesh(const G3D::Vector3& v, RBX::NormalId normalId);
};
}
}

extern "C" int __fastcall fn_004e8690(void* self, int unusedEdx, int a1, int a2);
extern "C" void* __fastcall fn_006a0920(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004ea140(void* self, int unusedEdx, int a1);

namespace boost { void call_once(void (*f)(), long& flag); }

struct Registry {
    char pad[0x10];
    RBX::GuidRegistryMutex mutex;   // +0x10
    char pad2[0x0b];
    char map[0x20];                 // +0x1c
};

extern Registry* g_registry;        // 0x97272c
extern long g_registryOnce;         // 0x972744
extern void registryInit();         // 0x4d9810
extern void __fastcall setPointer(int* slot, int unusedEdx, void* p); // 0x598fa0

struct Guard {
    RBX::GuidRegistryMutex* m;
    explicit Guard(RBX::GuidRegistryMutex* mm) : m(mm) { m->lock(); }
    ~Guard() { m->unlock(); }
};

extern "C" RBX::ViewNew::CylinderAlongXMesh* fn_004ef150(const G3D::Vector3* v, int normalId)
{
    boost::call_once(registryInit, g_registryOnce);
    Registry* r = g_registry;
    Guard lock(&r->mutex);

    G3D::Vector3 key = *v;
    int iter[2];
    fn_004e8690(r->map, 0, (int)&iter[0], (int)&key);

    if (iter[1] == 0) {
        void* mem = fn_006a0920(0, 0, 0x8c);
        RBX::ViewNew::CylinderAlongXMesh* m = mem ? new (mem) RBX::ViewNew::CylinderAlongXMesh(*v, (RBX::NormalId)normalId) : 0;
        int slot = fn_004ea140(r->map, 0, (int)&key);
        setPointer((int*)slot, 0, m);
        return m;
    }
    return *(RBX::ViewNew::CylinderAlongXMesh**)(iter[1] + 0x1c);
}
