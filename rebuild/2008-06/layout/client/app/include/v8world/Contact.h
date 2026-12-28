// Contact.h
// Contacts between two primitives, by shape pair.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include "v8world/Edge.h"

struct NativeWorldShapesLayout;
namespace G3D { class Vector3; class Vector3int16; }

namespace RBX
{
	class Ball;
	class Block;
	class Body;
	class ContactConnector;
	class Kernel;

	class __declspec(novtable) Contact : public Edge
	{
		friend struct ::NativeWorldShapesLayout;

	public:
		// Donor Contact.h inline (steppingIndexFunc is the IndexArray accessor of +0x24): SleepStage's steppingContacts /
		// touchingContacts (IndexArray<Contact, &Contact::steppingIndexFunc>) read and write it in 0064b1b0 / 0064bf90.
		int& steppingIndexFunc()
		{
			return steppingIndex;
		}

	private:
		int lastContactStep;   // +0x20
		int steppingIndex;     // +0x24
		float jointK;          // +0x28
		float elasticJointK;   // +0x2c
		float kFriction;       // +0x30

	private:
		virtual void putInKernel(Kernel* _kernel)       // slot 1 (0060cb10)
		{
			IPipelined::putInKernel(_kernel);
			onPrimitiveContactParametersChanged();
		}
		virtual void removeFromKernel()                 // slot 2 (0060cb30)
		{
			deleteAllConnectors();
			IPipelined::removeFromKernel();
		}
		virtual Edge::EdgeType getEdgeType() const      // slot 3 (007286a0, folded)
		{
			return CONTACT;
		}

	protected:
		void deleteConnector(ContactConnector*& c);     // 00606d10
		// 00606e00 (`ret 8`, placeholder func_00606e00): new ContactConnector(jointK +0x28, elasticJointK +0x2c,
		// kFriction +0x30) 00606d40, stores the two Body arguments at connector +0x14 / +0x18, then
		// getKernel()->insertConnector 005fb160. Donor name Contact::createConnector() (the 2008 one takes the bodies);
		// called by BallBallContact 00606f80, BallBlockContact 00607150 and BlockBlockContact 00607cc0.
		ContactConnector* createConnector(Body* b0, Body* b1);   // 00606e00
		virtual void deleteAllConnectors() = 0;         // slot 5
		virtual bool stepContact() = 0;                 // slot 6

	public:
		Contact(Primitive* prim0, Primitive* prim1);    // 00606c20

		// donor v8world/Contact.h; bodies in native-classes/ContactUnit2008Contact.cpp. step: stepContact slot 6, then
		// Primitive::onNewTouch 005e7530 on the first touching step. computeIsAdjacent: computeIsColliding slot 7 with
		// +space, then -space. The hit counters are read by contactPairHitRatio / contactFeatureHitRatio
		// (DataModel::evaluate 005760a1 / 005760d5) and incremented by BlockBlockContact 00607d3b / 00607d07 /
		// 00607588 / 00607548.
		bool step(int uiStepId);                        // 00606c50
		bool computeIsAdjacent(float spaceAllowed);     // 00606ca0
		static int contactPairMatches;                  // 0097b880
		static int contactPairMisses;                   // 0097b884
		static int contactFeatureMatches;               // 0097b888
		static int contactFeatureMisses;                // 0097b88c
		static float contactPairHitRatio();             // 00606bc0
		static float contactFeatureHitRatio();          // 00606bf0

		virtual bool computeIsColliding(float overlapIgnored) = 0;   // slot 7
		virtual int numConnectors() const = 0;                       // slot 8 (analog name)
		virtual ContactConnector* getConnector(int i) = 0;           // slot 9 (analog name)

		void onPrimitiveContactParametersChanged();     // 00607ad0
	};

	class BallBallContact : public Contact
	{
	public:
		~BallBallContact() {}  // n23 bdiff 0060cb70: explicit dtor stores vptr before delete test
		friend struct ::NativeWorldShapesLayout;

	private:
		ContactConnector* ballBallConnector;            // +0x34

