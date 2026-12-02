// =============================================================================
// V8kernelMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/V8kernelMisc.cpp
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

// INFERRED: no class headers were visible, so every type below is a file-local stand-in
// and every callee is declared with the fn_<addr> convention. The result is a best-effort
// reconstruction, not a verified byte match.

struct RcPtr { void* p; };                 // G3D::ReferenceCountedPointer<T> stand-in
struct Color3 { float r, g, b; };

struct MaterialKey {                       // PlayerNativeMaterial::Attributes (INFERRED layout)
    int   kind;
    float a;
    float b;
};

struct WeakRcPtr { void* p; };

struct MapNode {
    char      pad[0x18];
    MaterialKey key;                       // INFERRED
    WeakRcPtr   value;
};

struct RegistryMutex { int dummy; };

struct Registry {
    char pad0[0x20];
    char mapStorage[0x20];                 // std::map<Attributes, WeakRcPtr> lives at +0x20
    RegistryMutex mutex;                   // +0x40
};

struct MaterialObj {                       // INFERRED vtable usage
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(RcPtr tex, Color3 white, float g0, float g1, float x, float a);
};

extern Registry* g_registry;               // [0x972880]
extern long      g_onceFlag;               // [0x972884]
extern float     g_const0;                 // [0x941d5c]
extern float     g_const1;                 // [0x941d60]

extern "C" {
void  fn_00557330(void (*fn)(), long* flag);                      // boost::call_once
void  __fastcall fn_00563090(RegistryMutex* m, int);              // lock
void  __fastcall fn_005630e0(RegistryMutex* m, int);              // unlock
void  __fastcall fn_004f0d40(void* map, int, MapNode** itOut, MaterialKey* key);        // find
RcPtr* __fastcall fn_004e6c00(WeakRcPtr* w, int, RcPtr* out);                           // createStrongPtr
void  __fastcall fn_00598fa0(RcPtr* self, int, void* p);                                // setPointer
void* fn_00551730();                                                                    // new material
const Color3* fn_00514a60();                                                            // Color3::white
WeakRcPtr* __fastcall fn_004f1710(void* map, int, MaterialKey* key);                    // map::operator[]
void  __fastcall fn_004f0c40(WeakRcPtr* self, int, RcPtr* src);                         // weak = strong
void  fn_004f1a00();                                                                    // once init
}

struct GuidLock {
    RegistryMutex* m;
    explicit GuidLock(RegistryMutex* mm) : m(mm) { fn_00563090(m, 0); }
    ~GuidLock() { fn_005630e0(m, 0); }
};

extern "C" RcPtr* __fastcall fn_004f1a60(void* self, int unusedEdx, RcPtr* out, float arg2, float a, float b)
{
    fn_00557330(fn_004f1a00, &g_onceFlag);
    Registry* reg = g_registry;
    GuidLock lock(&reg->mutex);

    MaterialKey key;
    key.kind = 0xc2;
    key.a = a;
    key.b = b;

    out->p = 0;
    void* map = reg->mapStorage;

    MapNode* found = 0;
    fn_004f0d40(map, 0, &found, &key);
    MapNode* endNode = *(MapNode**)((char*)map + 0x18);

    if (found != endNode) {
        RcPtr tmp;
        RcPtr* strong = fn_004e6c00(&found->value, 0, &tmp);
        fn_00598fa0(out, 0, strong->p);
        // tmp released by its destructor (InterlockedDecrement / zeroWeakPointers / delete)
    }

    if (out->p == 0) {
        fn_00598fa0(out, 0, fn_00551730());
        MaterialObj* m = (MaterialObj*)out->p;
        if (a == 1.0f) {
            m->v1();
        } else {
            Color3 white = *fn_00514a60();
            RcPtr copy;
            copy.p = 0;
            fn_00598fa0(&copy, 0, out->p);
            m->v3(copy, white, g_const0, g_const1, arg2, a);
        }
        WeakRcPtr* slot = fn_004f1710(map, 0, &key);
        fn_004f0c40(slot, 0, out);
    }
    return out;
}

#pragma float_control(precise, off, push)
#include "v8kernel/Link.h"
#include "v8kernel/Body.h"

