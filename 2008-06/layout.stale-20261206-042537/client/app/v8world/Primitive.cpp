// 2008-06 native RBX::Primitive state setters of v8world/Primitive.cpp, application range 005e8000.. (inactive):
// getNextJoint 005e7ba0, getNextContact 005e7be0, setDragging 005e8050, setAnchor 005e80d0, setJointAnchored 005e8140, clipToSafeSize 005e83c0,
// setGridSize 005e8470, setPV 005e85b0, getAssembly 005e7570 and setCoordinateFrame 005e8200.
// Flags: the sibling rows of native-classes/AppUnit5E4Primitive.cpp (/fp:fast).
//
// RBX::EdgeList / RBX::Primitive are native-headers/v8world/Primitive2008.h and RBX::World is
// native-headers/v8world/World2008.h (they replaced the earlier unit-local redeclarations of this unit, batch 18).
// RBX::Edge (getIndex), RBX::Joint and RBX::Contact for getNextJoint 005e7ba0 / getNextContact 005e7be0 come from
// native-headers/AppUnit658/Edge.h, v8world/Joints2008.h and v8world/Contact2008.h (native 2008 Edge over
// IPipelined2008.h). getAssembly 005e7570 and setCoordinateFrame 005e8200 use the native 2008 RBX::Clump /
// RBX::Assembly of v8world/AssemblyLayout.h (NATIVE_CLUMP_DECL: Clump +0x24 assembly, the assembly's +0x24 -> +0x1c
// root primitive, Clump-unit notifyMoved 005e6170). The donor Clump.h puts assembly at +0x20; the native-world
// openrbx port Clump.h / Assembly.h carries the WEBSERVICE layout. Rejected first form: getAssembly as
// `clump ? reinterpret_cast<...>(clump)->assembly : NULL` -> 180 bytes, the `xor edi, edi` NULL arm was jump-threaded
// away; the nested inline Clump::getAssembly reproduces it. IMoving::notifyMoved 00614be0 is the donor
// v8world/IMoving.h declaration (its body is native-classes/IMovingManager.cpp). RBX::getJoint 0064ca60 belongs to the
// ClumpStage unit (next to 0064cc40 / 0064ccf0) and already has a body in native-world/App/v8world/ClumpStage.cpp: not
// duplicated. The Body is the native 2008 Body (native-headers/v8kernel/Body2008.h): setVelocity 00614040.
#include <math.h>
#include <G3D/Array.h>
#include <G3D/Vector3.h>
#include <G3D/CoordinateFrame.h>
#include "v8kernel/IPipelined2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Geometry2008.h"
#include "util/Guid.h"
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "util/SurfaceType.h"
#include "util/ComputeProp.h"
#include "util/NormalId.h"
#include "util/PV.h"
#include "AppUnit658/Edge.h"
#include "v8world/Joints2008.h"
#include "v8world/Contact2008.h"
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h
#include "v8world/AssemblyLayout.h"
#include "v8world/IMoving.h"
#include "v8world/World2008.h"
#include "v8world/Primitive2008.h"

