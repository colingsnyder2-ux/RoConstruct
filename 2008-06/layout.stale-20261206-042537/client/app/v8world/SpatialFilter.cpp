#undef _RELEASEASSERT
// 2008-06 native RBX::TreeStage (inactive), second batch: tree-walk helpers and the assembly-set rows.
#include <algorithm>
#include "AppUnit668/TreeStage.h"
#include "AppUnit66C/AssemblyStage.h"
#include "v8kernel/Body2008.h"
#include "v8world/Joints2008.h"
#include "v8world/Primitive2008.h"
#define NATIVE_CLUMP_DECL
#include "v8world/AssemblyLayout.h"

namespace RBX
{
	// 00668cd0 (registry func_00668cd0; TreeStage::createAssembly, declared INFERRED in AppUnit668/TreeStage.h; only
	// caller processEdge 00669560): `push 0x78; call new`, Clump(Primitive*) 005e6cf0 under the new-expression EH state.
	// The donor openrbx ClumpStage2.cpp spells this `new Clump(child)` into an Assembly*; in the native layout
	// Assembly is the never-constructed Clump view (AssemblyLayout.h), hence the static_cast (no code).
	// dup5: public: class RBX::Assembly * __thiscall RBX::TreeStage::createAssembly(class RBX::Primitive *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669090
	// dup5: public: void __thiscall RBX::TreeStage::reconcile(class RBX::Primitive *,class RBX::Primitive *,int, defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 006691e0
	// dup5: public: void __thiscall RBX::TreeStage::dirtyAssemblyAndRemove(class RBX::Assembly *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669290
	// dup5: public: void __thiscall RBX::TreeStage::eraseDirtyAssembly(class RBX::Assembly *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 006692e0
	// dup5: public: void __thiscall RBX::TreeStage::eraseDirtyAssemblyAndDelete(class RBX::Assembly *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00668f20
	// dup5: private: void __thiscall RBX::TreeStage::cleanAssembly(class RBX::Assembly *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00668fa0
	// dup5: private: void __thiscall RBX::TreeStage::cleanEdge(class RBX::Edge *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669150
	// dup5: public: void __thiscall RBX::TreeStage::collectTopJoints(class RBX::Primitive *,class std::set<class defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// INFERRED: 005e89f0 (Edge* cdecl): inserts the edge into its primitives' edge lists
	void insertEdgeIntoPrimitives(Edge* e);
	// INFERRED: 005e86a0 (Edge* cdecl): the removal counterpart, called last by onEdgeRemoving 00669c70
	void removeEdgeFromPrimitives(Edge* e);

	class JointSort
	{
	public:
		static bool lighterJoint(const Joint* a, const Joint* b);   // 00668e20
	};

	static Joint::JointType jointTypeOf(Edge* e)
	{
		if (e->getEdgeType() == Edge::JOINT)
			return static_cast<Joint*>(e)->getJointType();
		return Joint::NO_JOINT;
	}

