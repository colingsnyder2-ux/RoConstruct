#pragma once
#include "G3D/Array.h"
#ifdef NATIVE_PRIMITIVE_NATIVE_BODY
// Opt-in switch (undefined by default, so every existing includer compiles exactly as before): a unit that needs the
// 2008 Body layout behind Primitive::getBody() (native-headers/v8kernel/Body2008.h: root +0x10, pv +0x94; Primitive
// body +0xa0) defines NATIVE_PRIMITIVE_NATIVE_BODY before its first include. This header then reaches neither the
// donor v8kernel/Body.h nor anything that includes it: the donor v8world/IPipelined.h (Kernel.h -> KernelData.h ->
// Body.h) is replaced by the native native-headers/v8kernel/IPipelined2008.h (same layout: novtable, three slots,
// currentStage +0x4), and Anchor / Clump / Contact / Edge / RigidJoint, which this header uses only through
// pointers, are forward-declared instead of included (their donor headers reach Edge.h -> IPipelined.h). Such a
// unit must not include the donor Body.h, Edge.h, Joint.h, Kernel.h or a header that reaches them.
#include "v8kernel/IPipelined2008.h"
#include "v8kernel/Body2008.h"
#include "v8world/Geometry.h"
#include "v8world/IMoving.h"
#include "v8world/SurfaceData.h"
#include "util/PV.h"
#else
#include "v8world/Anchor.h"
#include "v8world/Clump.h"
#include "v8world/Contact.h"
#include "v8world/Edge.h"
#include "v8world/Geometry.h"
#include "v8world/IMoving.h"
#include "v8world/IPipelined.h"
#include "v8world/SurfaceData.h"
#include "v8world/RigidJoint.h"
#endif
#include "util/Guid.h"
#include "util/Vector3int32.h"
#include "util/Extents.h"
#include "util/SurfaceType.h"
#include "util/ComputeProp.h"
#include "util/Face.h"
#include "util/Velocity.h"

namespace RBX
{
	class Edge;
	class Clump;
	class World;
	class SpatialNode;
	class Controller;
	class Assembly;
	class IMoving;
	class Anchor;
	class Joint;
	class RigidJoint;
	class Contact;
	class Primitive;

	class EdgeList
	{
	public:
		Primitive* owner;
		G3D::Array<Edge*> edges;
		G3D::Array<Edge*> pending;
	public:
		EdgeList(Primitive* owner) : owner(owner) {}
	public:
		bool hasEdge();
	public:
		static void insertEdge(Primitive*, Edge*, EdgeList&);
		static void removeEdge(Primitive*, Edge*, EdgeList&);
	};

	class Primitive : public IPipelined
	{
		friend class SpatialHash;

	private:
		Guid guid;
		bool guidSetExternally;
		int edgeVersion;
		EdgeList contacts;
		EdgeList joints;
		int worldIndex;
		int traverseId;
		World* world;
		Clump* clump;
		int clumpDepth;
		SpatialNode* spatialNodes;
		Vector3int32 oldSpatialMin;
		Vector3int32 oldSpatialMax;
		mutable Extents fuzzyExtents;
		mutable int fuzzyExtentsStateId;
	protected:
		Geometry* geometry;
		Body* body;
		IMoving* myOwner;
		bool dragging;
		bool anchored;
		bool jointAnchored; // Original third anchor-state flag; semantic name provisional.
		bool canSleep;
		bool canCollide;
		float friction;
		float elasticity;
		SurfaceType surfaceType[6];
		SurfaceData* surfaceData[6];
		Controller* controller;
		ComputeProp<float, Primitive> JointK;
	public:
		void setUnknown0x14(int value);   // 005e7420 (INFERRED evidence name from Primitive2008.h; scratch header add)
		static bool disableSleep;
	private:
		static bool ignoreBool;
  