// DUPLICATE: G3D::Matrix3::_mul 005137f0 is the verbatim G3D 6.09 library body (native-classes/G3DMatrix3.cpp line
// 1641). It compiled byte-exact here too; kept out of the build so the library body is not defined twice.
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 005137f0
void G3D::Matrix3::_mul(const Matrix3& A, const Matrix3& B, Matrix3& out) {
    const float* ARowPtr = A.elt[0];
    float* outRowPtr     = out.elt[0];
        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];

    ARowPtr       = A.elt[1];
    outRowPtr     = out.elt[1];

        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];

    ARowPtr       = A.elt[2];
    outRowPtr     = out.elt[2];

        outRowPtr[0] =
            ARowPtr[0] * B.elt[0][0] +
            ARowPtr[1] * B.elt[1][0] +
            ARowPtr[2] * B.elt[2][0];
        outRowPtr[1] =
            ARowPtr[0] * B.elt[0][1] +
            ARowPtr[1] * B.elt[1][1] +
            ARowPtr[2] * B.elt[2][1];
        outRowPtr[2] =
            ARowPtr[0] * B.elt[0][2] +
            ARowPtr[1] * B.elt[1][2] +
            ARowPtr[2] * B.elt[2][2];
}
#endif

namespace RBX {
// 005989d0 (registry ?recoveredFrameMultiply@RBX@@YAXABVCoordinateFrame@G3D@@0AAV23@@Z, a synthetic descriptive name).
// GUARDED: the target calls the private static G3D::Matrix3::_mul 005137f0 directly (no alias check), so the real
// declaration was a Matrix3 friend/member; the installed G3D Matrix3.h (tools/rbxgs) grants no such access (C2248).
// Remaining blocker: the original declaration of 005989d0 (batch 32 park note). Enable once a header grants access.
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out);
#if defined(LINK_MATRIX3_GRANTS_MUL_ACCESS)
#pragma float_control(precise, off, push)
void recoveredFrameMultiply(const G3D::CoordinateFrame& A, const G3D::CoordinateFrame& B, G3D::CoordinateFrame& out) {
 G3D::Matrix3::_mul(A.rotation,B.rotation,out.rotation);
 out.translation = A.pointToWorldSpace(B.translation);
}
#pragma float_control(pop)
#endif
}
using namespace RBX;

// DUPLICATES kept out of the build: Link() 00613d20 and RevoluteLink::computeChildInParent 00613cc0 are byte-exact in
// native-classes/Leaves2008RevoluteLink.cpp (also exact here), Link::dirty 00613cb0 is exact in
// native-classes/Inferred_00613cb0.cpp (this donor-Body copy is not: RBXASSERT and the donor Body layout).
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613d20
Link::Link():body(NULL) {stateIndex = Body::getNextStateIndex();}
#endif

// 0047d410 (folded empty body)
Link::~Link()
{
}

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613cb0
void Link::dirty()
{
	if (body)
	{
		RBXASSERT(body->getLink() == this);
		body->getRoot()->advanceStateIndex();
	}
}
#endif

// 00613d60: DUPLICATE (batch 39). The 2008 body calls Body::updatePV 00599360 on the parent (+0x14) and then reads
// parent stateIndex +0x90 (native-headers/v8kernel/Body2008.h layout); it is now exact in
// native-classes/Leaves2008RevoluteLink.cpp against Body2008.h getStateIndex. This donor-Body copy had no candidate.
#if defined(LINK_DUPLICATE_BODIES_ENABLED)
const G3D::CoordinateFrame& Link::getChildInParent() const
{
	int bodyStateIndex = body->getParent()->getStateIndex();

	if (stateIndex != bodyStateIndex)
	{
		computeChildInParent(childInParent);
		stateIndex = bodyStateIndex;
	}
	return childInParent;
}
#endif

#if defined(LINK_DUPLICATE_BODIES_ENABLED)
// 00613cc0
void RevoluteLink::computeChildInParent(G3D::CoordinateFrame& answer) const
{
    G3D::CoordinateFrame rotatedParentCoord(
        Math::rotateAboutZ(parentCoord.rotation, jointAngle), 
        parentCoord.translation);

    recoveredFrameMultiply(rotatedParentCoord, childCoordInverse, answer);
}
#endif

#pragma float_control(pop)

// INFERRED: Cache member names; member types evidenced by the constructor 004f1990
// (two std::map<BrickColor::Number, Color4> at +0/+0x20, GuidRegistryMutex at +0x40) and operator new(0x4c).
// INFERRED: free function name initialize (registry identity-unlock); stores the Cache at 00972880.
#include <map>
#include "v8datamodel/BrickColor.h"
#include "G3D/Color4.h"
#include "util/GuidRegistry.h"

namespace PlayerNativeMaterial {
namespace {

struct Cache
{
	std::map<RBX::BrickColor::Number, G3D::Color4> colors;
	std::map<RBX::BrickColor::Number, G3D::Color4> specular;
	RBX::GuidRegistryMutex mutex;
	Cache();
};

// 004f1990: the two map ctors (_Tree ctor 004f0fc0, ICF-shared) at +0 / +0x20, then GuidRegistryMutex 00563070 at +0x40.
Cache::Cache()
{
}

Cache* cache;

}
}

void __cdecl initialize(void)
{
	PlayerNativeMaterial::cache = new PlayerNativeMaterial::Cache;
}