		// Donor v8world/Contact.h inline accessor (rbx_static_cast of getGeometry; no code of its own). It needs the
		// complete Ball (v8world/Ball2008.h), so it is only declared here and defined inline by the unit that uses it
		// (BallBallContactStep.cpp: computeIsColliding 00606e90 / stepContact 00606f80).
		Ball* ball(int i);

	private:
		virtual void deleteAllConnectors()              // slot 5 (0060cb50)
		{
			if (ballBallConnector)
				deleteConnector(ballBallConnector);
		}
		virtual bool stepContact();                     // slot 6 (00606f80)
		virtual bool computeIsColliding(float overlapIgnored);   // slot 7 (00606e90)
		virtual int numConnectors() const               // slot 8 (0060cb60)
		{
			return ballBallConnector ? 1 : 0;
		}
		virtual ContactConnector* getConnector(int i)   // slot 9 (0060cbc0)
		{
			return ballBallConnector;
		}

	public:
		BallBallContact(Primitive* p0, Primitive* p1)   // 0060cae0
			: Contact(p0, p1),
			  ballBallConnector(NULL)
		{
		}
	};

	class BallBlockContact : public Contact
	{
	public:
		~BallBlockContact() {}  // n23 bdiff 0060cbd0: explicit dtor stores vptr before delete test
		friend struct ::NativeWorldShapesLayout;

	private:
		ContactConnector* ballBlockConnector;           // +0x34
		// onBorder is int&: 00607020 passes the reference straight to Block::projectToFace 00647b90 (`int& onBorder`)
		// and stepContact 00607150 reads it back as a dword (`mov edx, [esp + 0x18]; test edx, edx`).
	public:
		// INFERRED: original call at 00607bd0 targets the public QAE form of this overload (orig.map 00607020).
		bool computeIsColliding(int& onBorder, G3D::Vector3int16& clip,
			G3D::Vector3& projectionInBlock, float overlapIgnored); // 00607020

	private:
		// Donor v8world/Contact.h inline accessors (no code of their own). prim0 is the ball, prim1 the block: 00607150
		// reads the radius through +0xc -> +0x9c and the block geometry through +0x10 -> +0x9c. ball() / block() need
		// the complete Ball / Block (v8world/Ball2008.h, Block2008.h, which this header does not include), so they are
		// only declared here and defined inline by the units that use them (BallBlockContactStep.cpp).
		Primitive* ballPrim()
		{
			return getPrimitive(0);
		}
		Primitive* blockPrim()
		{
			return getPrimitive(1);
		}
		Ball* ball();
		Block* block();

	private:
		virtual void deleteAllConnectors()              // slot 5 (0060cb50, folded with BallBallContact's)
		{
			if (ballBlockConnector)
				deleteConnector(ballBlockConnector);
		}
		virtual bool stepContact();                     // slot 6 (00607150)
		virtual bool computeIsColliding(float overlapIgnored);   // slot 7 (00607bd0)
		virtual int numConnectors() const               // slot 8 (0060cb60, folded)
		{
			return ballBlockConnector ? 1 : 0;
		}
		virtual ContactConnector* getConnector(int i)   // slot 9 (0060cbc0, folded)
		{
			return ballBlockConnector;
		}

	public:
		BallBlockContact(Primitive* p0, Primitive* p1)  // 0060cb90
			: Contact(p0, p1),
			  ballBlockConnector(NULL)
		{
		}
	};
}

#include "v8kernel/Connector.h"
#include "util/NormalId.h"
#include <G3D/Array.h>

namespace G3D
{
	class Vector2;   // intersectRectQuad 00608160 takes it by reference only
}

struct NativeLeaves2008Layout;

namespace RBX
{
	class Block;

	class BlockBlockContact : public Contact
	{
		friend struct ::NativeLeaves2008Layout;

	private:
		G3D::Array<ContactConnector*> connectors;   // +0x34
		G3D::Array<bool> matched;                   // +0x40
		int separatingAxisId;                       // +0x4c (no reader found)
		int separatingBodyId;                       // +0x50 (no reader found)
		float separation;                           // +0x54
		int cachedBody;                             // +0x58
		bool planeContact;                          // +0x5c
		int cachedAxis;                             // +0x60
		int feature[2];                             // +0x64
		int bPlane;                                 // +0x6c
		int bOther;                                 // +0x70
		NormalId planeID;                           // +0x74
		NormalId otherPlaneID;                      // +0x78