namespace RBX
{
	// 005e7ba0: the index of prev in this primitive's list (+0x14 when this is prim0 +0xc, else +0x18) plus one, checked
	// against joints.edges.size() (+0x3c), returns joints.edges[i] (+0x38) or NULL. Caller: RBX::getJoint 0064ca60.
	// dup5: public: class RBX::Joint * __thiscall RBX::Primitive::getNextJoint(class RBX::Joint *)const  defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e7be0: as getNextJoint, on contacts (edges.size() +0x20, data +0x1c).
	// dup5: public: class RBX::Contact * __thiscall RBX::Primitive::getNextContact(class RBX::Contact *) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8050: the anchored state `dragging || anchored || jointAnchored` (+0xa8 / +0xa9 / +0xaa) before and after
	// the store; on a change the world (+0x58) is told 005e94a0 (now anchored) or 005e94e0 (no longer), as tail jumps.
	// dup5: public: void __thiscall RBX::Primitive::setDragging(bool) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e80d0: as setDragging, on anchored (+0xa9).
	// dup5: public: void __thiscall RBX::Primitive::setAnchor(bool) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8140: as setDragging, on jointAnchored (+0xaa); analog name.
	// dup5: public: void __thiscall RBX::Primitive::setJointAnchored(bool) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e83c0: each axis clipped to 512 ([00823c70], Vector3::min: z, y, x order of the G3D::min arguments), then a
	// volume above 1e6 ([00823e04]) shrinks y to floor(1e6 / (x * z)) (MSVCR90 floor).
	// dup5: private: class G3D::Vector3 __thiscall RBX::Primitive::clipToSafeSize(class G3D::Vector3 const &) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8000 (registry func_005e8000; only caller setGridSize 005e8470): Body::setMass 006140b0, geometry (+0x9c)
	// slot 6 getMoment(mass) into a Matrix3 temporary, Body::setMoment 00614110, JointK dirty (+0xf0) = true.
	// dup5: public: void __thiscall RBX::Primitive::setMassInertia(float) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8470: on a changed clipped size: fuzzyExtentsStateId (+0x98) = -2, geometry (+0x9c) slot 3 setGridSize,
	// setMassInertia 005e8000 of slot 7 getGridVolume, world 005e91c0, JointK dirty (+0xf0).
	// dup5: public: void __thiscall RBX::Primitive::setGridSize(class G3D::Vector3 const &) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e85b0: body (+0xa0) Body::setVelocity 00614040 of pv.velocity (+0x30), then setCoordinateFrame 005e8200 of
	// pv.position.
	// dup5: public: void __thiscall RBX::Primitive::setPV(class RBX::PV const &) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e7570: clump (+0x5c) ? clump->assembly (+0x24, the 2008 Clump of v8world/AssemblyLayout.h) : NULL (donor body).
	// dup5: public: class RBX::Assembly * __thiscall RBX::Primitive::getAssembly(void)const  defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e86f0: donor tools/rbxgs v8world/Primitive.cpp setPrimitiveType (asserts compiled out). On a changed type
	// (geometry +0x9c slot 2 getGeometryType): keep the grid size (+4 / +8 / +0xc), delete the geometry (slot 1 with
	// 1), newGeometry 005e7d80, World::onPrimitiveGeometryTypeChanged 005e9230 (call at 005e874b) when world (+0x58)
	// is set, setGridSize 005e8470 of the old size, JointK dirty (+0xf0).
	// dup5: public: void __thiscall RBX::Primitive::setPrimitiveType(enum RBX::Geometry::GeometryType) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8200: donor tools/rbxgs v8world/Primitive.cpp body. CoordinateFrame != 004765e0 against the body's frame (updatePV
	// 00599360, pv +0x94); no assembly: Body::setCoordinateFrame 00614400, myOwner (+0xa4) IMoving::notifyMoved 00614be0,
	// world (+0x58) 005e91c0; with one whose root clump's root primitive (+0x24 -> +0x1c) is this: setCoordinateFrame,
	// Assembly 005e6170, World 005e91d0, then World::ticklePrimitive 005e9410 (this, 0) unless dragging / anchored /
	// jointAnchored (+0xa8..+0xaa).
	// dup5: public: void __thiscall RBX::Primitive::setCoordinateFrame(class G3D::CoordinateFrame const &) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here
}