	public:
		int& worldIndexFunc() 
		{
			return worldIndex;
		}
	private:
		void onChangedInKernel();
		G3D::Vector3 clipToSafeSize(const G3D::Vector3& newSize);
		Extents computeFuzzyExtents() const;
	protected:
		float computeJointK() const;
	public:
		//Primitive(const Primitive&);
		Primitive(Geometry::GeometryType);
		virtual ~Primitive();
	public:
		const Guid& getGuid() const 
		{
			return guid;
		}
		void setGuid(const Guid&);
		World* getWorld() const 
		{
			return world;
		}
		void setWorld(World* world)
		{
			this->world = world;
		}
		Clump* getClump() const
		{
			return clump;
		}
		void setClump(Clump* set);
		int getClumpDepth() const
		{
			return clumpDepth;
		}
		void setClumpDepth(int value)
		{
			clumpDepth = value;
		}
		int getTraverseId() const;
		void setTraverseId(int);
		Assembly* getAssembly() const;
		const Geometry* getGeometry() const
		{
			return geometry;
		}
		Geometry* getGeometry()
		{
			return geometry;
		}
		void setPrimitiveType(Geometry::GeometryType geometryType);
		Geometry::GeometryType getPrimitiveType() const;
		const Body* getBody() const
		{
			return body;
		}
		Body* getBody()
		{
			return body;
		}
		void setOwner(IMoving* owner)
		{
			myOwner = owner;
		}
		IMoving* getOwner() const
		{
			return myOwner;
		}
		__declspec(noinline) const G3D::CoordinateFrame& getCoordinateFrame() const;
		G3D::CoordinateFrame getGridCorner() const;
		void setCoordinateFrame(const G3D::CoordinateFrame& value);
		void setGridCorner(const G3D::CoordinateFrame& gridCorner);
		void setPV(const PV&);
		void setVelocity(const Velocity& vel);
		void setMassInertia(float);
		void setDragging(bool _dragging);
		bool getDragging() const
		{
			return dragging;
		}
		void setAnchor(bool _anchored);
		bool getAnchor() const
		{
			return anchored;
		}
		void setJointAnchored(bool _jointAnchored);  // 005e8140 (analog name; +0xaa sibling of setDragging 005e8050 /
		                                             // setAnchor 005e80d0, body in PrimitiveState.cpp)
		void setCanCollide(bool value);
		const bool getCanCollide() const
		{
			return canCollide;
		}
		void setCanSleep(bool _canSleep);
		const bool getCanSleep() const
		{
			return canSleep;
		}
		void setFriction(float _friction);
		float getFriction() const
		{
			return this->friction;
		}
		void setElasticity(float _elasticity);
		float getElasticity() const
		{
			return this->elasticity;
		}
		void setGridSize(const G3D::Vector3& gridSize);
		const G3D::Vector3& getGridSize() const
		{
			return geometry->getGridSize();
		}
		virtual float getRadius() const 
		{
			return geometry->getRadius();
		}
		float getPlanarSize() const;
		Extents getExtentsLocal() const
		{
			G3D::Vector3 hVec = geometry->getGridSize() * 0.5f;
			return Extents(-hVec, hVec);
		}
		Extents getExtentsWorld() const
		{
			return getExtentsLocal().toWorldSpace(getCoordinateFrame());
		}
		const Extents& getFastFuzzyExtents() const;
		bool hitTest(const G3D::Ray& worldRay, G3D::Vector3& worldHitPoint, bool& inside);
		Face getFaceInObject(NormalId objectFace);
		Face getFaceInWorld(NormalId objectFace);
		G3D::CoordinateFrame getFaceCoordInObject(NormalId objectFace);
		void setSurfaceType(NormalId id, SurfaceType newSurfaceType);
		SurfaceType getSurfaceType(NormalId id) const
		{
			return surfaceType[id];
		}
		void setSurfaceData(NormalId id, const SurfaceData& newSurfaceData);
		const SurfaceData& getSurfaceData(NormalId id) const
		{
			if (!surfaceData[id])
			{
				return SurfaceData::empty();
			}
			else
			{
				return *surfaceData[id];
			}
		}
		void setController(Controller* _controller);
		Controller* getController()
		{
			return controller;
		}
		float getJointK() const
		{
			return JointK;
		}
	private:
		RigidJoint* getFirstRigidAt(Edge* start);
	public:
		int getNumJoints2() const
		{
			return joints.edges.size();
		}
		int countNumJoints() const;
		int getNumContacts() const
		{
			return contacts.edges.size();
		}
		// 005e7af0 (registry placeholder func_005e7af0; analog name, INFERRED): out of line, `ret 4`, returns
		// contacts.edges[i] (edge data at Primitive +0x1c, count at +0x20 as getNumContacts reads it); caller
		// PartInstance::render3dAdorn 0059e9c8 (showContactPoints loop).
		Contact* getContact(int i);
		int getNumEdges() const;
		bool hasEdge();
		Edge* getFirstEdge() const;
		Edge* getNextEdge(Edge* e) const;
		Joint* getJoint(int i) const;   // 005e7ae0 (INFERRED name, see Primitive2008.h)
		Joint* getFirstJoint() const;
		Joint* getNextJoint(Joint* prev) const;
		Contact* getFirstContact();
		Contact* getNextContact(Contact* prev);
		RigidJoint* getFirstRigid();
		RigidJoint* getNextRigid(RigidJoint* prev);
		//Primitive& operator=(const Primitive&);
  
	private:
		static const int fuzzyExtentsReset();
	protected:
		static Geometry* newGeometry(Geometry::GeometryType geometryType);
	public:
		static void onNewTouch(Primitive* p0, Primitive* p1);
		static float squaredDistance(const Primitive&, const Primitive&);
		static bool aaBoxCollide(const Primitive& p0, const Primitive& p1);
		static float defaultElasticity();
		static float defaultFriction();
		static void insertEdge(Edge*);
		static void removeEdge(Edge*);
		static Joint* getJoint(Primitive* p0, Primitive* p1);
		static Contact* getContact(Primitive* p0, Primitive* p1);
		static Primitive* downstreamPrimitive(Joint*);
	};
}