		void deleteUnmatchedConnectors();                        // 00607e00 (`ret`; donor name)
		// 00607cc0 (`ret 0x14`, placeholder func_00607cc0; donor v8world/Contact.h signature): GeoPair::match 00606a50
		// on connectors[i] +0x8, contactPairMatches / contactPairMisses, createConnector 00606e00.
		ContactConnector* matchContactConnector(Body* b0, Body* b1, GeoPairType _pairType, int param0, int param1);   // 00607cc0
		// 00607280 (`ret 4`, one float argument, bool in al): writes cachedBody +0x58, planeContact +0x5c, cachedAxis
		// +0x60 and feature[] +0x64; called by computeIsColliding 00607c20 / stepContact 00608830 after aaBoxCollide.
		// Donor name (donor getBestPlaneEdge(bool& planeContact, float overlapIgnored); 2008 planeContact is +0x5c).
		bool getBestPlaneEdge(float overlapIgnored);             // 00607280
		void loadGeoPairEdgeEdge(int b0, int b1, int edge0, int edge1);   // 00607ea0 (`ret 0x10`; donor name)
		void loadGeoPairEdgeEdgePlane(int edgeBody, int planeBody, int edge0, int edge1);   // 00608030 (`ret 0x10`; donor name)
		// 00607f90 (`ret 0x14`; POINT_PLANE_PAIR = 4): donor loadGeoPairPointPlane. Builds a point/plane pair from
		// the block face-vertex table (0084aec8); param0 = pointID, param1 = planeFaceID (GeoPair pairData).
		void loadGeoPairPointPlane(int pointBody, int planeBody, int pointID, NormalId pointFaceID, NormalId planeFaceID);   // 00607f90 (donor name)
		// Donor v8world/Contact.h inline accessor (static_cast<Block*>(getPrimitive(i)->getGeometry()), Primitive +0x9c:
		// 00607f3e..00607f42 in loadGeoPairEdgeEdge 00607ea0). Declared only: its body needs the complete 2008 Primitive,
		// which this header cannot include (BlockBlockContactStep.cpp keeps a unit-local Primitive with the inline
		// aaBoxCollide), so the unit that uses it defines it inline (BlockBlockContactStep.cpp).
		Block* block(int i);
		int computePlaneContact();                               // 00608580 (`ret`; donor name, result unused)
		// 00608160 (`ret 8`, thiscall: ecx = this kept in edi, planeRect [esp+4] read as x / y, otherQuad [esp+8] read as
		// eight floats; called only by computePlaneContact 00608580 at 00608783 with its planeRect and otherQuad[4]
		// locals): donor v8world/Contact.h signature (the donor's own comment 'might not be correct?' dropped: the
		// two-pointer thiscall and the int result in eax, read by nobody, agree with it). Calls loadGeoPairPointPlane
		// 00607f90 and loadGeoPairEdgeEdgePlane 00608030 with bPlane +0x6c / bOther +0x70 / planeID +0x74 /
		// otherPlaneID +0x78.
		int intersectRectQuad(G3D::Vector2& planeRect, G3D::Vector2 (&otherQuad)[4]);   // 00608160 (donor name)
		void updateConnectors();                                 // 006087a0 (analog name; called by stepContact)

		virtual bool computeIsColliding(float overlapIgnored);   // slot 7 (00607c20)
		virtual void deleteAllConnectors();                      // slot 5 (00607c60)
		virtual bool stepContact();                              // slot 6 (00608830)
		virtual int numConnectors() const;                       // slot 8 (0060d580)
		virtual ContactConnector* getConnector(int i);           // slot 9 (0060d590)

	public:
		static float contactPairHitRatio();              // 00606bc0
		static float contactFeatureHitRatio();           // 00606bf0
		BlockBlockContact(Primitive* p0, Primitive* p1);         // 0060d500
		// implicit virtual destructor 0060d5a0 (??_G 0060d610), see above
	};
}