// Batch 42: further Primitive.cpp rows of the same unit (donor tools/rbxgs / openrbx v8world/Primitive.cpp bodies),
// declared by native-headers/v8world/Primitive2008.h since batch 46. Measured batch 42: insertEdge / removeEdge are
// byte-exact but each matches both 005e89f0 and 005e86a0 (placeholders; registry name proposal).
namespace RBX
{
	// 005e7c10 (registry func_005e7c10; donor Primitive::getFirstRigidAt): RigidJoint::isRigidJoint inline (slot 3
	// getEdgeType == JOINT, slot 5 getJointType WELD 6 / SNAP 7), then the inline getNextJoint 005e7ba0 index walk.
	// Parked (97 B target, 93 B build): the target keeps the NULL arm of the inline getNextJoint as `xor esi, esi`
	// followed by the loop test; this build jump-threads it to the exit. Rejected: this donor while loop (batch 42) and
	// a tail-recursive form (batch 46, the same 93 B). getNextRigid 005e7ca0 below is byte-identical but waits on this
	// body's identity.
	// dup5: public: class RBX::RigidJoint * __thiscall RBX::Primitive::getFirstRigidAt(class RBX::Edge *) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e7ca0 (registry func_005e7ca0; donor Primitive::getNextRigid; caller FlagStand::GetFlag): the inline
	// getNextJoint 005e7ba0 index walk, then a tail jump to getFirstRigidAt 005e7c10.
	// dup5: public: class RBX::RigidJoint * __thiscall RBX::Primitive::getNextRigid(class RBX::RigidJoint *) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e81b0 (registry func_005e81b0): getFaceInObject 005e76f0, Face::toWorldSpace 00649970 of the body's
	// pv.position (Body::getPV: updatePV 00599360, pv +0x94).
	// dup5: public: class RBX::Face __thiscall RBX::Primitive::getFaceInWorld(enum RBX::NormalId) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e82e0 (registry func_005e82e0): -(gridSize * 0.5f) ([00819bac]) to world space of pv.position, then the
	// CoordinateFrame(rotation, translation) ctor 00513220.
	// dup5: public: class G3D::CoordinateFrame __thiscall RBX::Primitive::getGridCorner(void)const  defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e8500 (registry func_005e8500; caller PartInstance 00599730): gridSize * 0.5 to world space of gridCorner,
	// CoordinateFrame ctor 00513220, setCoordinateFrame 005e8200.
	// dup5: public: void __thiscall RBX::Primitive::setGridCorner(class G3D::CoordinateFrame const &) defined in native-classes/PrimitiveState.cpp (obj PrimitiveState.obj); definition dropped here

	// 005e86a0 (registry func_005e86a0; callers TreeStage::onEdgeRemoving 00669c70): EdgeList::removeEdge 005e8610
	// on the joints list (+0x34) of both primitives (prim1 may be NULL) or on the contacts lists (+0x18).
	// dup5: public: static void __cdecl RBX::Primitive::removeEdge(class RBX::Edge *) defined in native-classes/Exact_PrimitiveEdgeMembership.cpp (obj Exact_PrimitiveEdgeMembership.obj); definition dropped here

	// 005e89f0 (registry func_005e89f0; TreeStage onEdgeAdded caller): as removeEdge with EdgeList::insertEdge 005e8990.
	// dup5: public: static void __cdecl RBX::Primitive::insertEdge(class RBX::Edge *) defined in native-classes/Exact_PrimitiveEdgeMembership.cpp (obj Exact_PrimitiveEdgeMembership.obj); definition dropped here
}

// Inactive native 2008-06 recovery: RBX::EdgeList::removeEdge 005e8610 (?removeEdge@EdgeList@RBX@@QAEXPAVEdge@2@@Z) and
// RBX::EdgeList::insertEdge 005e8990 (?insertEdge@EdgeList@RBX@@QAEXPAVEdge@2@@Z) of v8world/Primitive.cpp (the
// Primitive unit 005e7420..005e89ed). Flags: the sibling rows of native-classes/PrimitiveState.cpp (/fp:fast).
// Callees: G3D::Array<Edge*>::resize 005e6540 / append 005e6640 and G3D::Array<Primitive*>::resize 00599a70 /
// append 0059a190 (G3D 6.09 Array.h templates, instantiated here as COMDATs).
//
// EdgeList (owner +0x0, edges +0x4, otherPrimitives +0x10) is native-headers/v8world/Primitive2008.h.
// RBX::Edge is native-headers/AppUnit658/Edge.h, whose inline accessors (setIndex / getIndex / otherPrimitive) the
// binary inlines: both bodies pick +0x14 / +0x18 with `cmp owner, [e+0xc]` (prim0), and insertEdge picks the other
// primitive the same way.

namespace RBX
{
	// 005e8990
	// dup5: public: void __thiscall RBX::EdgeList::insertEdge(class RBX::Edge *) defined in native-classes/EdgeListInsert.cpp (obj EdgeListInsert.obj); definition dropped here

