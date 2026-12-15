// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/g3d-6.09/source/include
// INFERRED: cache lookup of a material by tint, with a weak-pointer map under GuidRegistryMutex.
// Signature guessed from the disassembly (ret 16: out pointer plus Color3 passed by value in 3 dwords).
// Every callee is declared as an opaque fn_ extern. The body is only a best-effort sketch. It has not been compiled or diffed.

#include "util/GuidRegistry.h"

struct Color3Args { float r, g, b; };

// (fn_00557330 boost::call_once declaration removed 2026-12-12: no call sites in this TU.)
#include "G3D/ReferenceCount.h"
namespace PlayerNativeMaterial {
class MaterialBase : public G3D::ReferenceCountedObject {};
struct Attributes {
    float r, g, b;
    bool operator<(const Attributes& o) const { return r < o.r || (r == o.r && (g < o.g || (g == o.g && b < o.b))); }
};
}
#include <map>
extern "C" void* __fastcall fn_004f0a20(void* self, int unusedEdx, void* out, Color3Args tint); // getSurfacesTexture
// (fn_00551730 declaration removed 2026-12-12: no call sites in this TU.)
extern "C" void __fastcall fn_00598fa0(void* ptr, int unusedEdx, void* p);                // setPointer

extern void* g_materialCache; // INFERRED: 0x972880 map object, mutex at +0x40

extern "C" void** __fastcall fn_004f1c60(void* self, int unusedEdx, void** out, float r, float g, float b)
{
    void* cache = g_materialCache;
    void* mutex = (char*)cache + 0x40;
    reinterpret_cast<RBX::GuidRegistryMutex*>(mutex)->lock(); // 00563090 GuidRegistryMutex::lock
    *out = 0;
    // INFERRED: find(key); on miss build a new material for the tint and cache it via map[key] = ptr.
    Color3Args tint = { r, g, b };
    void* mat = fn_004f0a20(self, 0, 0, tint);
    fn_00598fa0(out, 0, mat);
    reinterpret_cast<std::map<PlayerNativeMaterial::Attributes, G3D::WeakReferenceCountedPointer<PlayerNativeMaterial::MaterialBase>>*>(cache)->operator[](*reinterpret_cast<const PlayerNativeMaterial::Attributes*>(&tint)) =
        *reinterpret_cast<G3D::ReferenceCountedPointer<PlayerNativeMaterial::MaterialBase>*>(out); // 004f1710 map::operator[] + 004f0c40 weak = strong
    reinterpret_cast<RBX::GuidRegistryMutex*>(mutex)->unlock(); // 005630e0 GuidRegistryMutex::unlock
    return out;
}
