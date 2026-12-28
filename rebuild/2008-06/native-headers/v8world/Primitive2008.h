#pragma once
// INFERRED: header declares getFirstRigid/getFirstRigidAt/getNextRigid, so AppUnit5E4Primitive.cpp enables the 005e7c80 body (27 B, measured byte-identical).
#define PRIMITIVE_HEADER_DECLARES_GETFIRSTRIGID
#define PRIMITIVE_HEADER_DECLARES_GETFIRSTRIGID
// 2008-06 native RBX::Primitive and RBX::EdgeList (inactive). Declared under a non-colliding name: the original path
// v8world/Primitive.h is reached by every unit that includes PartInstance.h / World.h, and a unit must not include
// both this header and the donor v8world/Primitive.h. The base IPipelined comes from native-headers/v8kernel/
// IPipelined2008.h (the native 2008 declaration, so this header can be included next to v8kernel/Body2008.h); a unit
// that also includes the donor v8world/Edge.h (for example through v8world/Contact2008.h) defines
// NATIVE_IPIPELINED2008_DONOR and gets the donor IPipelined of the same layout (see IPipelined2008.h).
// Every field, slot and size below is read from the 2008-06 binary:
//   RTTI     vtable 0083f83c .?AVPrimitive@RBX@@ -> IPipelined (mdisp 0); 4 slots: 0 scalar deleting destructor
//            005e83a0 (calls ~Primitive 005e7df0), 1 IPipelined::putInKernel 00645830, 2 IPipelined::removeFromKernel
//            00645860, 3 getRadius 005e7f10 (geometry->getRadius(), Geometry slot 4, as a tail jump).
//   size     0xfc: the PartInstance constructor 0059d4d0 / destructor 0059b970 embed the Primitive at +0x228
//            (part-embedded-primitive-evidence.json); ComputeProp JointK (0x10) ends at +0xfc.
//   ctor     005e8770 (Primitive(Geometry::GeometryType)): currentStage +0x4 = 0, vtable, guid +0x8 (Guid() 005a8300),
//            guidSetExternally +0x10 = false, +0x14 = 1, contacts EdgeList +0x18 (owner +0x18 = this, two Arrays
//            zeroed), joints EdgeList +0x34 (owner = this), +0x50 = -1, +0x54 = -1, world +0x58 = 0, clump +0x5c = 0,
//            clumpDepth +0x60 = -1, spatialNodes +0x64 = 0, oldSpatialMin +0x68 / oldSpatialMax +0x74 = 0, fuzzyExtents
//            +0x80 = (Vector3::inf(), -Vector3::inf()) (G3D::Vector3::inf 00510960), fuzzyExtentsStateId +0x98 = -2,
//            geometry +0x9c = newGeometry(type) 005e7d80, body +0xa0 = new Body (0xdc, Body() 006149c0), myOwner +0xa4
//            = 0, bytes +0xa8..+0xab = false, canCollide +0xac = true, friction +0xb0 = 0, elasticity +0xb4 =
//            [0082f840], controller +0xe8 = NullController::getStaticNullController() (its function-local static
//            00976384 under guard 00976390, inlined), JointK +0xec (dirty +0xf0 = true, object +0xf4 = this, getFunc
//            +0xf8 = computeJointK 005e7580), then surfaceType[i] +0xb8 / surfaceData[i] +0xd0 = 0 for i < 6.
//   fields   setUnknown0x14 005e7420 writes +0x14 (int) only while world +0x58 is NULL (evidence name); setGuid
//            005e7450 copies the Guid (+0x8, Guid::operator= 005a8200) and sets +0x10; setWorld 006fd220 (+0x58);
//            setClump 005e7550 / getClump 00469080 (clump +0x5c) / getAssembly 005e7570 (Clump +0x24 behind a NULL check; 005e7560
//            is a separate placeholder reading clump->+0x24 without the check); getClumpDepth
//            006d45e0 (+0x60); getFastFuzzyExtents 005e7a50 (fuzzyExtents +0x80, fuzzyExtentsStateId +0x98 against
//            Body::stateIndex +0x90); computeJointK 005e7580 / ContactManager::createContact 0060d770 (geometry +0x9c);
//            getCoordinateFrame 005e82c0 (body +0xa0, Body::pv +0x94); PartInstance::fromPrimitiveConst 00599f80
//            (myOwner +0xa4, IMoving at PartInstance +0x1c0); setDragging 005e8050 (+0xa8) and the two setters
//            005e80d0 (+0xa9) / 005e8140 (+0xaa) that recompute `dragging || anchored || jointAnchored` and notify the
//            world (005e94a0 / 005e94e0); 005e75e0 (+0xab, no notification); getCanCollide 0047edc0 (+0xac) and its
//            setter 005e75b0 (notifies World 005e9460); Contact::onPrimitiveContactParametersChanged 00607ad0
//            (friction +0xb0, elasticity +0xb4, JointK +0xec..+0xf8); setSurfaceType 005e7850 (+0xb8 + 4 * face);
//            setController 005e85e0 / getController 00574fb0 (+0xe8).
//   EdgeList 0x1c: owner +0x0, G3D::Array<Edge*> edges +0x4, G3D::Array<Primitive*> otherPrimitives +0x10 (insertEdge
//            005e8990 appends the Edge with Array<Edge*>::append 005e6640 and the edge's other primitive with
//            Array<Primitive*>::append 0059a190; removeEdge 005e8610; ~EdgeList 005e7910 out of line). The Edge keeps
//            its index in each list at +0x14 / +0x18 (getNextContact 005e7be0: `index + 1 < contacts.edges.size()`).
//   Names of +0x14, +0x50, +0x54, +0x64, +0xa9, +0xaa and +0xab are analog names (as in native-headers/
//   part-embedded/v8world/Primitive.h); offsets and types are the binary's.
#include <G3D/Array.h>
#include <G3D/CoordinateFrame.h>
#include "v8kernel/IPipelined2008.h"
#include "v8world/Geometry2008.h"
#include "util/Guid.h"
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "util/SurfaceType.h"
#include "util/ComputeProp.h"
#include "util/Face.h"
#include "util/PV.h"
#include "v8world/SurfaceData.h"