	// 005e8610. Byte-identical to the original with relocations masked (138 B), but not credited: the prover binds this
	// unit's G3D::Array<Primitive*>::resize to 005025c0 while the original calls 00599a70. Identity: 00599a70 (registry
	// ?resize@?$Array@PBX@G3D@@, a folded 4-byte-element resize: `add eax, eax; add eax, eax` scaling, minSize guard
	// 00976380, realloc 00502080) is the Array<Primitive*>::resize of this unit; it is also the resize that
	// Array<Primitive*>::append 0059a190 (insertEdge 005e8990's callee) calls. 005025c0 is Array<G3D::Vector3>::resize
	// (registry ?resize@?$Array@VVector3@G3D@@, 12-byte elements, zero-fills three floats, realloc 00501f10), so the
	// row "?resize@?$Array@PAVPrimitive@RBX@@@G3D@@QAEXH_N@Z -> 005025c0" of the shared evidence
	// work/native-client/reference-bindings-prove-OgreNativeFull-1794426114.json is a wrong binding (blocker, owner of
	// that evidence file).
	// Rejected first: resize(size() - 1, false) after edges[size() - 1] (150 B, `index` spilled) and after last()
	// (138 B, this in esi instead of ebx); popDiscard() reaches the array sizes through the array pointers as the original.
	// dup5: public: void __thiscall RBX::EdgeList::removeEdge(class RBX::Edge *) defined in native-classes/EdgeListInsert.cpp (obj EdgeListInsert.obj); definition dropped here
}

// 2008-06 native RBX::Contact unit rows (inactive): Contact::step 00606c50, computeIsAdjacent 00606ca0 and the
// hit-ratio statics contactPairHitRatio 00606bc0 / contactFeatureHitRatio 00606bf0 (DataModel::evaluate 005760a1 /
// 005760d5 names them). Their declarations are now in native-headers/v8world/Contact2008.h (batch 15; formerly the
// NATIVE_BODYPRIM_PENDING proposal of tests/record_native_contact_unit2008.py).
// Contact2008.h builds on the native 2008 Edge (AppUnit658/Edge.h -> IPipelined2008.h), shared with Primitive2008.h.
// The 2008 Body / GeoPair path of Connector2008.h (ContactConnector::setBody) for createConnector 00606e00, with the
// 2008 Kernel2008.h (insertConnector 005fb160); Primitive2008.h / Contact2008.h already build on IPipelined2008.h.
#define NATIVE_PRIMITIVE_NATIVE_BODY
#include "v8kernel/Connector2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/Constants.h"
#include <G3D/Vector3int16.h>
#include <algorithm>

namespace RBX
{
	// 00607bd0 (slot 7): clip and projectionInBlock zeroed by their default constructors; onBorder is an uninitialized
	// int (the compiler reuses the dead overlapIgnored argument slot for it, which the donor decompile shows as
	// `*(int*)&overlapIgnored`), passed to computeIsColliding(int&, ...) 00607020.
	// dup5: private: virtual bool __thiscall RBX::BallBlockContact::computeIsColliding(float) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// 00607ad0 (declared in Contact2008.h): friction +0xb0, elasticity +0xb4 and the JointK ComputeProp +0xec of both
	// primitives (Primitive2008.h); Constants::getElasticMultiplier 00649320.
	// dup5: public: void __thiscall RBX::Contact::onPrimitiveContactParametersChanged(void) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// Constants::getElasticMultiplier 00649320 is not defined in this unit: a trial body here was byte-exact at
	// 00649320 but /Ob2 inlined it into onPrimitiveContactParametersChanged 00607ad0, which the original calls out
	// of line, so it lost its exact match. Its home is the Constants unit (ConstantsJoint.cpp, beside
	// getJointKMultiplier 00649390); the proven body is filed there as a proposal.

	// dup5: public: static int RBX::Contact::contactPairMatches defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here           // 0097b880 (++ by BlockBlockContact 00607d3b)
	// dup5: public: static int RBX::Contact::contactPairMisses defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here            // 0097b884 (++ by 00607d07)
	// dup5: public: static int RBX::Contact::contactFeatureMatches defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here        // 0097b888 (++ by 00607588)
	// dup5: public: static int RBX::Contact::contactFeatureMisses defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here         // 0097b88c (++ by 00607548)