	// 00669b60
	// dup5: public: void __thiscall RBX::TreeStage::addJointEdge(class RBX::Joint *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669c00
	// dup5: public: virtual void __thiscall RBX::TreeStage::onEdgeAdded(class RBX::Edge *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669870
	// dup5: public: __thiscall RBX::TreeStage::TreeStage(class RBX::IStage *,class RBX::World *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669340
	// dup5: public: void __thiscall RBX::TreeStage::addPendingEdge(class RBX::Edge *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669560
	// dup5: public: void __thiscall RBX::TreeStage::processEdge(class RBX::Edge *,class RBX::Primitive *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 006697a0
	// dup5: public: void __thiscall RBX::TreeStage::walkEdges(class RBX::Edge *,class RBX::Primitive *,int) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669940 (registry func_00669940; declared INFERRED in AppUnit668/TreeStage.h; callers onEdgeAdded path 00669b60 and
	// onEdgeRemoving 00669c70): the old lightest joint is dirtied (dirtyAssemblies 00669240) and deactivated (+0x24 = 0);
	// with no replacement the old joint's prim0 clump (+0xc -> +0x5c) is erased and deleted (006692e0, tail path);
	// otherwise the new joint is dirtied, activated (+0x24 = 1) and walked from p at depth 0 (walkEdges 006697a0).
	// dup5: public: void __thiscall RBX::TreeStage::replaceLightest(class RBX::Joint *,class RBX::Joint *,class  defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 006699a0
	// The iterator is declared before the loop and assigned: 00669a02..00669a12 load begin() (`mov eax, [eax]`) and copy
	// it into the loop register (`mov ebx, eax`); the for-init declaration form fuses the two (`mov ebx, [eax]`).
	// dup5: private: class RBX::Joint * __thiscall RBX::TreeStage::findLightestDownstream(class RBX::Primitive * defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669410: cleanAssembly 00668f20 over assemblies +0x38 (the iterator declared before the loop, as in
	// findLightestDownstream), the inline clear (_Erase 00669050), then cleanEdge 00668fa0 / inEdgeList +0x1c = false /
	// erase 0064aa20 of edges.begin() while edges +0x58 is non-empty (size +0x74), and dirty +0x14 = false.
	// dup5: public: void __thiscall RBX::TreeStage::process(void) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669c70: getTopPrimitive 005e7490 is called before lightestOther is zeroed (00669c9a..00669caa), so the top
	// primitive is a named local ahead of it; findLightestDownstream 006699a0, replaceLightest 00669940, dirty +0x14;
	// other edges go to 00669710; then IPipelined::removeFromStage 00645840 and 005e86a0.
	// dup5: public: virtual void __thiscall RBX::TreeStage::onEdgeRemoving(class RBX::Edge *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669710: edges that are not anchoring joints (onEdgeRemoving 00669c70): the downstream onEdgeRemoving (slot 5)
	// when the edge is downstream of this stage, then edges +0x58 erase-by-key 005e9f60 and inEdgeList +0x1c = false.
	// The key copy is stored before the inEdgeList test (00669741), as in walkEdges.
	// dup5: private: void __thiscall RBX::TreeStage::onEdgeRemovingNonJoint(class RBX::Edge *) defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669d30 ?canBuildJoint@SnapJoint@RBX@@SAPAV12@PAVPrimitive@2@0W4NormalId@2@1@Z (Joints2008.h; registry
	// func_00669d30; caller JointBuilder::canJoin 0064d410). Donor tools/rbxgs v8world/SnapJoint.cpp: surfaceType
	// +0xb8 + 4 * face read inline, STUDS 3 against INLET 4 either way round, Joint::canBuildJointTight 00645560,
	// RigidJoint::faceIdToCoords 00645980 into two CoordinateFrames (004782d0), new(0x88), Joint(p0, p1, c0, c1)
	// 006455c0 and the SnapJoint vtable 0083e0fc. It lies past the TreeStage rows (00669cf0..) in its own original
	// object; placed here because this unit already reaches both Joints2008.h and the native Primitive2008.h.
	// dup5: public: static class RBX::SnapJoint * __cdecl RBX::SnapJoint::canBuildJoint(class RBX::Primitive *,c defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here

	// 00669e20 ?canBuildJoint@WeldJoint@RBX@@SAPAV12@PAVPrimitive@2@0W4NormalId@2@1@Z (Joints2008.h; registry
	// func_00669e20; caller JointBuilder::canJoin 0064d410). Donor tools/rbxgs v8world/WeldJoint.cpp: either face WELD
	// (2), canBuildJointTight 00645560, faceIdToCoords 00645980, new(0x88) WeldJoint (vtable 0083e0bc).
	// dup5: public: static class RBX::WeldJoint * __cdecl RBX::WeldJoint::canBuildJoint(class RBX::Primitive *,c defined in native-classes/AppUnit668TreeStage2.cpp (obj AppUnit668TreeStage2.obj); definition dropped here
}

// 005e6040: real name from the identity registry; body byte-proved against the native headers (named lane)

void __cdecl update(struct Body* a, struct Joint* j, struct Body* c)
{
	RBX::Primitive* parentPrim = reinterpret_cast<RBX::Primitive*>(a);
	RBX::Primitive* childPrim = reinterpret_cast<RBX::Primitive*>(c);
	RBX::RigidJoint* joint = reinterpret_cast<RBX::RigidJoint*>(j);
	childPrim->getBody()->setMeInParent(joint->getChildInParent(parentPrim, childPrim));
}

// INFERRED: sub_005e7490 (placeholder name for 005e7490 from the identity tier; body byte-proved by the placeholder lane, includes as the lane resolved them)
#include "util/Name.h"
#include "v8world/Contact2008.h"

#define NATIVE_PRIMITIVE_NATIVE_BODY




namespace RBX
{
	Primitive* sub_005e7490(Edge* edge)
	{
		Primitive* result = edge->getPrimitive(0);
		Primitive* other = edge->getPrimitive(1);
		if (other && result->getBody()->getParent() != other->getBody())
			result = other;
		return result;
	}
}