struct NativeBodyPrimitive2008Layout;
struct NativeContactUnit2008Layout;

namespace RBX
{
	class Body;
	class Assembly;
	class Clump;
	class Contact;
	class Controller;
	class Edge;
	class IMoving;
	class Joint;
	class Primitive;
	class RigidJoint;
	class SpatialNode;
	class SurfaceData;
	class World;

	class EdgeList
	{
		friend struct ::NativeBodyPrimitive2008Layout;
		friend struct ::NativeContactUnit2008Layout;

	public:
		Primitive* owner;                                // +0x0
		G3D::Array<Edge*> edges;                         // +0x4
		G3D::Array<Primitive*> otherPrimitives;          // +0x10

	public:
		EdgeList(Primitive* owner) : owner(owner) {}
		~EdgeList();                                     // 005e7910

		void insertEdge(Edge* e);                        // 005e8990
		void removeEdge(Edge* e);                        // 005e8610
	};

	class Primitive : public IPipelined
	{
		friend struct ::NativeBodyPrimitive2008Layout;   // tests/NativeBodyPrimitive2008Layout.cpp offset asserts
		friend struct ::NativeContactUnit2008Layout;
		// Donor Primitive.h: SpatialHash links its nodes through spatialNodes (+0x64): the SpatialHash node insert 0065a220
		// reads and writes [prim + 0x64] directly.
		friend class SpatialHash;
		// openrbx World.cpp insertPrimitive 005e98f0 / removePrimitive 005ea8b0 store world (+0x58) directly
		// (`mov [esi+0x58], edi` after the array append), as the donor World is a friend of Primitive.
		friend class World;
		friend class BlockBlockContact;   // INFERRED: 00607ea0 / 00608030 read geometry without the inline accessor

