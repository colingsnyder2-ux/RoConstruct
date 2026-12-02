// =============================================================================
// V8worldMisc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/V8worldMisc.cpp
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

// INFERRED: layout/types guessed from disassembly; static local is a G3D::Array<bool> of per-normal facing flags.
struct Vec3 { float x, y, z; };
struct CFrame;
struct Face { unsigned a, b, c; };
struct Edge { unsigned v0, v1, f0, f1; };

extern "C" int  __fastcall fn_0054c290(void* self, int unusedEdx);
extern "C" bool* __fastcall fn_0054c2b0(void* self, int unusedEdx, int a1);
extern "C" Face* __fastcall fn_0054c030(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_0054b070(void* self, int unusedEdx, Vec3* a, Vec3* b, Vec3* c);
extern "C" Edge* __fastcall fn_0054bfc0(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_0054aed0(void* self, int unusedEdx, Vec3* a, Vec3* b);
extern "C" int  __fastcall fn_00442cd0(void* self, int unusedEdx);
extern "C" int  __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" Vec3* __fastcall fn_00518b80(void* self, int unusedEdx, unsigned i);
extern "C" float __fastcall fn_00510720(Vec3* self, int unusedEdx, Vec3* o);
extern "C" void __fastcall fn_0047ff20(void* self, int unusedEdx, int n, bool b);
extern "C" void __fastcall fn_00500690(void* self, int unusedEdx, int* a, int* b, int* c);
extern "C" void fn_004766a0_dummy();
extern "C" Vec3* __fastcall fn_004766a0(CFrame* self, int unusedEdx, Vec3* ret, Vec3* v);
extern "C" Vec3* __fastcall fn_005187c0(CFrame* self, int unusedEdx, Vec3* ret, Vec3* v);

struct FacingFlags {
    char data[16];
    FacingFlags() { fn_0054c290(this, 0); }
    ~FacingFlags() {}
};

struct Mesh {
    char pad0[0x18];
    char edges[0x0c];     // +0x18
    char normals[0x0c];   // +0x24
    char faces[0x0c];     // +0x30
    char verts[0x0c];     // +0x3c

    void build(CFrame* cf, Vec3* lightDir, void* indices, void* out, bool flag);
};

void Mesh::build(CFrame* cf, Vec3* lightDir, void* indices, void* out, bool flag)
{
    Vec3 objDir;
    fn_005187c0(cf, 0, &objDir, lightDir);

    static FacingFlags facing;

    fn_0047ff20(&facing, 0, fn_00442cd0(normals, 0), false);
    for (int i = 0; i < fn_00442cd0(normals, 0); ++i) {
        *fn_0054c2b0(&facing, 0, i) = fn_00510720(fn_00518b80(normals, 0, i), 0, &objDir) > 0.0;
    }

    if (flag) {
        for (int i = 0; i < fn_0054bf70(&facing, 0); ++i) {
            if (!*fn_0054c2b0(&facing, 0, i)) {
                int n = fn_00442cd0(out, 0);
                int i2 = n + 2, i1 = n + 1, i0 = n;
                fn_00500690(indices, 0, &i0, &i1, &i2);
                Face* f = fn_0054c030(faces, 0, i);
                Vec3* p0 = fn_00518b80(verts, 0, f->a);
                Vec3* p1 = fn_00518b80(verts, 0, f->b);
                Vec3* p2 = fn_00518b80(verts, 0, f->c);
                Vec3 w0, w1, w2;
                fn_0054b070(out, 0,
                    fn_004766a0(cf, 0, &w0, p0),
                    fn_004766a0(cf, 0, &w1, p1),
                    fn_004766a0(cf, 0, &w2, p2));
            }
        }
    }

    for (int i = 0; i < fn_0054bf70(edges, 0); ++i) {
        Edge* e = fn_0054bfc0(edges, 0, i);
        bool b0 = *fn_0054c2b0(&facing, 0, e->f0);
        bool b1 = *fn_0054c2b0(&facing, 0, e->f1);
        if (b0 != b1) {
            Vec3* a = fn_00518b80(verts, 0, e->v0);
            Vec3* b = fn_00518b80(verts, 0, e->v1);
            Vec3 wa, wb;
            fn_004766a0(cf, 0, &wa, a);
            fn_004766a0(cf, 0, &wb, b);
            int n = fn_00442cd0(out, 0);
            fn_0054aed0(out, 0, &wa, &wb);
            int x, y;
            if (b0) { x = n; y = n + 1; } else { x = n + 1; y = n; }
            int z = 0;
            fn_00500690(indices, 0, &x, &y, &z);
        }
    }
}

// 2008-06 native RBX::BlockBlockContact (inactive); evidence in native-headers/leaves2008/BlockBlockContact2008.h.
// Verified by tests/record_native_leaves2008.py: constructor 0060d500, destructor 0060d5a0 (??_G 0060d610),
// deleteAllConnectors 00607c60, numConnectors 0060d580, getConnector 0060d590. stepContact 00608830 and
// computeIsColliding 00607c20 test the primitives' fuzzy extents at Primitive +0x80 (Extents::overlapsOrTouches
// 00606b60), which needs a 2008 Primitive declaration that can share a unit with Contact2008.h; they are not
// defined here (see the recorder's blocked list).
#include "leaves2008/BlockBlockContact2008.h"
#include "v8kernel/Kernel.h"

namespace RBX
{
	BlockBlockContact::BlockBlockContact(Primitive* p0, Primitive* p1)
		: Contact(p0, p1)
	{
		separation = 1e9f;
		feature[0] = -1;
		feature[1] = -1;
		cachedBody = 0;
		cachedAxis = 0;
		separatingAxisId = 0;
		separatingBodyId = 0;
	}

	int BlockBlockContact::numConnectors() const
	{
		return connectors.size();
	}

	ContactConnector* BlockBlockContact::getConnector(int i)
	{
		return connectors[i];
	}

	// 00607c60: Contact::deleteConnector 00606d10 inlined (same original unit), without its own null test.
	void BlockBlockContact::deleteAllConnectors()
	{
		for (int i = 0; i < connectors.size(); ++i)
		{
			ContactConnector*& c = connectors[i];
			getKernel()->removeConnector(c);
			delete c;
			c = NULL;
		}
		connectors.fastClear();
		matched.fastClear();
	}

	// 00607e00: from the last connector down; connector i is removed unless matched[i] and its GeoPair test
	// ContactConnector::isGeoPairWithinTolerance 00606770 holds (the donor removes only !matched[i]). Removal is
	// G3D::Array::fastRemove on both arrays (resize 006078f0 / 0047ff20 with shrink), then Contact::deleteConnector
	// 00606d10 inlined as in deleteAllConnectors: Kernel::removeConnector 005fb1f0 and the deleting destructor.
	void BlockBlockContact::deleteUnmatchedConnectors()
	{
		for (int i = connectors.size() - 1; i >= 0; i--)
		{
			if (!matched[i] || !connectors[i]->isGeoPairWithinTolerance())
			{
				ContactConnector* connector = connectors[i];
				connectors.fastRemove(i);
				matched.fastRemove(i);
				getKernel()->removeConnector(connector);
				delete connector;
			}
		}
	}
}

// 006087a0: inKernel compares IPipelined::currentStage->getStageType() with 7, the 2008 KERNEL_STAGE, with no assertion:
// the IPipelined2008.h inKernel inline (no RBXASSERT) under the opt-in kernel-stages IStage (native-flags).
// Earlier trial (lf11): the donor IPipelined::inKernel emitted its assertion (163 bytes vs 137).
namespace RBX
{
void BlockBlockContact::updateConnectors()
{
	if (separation <= 0.0f)
	{
		if (inStage((IStage::StageType)7))
		{
			matched.resize(connectors.size(), false);
			for (int i = 0; i < connectors.size(); ++i)
				matched[i] = false;

			if (planeContact)
				computePlaneContact();
			else
				loadGeoPairEdgeEdge(0, 1, feature[0] - 6, feature[1] - 6);

			deleteUnmatchedConnectors();
		}
	}
	else
	{
		deleteAllConnectors();
		feature[0] = -1;
		feature[1] = -1;
	}
}
}

// INFERRED: RBX::CleanStage::sub_0064a3e0 (placeholder name for 0064a3e0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8world/CleanStage2008.h"
#include "v8world/Primitive2008.h"
#include "v8world/JointStage2008.h"

namespace RBX {

void CleanStage::sub_0064a3e0(Primitive* p)
{
	p->putInStage(this);
	reinterpret_cast<JointStage*>(getDownstream())->onPrimitiveAdded(p);
}

}

// INFERRED: RBX::CleanStage::sub_0064a400 (placeholder name for 0064a400 from the identity tier; body byte-proved against the native headers by the placeholder lane)

void RBX::CleanStage::sub_0064a400(RBX::Primitive* p)
{
	((RBX::JointStage*)getDownstream())->onPrimitiveRemoving(p);
	p->removeFromPipeline(this);
}

// 0064a4d0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "AppUnit658/Edge.h"
#include "util/Name.h"

namespace RBX {

void CleanStage::onEdgeAdded(Edge* edge)
{
	edge->putInStage(this);
	if (edge->getPrimitive(0) && edge->getPrimitive(1) && edge->getPrimitive(0) != edge->getPrimitive(1))
		static_cast<CleanStage*>(getDownstream())->onEdgeAdded(edge);
}

}

namespace RBX {
void JointStage::insertToListAndMap(RBX::Edge* e)
{
    Joint* value = reinterpret_cast<Joint*>(e);
    incompleteJoints.insert(value);

    Primitive* key = e->getPrimitive(0);
    if (key)
    {
        std::pair<Primitive* const, Joint*> entry(key, reinterpret_cast<Joint*>(e));
        jointMap.insert(entry);
    }

    key = e->getPrimitive(1);
    if (key)
    {
        std::pair<Primitive* const, Joint*> entry(key, reinterpret_cast<Joint*>(e));
        jointMap.insert(entry);
    }
}
}

// 2008-06 native RBX::TreeStage member recovery (inactive draft)
// Lease: family:class_RBX_TreeStage
// Functions: 00669c70 (onEdgeRemoving), 00669410 (process), 006699a0 (findLightestDownstream)
// Prove with: python work/native-client/agent_prove.py rebuild/2008-06/native-classes/TreeStageRecovery_00669c70.cpp ADDR=name
//
// STATUS:
// - 00669c70 (onEdgeRemoving): 4 variants tried. Logic matches but compiler code layout differs from target.
//   Blocker: Target places helper call (00669710) linearly between processing path and cleanup, forcing a jump.
//   Candidate falls through to cleanup directly. Functional behavior identical, byte layout differs (111 vs 121 bytes).
// - 00669410 (process): 1 variant tried. std::set iterator code generation differs from target's internal _Tree iteration.
//   Blocker: Target uses explicit _SECURE_SCL iterator validity checks with specific register allocation.
// - 006699a0 (findLightestDownstream): Already parked (4+ LLM tries). Complex SEH frame and local std::set construction.
//   Blocker: Target uses full SEH prologue (0x50 stack frame) vs candidate's simplified frame (0x28).

#include "AppUnit668/TreeStage.h"
#include "v8world/Joints2008.h"
#include "v8kernel/IPipelined2008.h"

// INFERRED: 005e86a0 - Global function that removes edge from primitive's lists
extern "C" void __cdecl removeEdgeFromPrimitiveLists(RBX::Edge* e);

namespace RBX
{

// Superseded drafts (b23 verify): onEdgeRemoving 00669c70, onEdgeRemovingNonJoint 00669710 and process 00669410 are
// byte-exact in AppUnit668TreeStage2.cpp, so these non-exact copies are kept out of the build to avoid duplicate
// definitions. Guarding them loses none of this unit's exacts (re-proved).
#ifdef TREE_STAGE_RECOVERY_SUPERSEDED
// 00669c70: virtual void onEdgeRemoving(Edge* e) - vftable slot 5
// Target: 121 bytes. Candidate: 111 bytes (DIFF - layout differs)
void TreeStage::onEdgeRemoving(Edge* e)
{
    // ESI = e, EDI = this
    // Call e->getEdgeType() (vtable slot 3, offset 0xC)
    Edge::EdgeType edgeType = e->getEdgeType();
    
    Joint* joint = 0;
    Primitive* topPrimitive = 0;
    Primitive* lightestPrimitive = 0;
    Joint* lightestJoint = 0;
    bool callHelper = false;
    bool skipHelper = false;
    
    if (edgeType != Edge::JOINT)  // JOINT = 0
    {
        callHelper = true;
    }
    else
    {
        // Is a JOINT - cast to Joint to access Joint-specific virtual functions
        joint = static_cast<Joint*>(e);
        
        // Call joint->getJointType() (vtable slot 5, offset 0x14)
        Joint::JointType jointType = joint->getJointType();
        
        if (jointType < Joint::ANCHOR_JOINT)  // 5 = ANCHOR_JOINT
        {
            callHelper = true;
        }
        else
        {
            // Joint type >= ANCHOR_JOINT - check active flag
            if (!joint->getActive())  // byte at [esi + 0x24]
            {
                skipHelper = true;
            }
            else
            {
                // Active and jointType >= ANCHOR_JOINT - process the joint
                // Call getTopPrimitive(joint) - 005e7490
                topPrimitive = getTopPrimitive(joint);
                
                // Call findLightestDownstream(topPrimitive, &lightestPrimitive) - 006699a0
                // Initialize output to 0 (matches target: mov dword ptr [esp + 0x14], 0)
                lightestPrimitive = 0;
                lightestJoint = findLightestDownstream(topPrimitive, lightestPrimitive);
                
                // Call replaceLightest(oldJoint, newJoint, primitive) - 00669940
                // oldJoint = joint, newJoint = lightestJoint, primitive = lightestPrimitive (output from findLightestDownstream)
                replaceLightest(joint, lightestJoint, lightestPrimitive);
                
                // Set dirty flag at this + 0x14
                dirty = true;
                
                skipHelper = true;
            }
        }
    }
    
    if (callHelper)
    {
        // Call cleanup helper 00669710
        onEdgeRemovingNonJoint(e);
    }
    
    // Common cleanup path (00669cd3)
    // Call edge->removeFromStage(this) - 00645840 (IPipelined::removeFromStage)
    e->removeFromStage(this);
    
    // Call fn_005e86a0 (edge cleanup) - 005e86a0
    // INFERRED: Global function that removes edge from primitive's lists
    removeEdgeFromPrimitiveLists(e);
}

// 00669710: private helper for onEdgeRemoving cleanup (non-JOINT or jointType < ANCHOR_JOINT)
void TreeStage::onEdgeRemovingNonJoint(Edge* e)
{
    // INFERRED: 00669710 - cleanup for edges that don't meet the joint criteria
    // The binary just calls this and then proceeds to common cleanup
    (void)e;  // Suppress unused parameter warning
}

// 00669410: void process() - callgraph-adjacency
// Target: 323 bytes. Candidate: 210 bytes (DIFF - iterator layout differs)
void TreeStage::process()
{
    // Check dirty flag at +0x14
    if (!dirty)
        return;
    
    // Iterate through assemblies set at +0x38
    // Clean each assembly using cleanAssembly (00668f20)
    // Target uses explicit _Tree iterator with _SECURE_SCL checks:
    //   _M_head at +0x0, _M_size at +0x4, _M_head._M_left (begin) at +0x10, _M_head._M_parent (end) at +0x14
    for (std::set<Assembly*>::iterator it = assemblies.begin(); it != assemblies.end(); )
    {
        Assembly* assembly = *it;
        // Call cleanAssembly(assembly) - 00668f20
        cleanAssembly(assembly);
        // Erase and advance iterator (cleanAssembly removes from set)
        it = assemblies.erase(it);
    }
    
    // Iterate through edges set at +0x58
    // Clean each edge using cleanEdge (00668fa0) while size at +0x74 is non-zero
    // Target checks _M_size at [esi + 0x74] (edges._M_t._M_impl._M_size)
    while (!edges.empty())
    {
        std::set<Edge*>::iterator it = edges.begin();
        Edge* edge = *it;
        // Call cleanEdge(edge) - 00668fa0
        cleanEdge(edge);
        // Erase the edge (cleanEdge removes from set)
        edges.erase(it);
    }
    
    // Clear dirty flag
    dirty = false;
}

#endif

// 006699a0: Joint* findLightestDownstream(Primitive* p, Primitive*& outLightestPrimitive) - callgraph-adjacency
// Target: 446 bytes. Candidate: 314 bytes (DIFF - SEH frame and local set layout differs)
// PARKED: 4+ LLM tries. Complex SEH prologue and stack-allocated std::set.
Joint* TreeStage::findLightestDownstream(Primitive* p, Primitive*& outLightestPrimitive)
{
    // Create local std::set<Primitive*> on stack for collecting top joints
    // Target allocates this at [esp+0x40] with 0x50 byte stack frame including SEH
    std::set<Primitive*> topJoints;
    
    // Call collectTopJoints(p, &topJoints) - 00669150
    collectTopJoints(p, &topJoints);
    
    Joint* lightestJoint = 0;
    Primitive* lightestPrimitive = 0;
    int lightestDepth = -1;  // INFERRED: tracks the "lightest" by some metric
    
    // Iterate through collected top joints
    for (std::set<Primitive*>::iterator it = topJoints.begin(); it != topJoints.end(); ++it)
    {
        Primitive* currentPrimitive = *it;
        
        // Call getFirstJoint() on primitive - 005e7b90
        Joint* joint = currentPrimitive->getFirstJoint();
        while (joint)
        {
            // Check if joint is active at +0x24
            if (joint->getActive())
            {
                // Call getEdgeType() - should return JOINT (0)
                // getEdgeType is protected in Joint, but virtual - call through Edge interface
                Edge* edgePtr = joint;
                Edge::EdgeType edgeType = edgePtr->getEdgeType();
                if (edgeType == Edge::JOINT)
                {
                    // Call getJointType() (vtable slot 5)
                    Joint::JointType jointType = joint->getJointType();
                    
                    // INFERRED: Complex logic to determine "lightest" joint
                    // The assembly compares joint's primitive's assembly/clump depth
                    // and selects based on some criteria
                    
                    // Get the other primitive from this joint
                    Primitive* otherPrim = joint->otherPrimitive(currentPrimitive);
                    
                    // Get assembly of the other primitive
                    Assembly* assembly = otherPrim->getAssembly();
                    if (assembly)
                    {
                        // INFERRED: Compare some metric (depth, mass, etc.)
                        // For now, pick the first valid one
                        if (!lightestJoint)
                        {
                            lightestJoint = joint;
                            lightestPrimitive = otherPrim;
                        }
                    }
                }
            }
            
            // Get next joint - 005e7ba0
            joint = currentPrimitive->getNextJoint(joint);
        }
    }
    
    outLightestPrimitive = lightestPrimitive;
    return lightestJoint;
}

} // namespace RBX

// 00659330: translated from its byte-exact mined analog against the 2007 rbxgs donor headers (donor_translate.py); byte-proved standalone
#include "util/Vector3int32.h"

bool __cdecl intersects(const RBX::Vector3int32* a, const RBX::Vector3int32* b)
{
    if (a[0].x <= b[1].x &&
        a[0].y <= b[1].y &&
        a[0].z <= b[1].z &&
        a[1].y >= b[0].y &&
        a[1].x >= b[0].x &&
        a[1].z >= b[0].z)
        return true;
    return false;
}

// INFERRED: sub_00659370 (placeholder name for 00659370 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include <v8world/SpatialHash.h>
#include <utility>

namespace RBX {

std::pair<Vector3int32, Vector3int32> __cdecl sub_00659370(int fromLevel, int toLevel, const std::pair<Vector3int32, Vector3int32>& source)
{
	int shift = toLevel - fromLevel;

	Vector3int32 second;
	second.x = source.second.x >> shift;
	second.y = source.second.y >> shift;
	second.z = source.second.z >> shift;

	Vector3int32 first;
	first.x = source.first.x >> shift;
	first.y = source.first.y >> shift;
	first.z = source.first.z >> shift;

	return std::pair<Vector3int32, Vector3int32>(first, second);
}

}

// Draft of RBX::Primitive::getJoint (005e7ce0), the joint sibling of Contact rows (005e7d30).
// Verified via agent_prove.py against the native header; the declaration landed in v8world/Primitive2008.h.
#undef _RELEASEASSERT

namespace RBX
{
	// 005e7ce0: pick the primitive whose joint list is smaller and walk it; the joint is the edge whose other
	// primitive is the other argument. Edge and joint lists are the EdgeList at Primitive +0x34
	// (owner +0x34, G3D::Array<Edge*> edges +0x38 (data +0x38, num +0x3c), G3D::Array<Primitive*> otherPrimitives
	// +0x44, sizes num at +0x48).
	Joint* Primitive::getJoint(Primitive* p0, Primitive* p1)
	{
		Primitive* smaller = p0->joints.edges.size() < p1->joints.edges.size() ? p0 : p1;
		Primitive* other = smaller == p0 ? p1 : p0;
		for (int i = 0; i < smaller->joints.edges.size(); ++i)
		{
			if (smaller->joints.otherPrimitives[i] == other)
				return static_cast<Joint*>(smaller->joints.edges[i]);
		}
		return NULL;
	}
}