	// 00606bc0
	// dup5: public: static float __cdecl RBX::Contact::contactPairHitRatio(void) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// 00606bf0
	// dup5: public: static float __cdecl RBX::Contact::contactFeatureHitRatio(void) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// 00606e00 (placeholder func_00606e00, `ret 8`; declared in Contact2008.h): operator new 0x50, the out of line
	// ContactConnector(jointK +0x28, elasticJointK +0x2c, kFriction +0x30) 00606d40 inside the EH frame, the two Body
	// arguments stored at connector +0x14 / +0x18 (no null test of the new pointer), then IPipelined::getKernel
	// 00645850 -> Kernel::insertConnector 005fb160. Donor Contact::createConnector() without the bodies.
	// dup5: protected: class RBX::ContactConnector * __thiscall RBX::Contact::createConnector(class RBX::Body *, defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// 00606c50
	// dup5: public: bool __thiscall RBX::Contact::step(int) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here

	// 00606ca0
	// dup5: public: bool __thiscall RBX::Contact::computeIsAdjacent(float) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here
}

// Methods recovered from exact mined packets: field offsets mapped to this header by compiler layout.
// dup5: public: void __thiscall RBX::Primitive::setCanSleep(bool) defined in native-classes/ContactUnit2008Contact.cpp (obj ContactUnit2008Contact.obj); definition dropped here
// dup5: public: void __thiscall RBX::Primitive::setSurfaceType(enum RBX::NormalId,enum RBX::SurfaceType) defined in native-classes/AppUnit5E4Primitive.cpp (obj AppUnit5E4Primitive.obj); definition dropped here

// 2008-06 native Primitive row called by SleepStage (inactive): kept in its own unit, like the original Primitive.cpp
// unit, so SleepStage2008.cpp sees only the declaration and keeps the two calls whose results are unused.
#define NATIVE_CLUMP_DECL

namespace RBX
{
	// 005e7560 (placeholder func_005e7560; INFERRED name): clump->assembly without the NULL check of getAssembly 005e7570
	// dup5: public: class RBX::Assembly * __thiscall RBX::Primitive::getAssemblyNoCheck(void)const  defined in native-classes/L2_Tiny_Forwarders.cpp (obj L2_Tiny_Forwarders.obj); definition dropped here
}

// 2008-06 native RBX::Primitive::getNextEdge 005e7b20 (inactive), a row of the original Primitive unit next to
// getFirstEdge 005e7b00 (native-classes/PrimitiveLifetime.cpp), getFirstJoint 005e7b90 and getNextJoint 005e7ba0
// (native-classes/PrimitiveState.cpp). Those units belong to other contributors, so this row has its own unit with
// the includes and flags of native-classes/PrimitiveState.cpp.
// Identity: declared INFERRED at 005e7b20 in native-headers/v8world/Primitive2008.h; the body walks prev's slot
// (Edge::getIndex: +0x14 when this is prim0 +0xc, else +0x18) like getNextJoint 005e7ba0, switching on the virtual
// Edge::getEdgeType (slot 3, +0xc): joints (+0x38 data / +0x3c size) then the first contact (+0x1c / +0x20). Donor
// tools/rbxgs v8world/Primitive.cpp getNextEdge (`next ? next : Joint::isJoint(e) ? contacts.first : NULL`).
#define NATIVE_CLUMP_DECL // the native 2008 RBX::Clump / RBX::Assembly of v8world/AssemblyLayout.h

namespace RBX
{
	// 005e7b20
	Edge* Primitive::getNextEdge(Edge* prev) const
	{
		if (prev->getEdgeType() == Edge::JOINT)
		{
			int i = prev->getIndex(this) + 1;
			Edge* next = i < joints.edges.size() ? joints.edges[i] : NULL;
			if (next)
				return next;
			return contacts.edges.size() > 0 ? contacts.edges[0] : NULL;
		}
		else
		{
			int i = prev->getIndex(this) + 1;
			return i < contacts.edges.size() ? contacts.edges[i] : NULL;
		}
	}
}

// Ownerless investigation ownerless:005e86a0. Real declarations: RBX::Primitive and RBX::EdgeList in
// native-headers/v8world/Primitive2008.h; RBX::Edge in native-headers/AppUnit658/Edge.h.
// 005e86a0 / 005e89f0 carry the Primitive::removeEdge / insertEdge decorated symbols. Their bodies are the
// donor Primitive.cpp statement order with the binary-proved 2008 EdgeList member interface: p0/p1 are read
// before the virtual getEdgeType call; joints use +0x34 with the p1 null check, contacts use +0x18 without it.

namespace RBX
{

}