	private:
		Guid guid;                                       // +0x8
		bool guidSetExternally;                          // +0x10
		int unknown0x14;                                 // +0x14 (setUnknown0x14 005e7420)
		EdgeList contacts;                               // +0x18
		EdgeList joints;                                 // +0x34
		int worldIndex;                                  // +0x50
		int traverseId;                                  // +0x54
		World* world;                                    // +0x58
		Clump* clump;                                    // +0x5c
		int clumpDepth;                                  // +0x60
		SpatialNode* spatialNodes;                       // +0x64
		Vector3int32 oldSpatialMin;                      // +0x68
		Vector3int32 oldSpatialMax;                      // +0x74
		mutable Extents fuzzyExtents;                    // +0x80
		mutable int fuzzyExtentsStateId;                 // +0x98
	protected:
		Geometry* geometry;                              // +0x9c
		Body* body;                                      // +0xa0
		IMoving* myOwner;                                // +0xa4
		bool dragging;                                   // +0xa8
		bool anchored;                                   // +0xa9
		bool jointAnchored;                              // +0xaa
		bool canSleep;                                   // +0xab
		bool canCollide;                                 // +0xac
		float friction;                                  // +0xb0
		float elasticity;                                // +0xb4
		SurfaceType surfaceType[6];                      // +0xb8
		SurfaceData* surfaceData[6];                     // +0xd0
		Controller* controller;                          // +0xe8
		ComputeProp<float, Primitive> JointK;            // +0xec

	protected:
		float computeJointK() const;                     // 005e7580

	private:
		G3D::Vector3 clipToSafeSize(const G3D::Vector3& newSize); // 005e83c0 ?clipToSafeSize@Primitive@RBX@@AAE?AVVector3@G3D@@ABV34@@Z
		                                                 // (registry: private)
		Extents computeFuzzyExtents() const;

	public:
		Primitive(Geometry::GeometryType geometryType);  // 005e8770
		virtual ~Primitive();                            // 005e7df0 (slot 0 ??_G 005e83a0)
		virtual float getRadius() const;                 // slot 3 (005e7f10)

		void setUnknown0x14(int value);                  // 005e7420 (evidence name)
		// INFERRED: getter name. getPrimitiveSize 00668bb0 (openrbx ClumpStage2.cpp) multiplies by +0x14 zero-extended
		// (`push 0` before __allmul 006a16d0), so the value is read as unsigned.
		unsigned int getSizeMultiplier() const
		{
			return unknown0x14;
		}
		// Donor IndexArray<Primitive, &Primitive::worldIndexFunc> accessor (openrbx Primitive.h): World::insertPrimitive
		// 005e98f0 stores the array size to +0x50, removePrimitive 005ea8b0 reads it and stores -1.
		int& worldIndexFunc()
		{
			return worldIndex;
		}
		static Primitive* downstreamPrimitive(Joint* joint);  // 005e7490 (donor name): the joint's primitive whose body hangs below the other
		const Guid& getGuid() const;                     // 005e7440 (`lea eax, [ecx + 8]`, out of line: called by
		                                                 // lessAssembly 005e5f60 and biggerJointGuid 00668c60; donor name)
		World* getWorld() const
		{
			return world;
		}
		Clump* getClump() const
		{
			return clump;
		}
		void setClump(Clump* set);                       // 005e7550 (body in native-classes/AppUnit5E4PrimitiveParts.cpp;
		                                                 // callers Clump(Primitive*) 005e6cf0 / 005e5ff0, out of line)
		Assembly* getAssembly() const;                   // 005e7570 ?getAssembly@Primitive@RBX@@QBEPAVAssembly@2@XZ
		// 005e7560 (placeholder func_005e7560): `[[prim+0x5c]+0x24]` without the NULL check; SleepStage::onEdgeAdded 0064b1b0 and
		// touchEvent 0064b7c0 call it while wakeEvent(Edge*) 0064bf60 calls the checked getAssembly 005e7570. INFERRED name.
		Assembly* getAssemblyNoCheck() const;
		int getBodyDepth() const;                        // INFERRED: 005e7470 (body->parent ? 1 + depth(parent) : 1; callers TreeStage 00669b60)
		int getClumpDepth() const
		{
			return clumpDepth;
		}
		const Geometry* getGeometry() const
		{
			return geometry;
		}
		Geometry* getGeometry()
		{
			return geometry;
		}
		Body* getBody()
		{
			return body;
		}
		const Body* getBody() const
		{
			return body;
		}
		IMoving* getOwner() const
		{
			return myOwner;
		}
		bool getDragging() const
		{
			return dragging;
		}
		// INFERRED: name of the donor Primitive.h accessor; body the anchored state `dragging || anchored ||
		// jointAnchored` (+0xa8 / +0xa9 / +0xaa) that setDragging 005e8050 / setAnchor 005e80d0 recompute and
		// Clump::getAnchored 005e60e0 reads on the root primitive (inlined there); its out-of-line copy is 005e5f00
		// (Clump unit, byte-identical in native-classes/Clump.cpp).
		bool getAnchor() const
		{
			return dragging || anchored || jointAnchored;
		}
		void setDragging(bool _dragging);                // 005e8050
		void setAnchor(bool _anchored);                  // 005e80d0
		void setJointAnchored(bool _jointAnchored);      // 005e8140 (analog name; +0xaa sibling, body in PrimitiveState.cpp)
		const bool getCanCollide() const
		{
			return canCollide;
		}
		float getFriction() const
		{
			return friction;
		}
		float getElasticity() const
		{
			return elasticity;
		}
		float getJointK() const
		{
			return JointK;
		}
		void setCoordinateFrame(const G3D::CoordinateFrame& value); // 005e8200
		void setPV(const PV& pv);                        // 005e85b0
		void setMassInertia(float mass);                 // 005e8000
		void setGridSize(const G3D::Vector3& gridSize);  // 005e8470
		void setSurfaceType(NormalId id, SurfaceType type);   // 005e7850
		SurfaceType getSurfaceType(NormalId id) const
		{
			return surfaceType[id];
		}
		const SurfaceData& getSurfaceData(NormalId id) const
		{
			return surfaceData[id] ? *surfaceData[id] : SurfaceData::empty();
		}
		void setController(Controller* _controller);     // 005e85e0
		Controller* getController()
		{
			return controller;
		}

		const G3D::CoordinateFrame& getCoordinateFrame() const;   // 005e82c0
		Face getFaceInObject(NormalId objectFace);       // 005e76f0 (callers getFaceInWorld 005e81b0, GlueJoint 00647190)
		Face getFaceInWorld(NormalId objectFace);        // 005e81b0
		// Donor Primitive.h names (openrbx Primitive.cpp); bodies in native-classes/PrimitiveState.cpp.
		G3D::CoordinateFrame getGridCorner() const;      // 005e82e0
		void setGridCorner(const G3D::CoordinateFrame& gridCorner);   // 005e8500 (caller PartInstance 00599730)
		RigidJoint* getFirstRigid();                     // 005e7c80 (donor name; getFirstRigidAt(first joint edge))
		RigidJoint* getFirstRigidAt(Edge* start);        // 005e7c10
		RigidJoint* getNextRigid(RigidJoint* prev);      // 005e7ca0 (getFirstRigidAt(getNextJoint(prev)), tail jump)
		static void insertEdge(Edge* e);                 // 005e89f0 (TreeStage onEdgeAdded caller)
		static void removeEdge(Edge* e);                 // 005e86a0 (TreeStage::onEdgeRemoving 00669c70)
		G3D::CoordinateFrame getFaceCoordInObject(NormalId objectFace); // 005e7680
		const Extents& getFastFuzzyExtents() const;      // 005e7a50 (00606ce6 / 00606cee)

		// Inline in the 2008 binary: World::destroyJoints 005ea3f0 reads joints.edges.size() (+0x3c) directly.
		int getNumJoints() const
		{
			return joints.edges.size();
		}
		// INFERRED: 005e7ae0 (13 bytes, `ret 4`; registry placeholder func_005e7ae0): joints.edges[i] (+0x38 data); name by
		// the donor Primitive.h getJoint family, caller World::destroyJoints 005ea3f0 (call at 005ea41e).
		Joint* getJoint(int i) const;
		// INFERRED: 005e7ce0 (74 bytes, cdecl; registry placeholder func_005e7ce0): scans the joint list of the primitive
		// with fewer joints (+0x3c) for the other primitive in joints.otherPrimitives (+0x44) and returns the matching
		// joints.edges entry (+0x38); donor static Primitive::getJoint(p0, p1) (caller World::createJoints 005ea4d0, 005ea573).
		static Joint* getJoint(Primitive* p0, Primitive* p1);
		Joint* getFirstJoint() const;                    // 005e7b90 ?getFirstJoint@Primitive@RBX@@QBEPAVJoint@2@XZ
		Joint* getNextJoint(Joint* prev) const;          // 005e7ba0
		Edge* getFirstEdge() const;                      // INFERRED: 005e7b00 (same shape as getFirstJoint 005e7b90 over all edges)
		Edge* getNextEdge(Edge* prev) const;             // INFERRED: 005e7b20
		Contact* getFirstContact();                      // 005e7bd0
		Contact* getNextContact(Contact* prev);          // 005e7be0

		static void onNewTouch(Primitive* p0, Primitive* p1);   // 005e7530 (Contact::step 00606c6f)
		// 005e7d30 (registry func_005e7d30, cdecl `add esp, 8` at the callers; donor static Primitive::getContact): scans the
		// smaller contacts list (+0x18); callers SpatialHash 0065a3cf (node insert) and 00659b0d. Body in AppUnit5E4Primitive.cpp.
		static Contact* getContact(Primitive* p0, Primitive* p1);
		// Donor Primitive::disableSleep (data 0097abc1, .bss right before the Primitive-unit statics from 0097abc4); its
		// only readers are SleepStage::computeAssemblyState 0064a795 and 0064a95a (the inline computeCanSleep).
		static bool disableSleep;
		// Inline in the 2008 binary: BlockBlockContact::computeIsColliding 00607c20 and stepContact 00608830 read
		// fuzzyExtents (+0x80) of both primitives directly (`sub reg, -0x80`) and call Extents::overlapsOrTouches
		// 00606b60, with no state check and no call of their own. Name and parameters: the donor Primitive.h.
		static bool aaBoxCollide(const Primitive& p0, const Primitive& p1)
		{
			return p0.fuzzyExtents.overlapsOrTouches(p1.fuzzyExtents);
		}
		// Donor names (tools/rbxgs v8world/Primitive.h); bodies in native-classes/PrimitiveState.cpp. setPrimitiveType
		// calls newGeometry 005e7d80 and World::onPrimitiveGeometryTypeChanged 005e9230 (call at 005e874b).
		void setPrimitiveType(Geometry::GeometryType geometryType);   // 005e86f0
	protected:   // donor Primitive.h: protected static (?newGeometry@Primitive@RBX@@K, as PrimitiveLifetime.cpp references)
		static Geometry* newGeometry(Geometry::GeometryType geometryType);   // 005e7d80
	public:
// Declarations proven by closure symbols of byte-exact recovered methods.
public:
    void setCanSleep(bool);
    void setFriction(float _friction);
    void setElasticity(float _elasticity);
    void setGuid(const Guid& g);
    Contact* getContact(int i);
    void setSurfaceData(NormalId id, const SurfaceData& newSurfaceData);
    void setCanCollide(bool value);
    void setVelocity(const Velocity& vel);
    Extents getExtentsLocal() const
    {
        G3D::Vector3 hVec = geometry->getGridSize() * 0.5f;
        return Extents(-hVec, hVec);
    }
    bool hitTest(const G3D::Ray& ray, G3D::Vector3& hit, bool& inside); // 005e7f20
    bool hitTest(const G3D::Ray& ray, G3D::Vector3& hit, bool& inside) const;
	};
}
