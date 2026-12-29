// Connector.h
// Forces between two bodies: contacts, breakable links and motors.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>
#include "v8kernel/KernelIndex.h"
#include "v8kernel/Body.h"
#include "v8kernel/Pair.h"
#include "v8kernel/Point.h"
#include "v8kernel/Constants.h"
#include "util/Math.h"

namespace RBX
{
	class KernelInput
	{
	private:
		float lastGoal;      // +0x0
		float currentGoal;   // +0x4
		float increment;     // +0x8
		bool latchToZero;    // +0xc

		static float calculateIncrement(float value, float currentGoal, int steps)
		{
			return (value - currentGoal) / steps;
		}

	public:
		KernelInput() : lastGoal(0), currentGoal(0), increment(0), latchToZero(false) {}

		// 006064ce..006064f0 (inlined): returns the goal of this step and advances by the increment.
		float setGoal(float goal)
		{
			if (latchToZero)
			{
				latchToZero = false;
				currentGoal = (currentGoal + goal) * 0.5f;
			}
			float answer = currentGoal;
			currentGoal = increment + currentGoal;
			return answer;
		}

		// RotateVJoint::stepWorld 00645d00 (inlined)
		void setDelta(float value)
		{
			increment = value;
			if (value == 0.0f)
				latchToZero = true;
		}

		// RotatePJoint::stepWorld 00645cb0 (inlined): spreads the way to a new goal over the kernel steps
		void setGoalCalc(float value)
		{
			if (value == lastGoal)
			{
				currentGoal = value;
				increment = 0.0f;
			}
			else
			{
				lastGoal = value;
				increment = calculateIncrement(value, currentGoal, Constants::kernelStepsPerWorldStep());
			}
		}
	};

	class Connector : public KernelIndex
	{
	public:
		Connector() {}
		// KernelData indexes Connector through the proven KernelIndex +0x4
		// field. The donor declaration is noinline; no layout or vtable effect.
		int& getKernelIndex() { return kernelIndex; }
		virtual ~Connector() {}                                         // slot 0 (??_G 006062c0)
		virtual void computeForce(const float dt, bool throttling) = 0; // slot 1
		virtual bool canThrottle() const                                // slot 2 (00565950)
		{
			return true;
		}
		virtual bool getBroken()                                        // slot 3 (0060a2f0)
		{
			return false;
		}
		virtual Body* getBody(int i) = 0;                               // slot 4 (analog name)
		virtual float potentialEnergy()                                 // slot 5 (005e72c0)
		{
			return 0;
		}
	};

	// ContactConnector(k, kNeg, kFriction) 00606d40: GeoPair() 00613060 at +0x8, frictionOffset +0x44 = 0 then
	// Vector3::zero(), k +0x2c, kNeg +0x34, kFriction +0x30, firstApproach +0x38, threshold +0x3c, forceMagLast +0x40.
	class ContactConnector : public Connector
	{

	protected:
		GeoPair geoPair;                  // +0x8
		float k;                          // +0x2c
		float kFriction;                  // +0x30
		float kNeg;                       // +0x34
		float firstApproach;              // +0x38
		float threshold;                  // +0x3c
		float forceMagLast;               // +0x40
		G3D::Vector3 frictionOffset;      // +0x44

	public:
		// Out of line: Contact::createConnector 00606e00 calls 00606d40 inside its EH frame (`call 0x606d40` after
		// createConnector 00606e00).
		ContactConnector(float _k, float _kNeg, float _kFriction);      // 00606d40

		// No code of its own: PartInstance::render3dAdorn passes connector + 0x8 straight to GeoPair::computePosition
		// 00599250 as ecx (0059e9f1..0059e9f4). The donor v8kernel/Connector.h has no accessor (the mined analog reads
		// the field directly).
		GeoPair& getGeoPair()   // INFERRED: analog name, geoPair +0x8
		{
			return geoPair;
		}

		bool match(Body* _b0, Body* _b1, GeoPairType _pairType, int param0, int param1)
		{
			return geoPair.match(_b0, _b1, _pairType, param0, param1);
		}

		// 00606770 (placeholder func_00606770, `add ecx, 8; jmp 00606270`): out of line forwarder to the GeoPair test
		// GeoPair::isWithinPointPlaneTolerance 00606270 (GeoPair2008.h) of geoPair +0x8; BlockBlockContact::
		// deleteUnmatchedConnectors 00607e00 calls it on connectors[i] (00607e2f). No donor or registry name: analog
		bool isGeoPairWithinTolerance();                                // 00606770

		// Forwarders to the 2008 GeoPair2008.h inlines (the donor v8kernel/Pair.h has neither): setEdgeEdge is inlined
		// into BlockBlockContact::loadGeoPairEdgeEdge 00607ea0 (00607f70..00607f81, geoPair +0x8), setBody into
		// matchContactConnector 00607cc0 (00607d47 / 00607d50) and Contact::createConnector 00606e00 (00606e5a /
		// 00606e5d), body0 / body1 at connector +0x14 / +0x18.
		void setEdgeEdge(const G3D::Vector3* offset0, const G3D::Vector3* offset1, NormalId norm0, NormalId norm1)   // INFERRED: forwards to geoPair (+0x8)
		{
			geoPair.setEdgeEdge(offset0, offset1, norm0, norm1);
		}
		void setEdgeEdgePlane(const G3D::Vector3* offset0, const G3D::Vector3* offset1, NormalId norm0, NormalId norm1, NormalId planeID, float edgeLength)   // INFERRED: forwards to geoPair (+0x8)
		{
			geoPair.setEdgeEdgePlane(offset0, offset1, norm0, norm1, planeID, edgeLength);
		}
		void setBody(int i, Body* b)   // INFERRED: analog name, forwards to geoPair (+0x8)
		{
			geoPair.setBody(i, b);
		}
		// Forwarders to the GeoPair2008.h inlines setBallBlock (BallBlockContact::stepContact 00607150, 00607246..
		// 00607252) and setBallBall (BallBallContact::stepContact 00606f80, 00606ff4..00607001), geoPair +0x8.
		void setBallBlock(float radius0, const G3D::Vector3* offset1, NormalId normId, GeoPairType pairType)   // INFERRED: forwards to geoPair (+0x8)
		{
			geoPair.setBallBlock(radius0, offset1, normId, pairType);
		}
		void setBallBall(float radius0, float radius1)   // INFERRED: forwards to geoPair (+0x8)
		{
			geoPair.setBallBall(radius0, radius1);
		}

		virtual void computeForce(const float dt, bool throttling);    // slot 1 (00606780)
		virtual bool canThrottle() const;                               // slot 2 (00606250; reads Body +0x30)
		virtual Body* getBody(int i)                                    // slot 4 (00606230)
		{
			return geoPair.getBody(i);
		}

		// The active / inactive counters are incremented only by computeForce 00606780 (00606832 when the normal
		// force is positive / 00606a1b otherwise) and read and reset by percentConnectorsActive 00606100
		// ContactUnit2008ConnectorBody.cpp.
		static int numActiveConnectors;                                 // 0097b878
		static int numInactiveConnectors;                               // 0097b87c
		static float percentConnectorsActive();                         // 00606100
	};

	// PointToPointBreakConnector: point0 +0x8, point1 +0xc, k +0x10 (potentialEnergy 006061f0), breakForce +0x14,
	// broken +0x18 (getBroken 00645a60).
	class PointToPointBreakConnector : public Connector
	{

	protected:
		Point* point0;                    // +0x8
		Point* point1;                    // +0xc
		float k;                          // +0x10
		float breakForce;                 // +0x14
		bool broken;                      // +0x18

		// Donor member (tools/rbxgs v8kernel/Connector.h declares it); no address of its own: inlined into
		// NormalBreakConnector::computeForce 00606670, -force to point0 (+0x8) and force to point1 (+0xc).
		void forceToPoints(const G3D::Vector3& force)
		{
			point0->accumulateForce(-force);
			point1->accumulateForce(force);
		}

	public:
		PointToPointBreakConnector(Point* _point0, Point* _point1, float _k, float _breakForce)
			: point0(_point0),
			  point1(_point1),
			  k(_k),
			  breakForce(_breakForce),
			  broken(false)
		{
		}

		virtual void computeForce(const float dt, bool throttling);    // slot 1 (006065d0)
		virtual bool getBroken()                                        // slot 3 (00645a60)
		{
			return broken;
		}
		virtual Body* getBody(int i);                                   // slot 4 (00606150)
		virtual float potentialEnergy();                                // slot 5 (006061f0)
	};

	class NormalBreakConnector : public PointToPointBreakConnector
	{

	private:
		NormalId normalIdBody0;           // +0x1c

	public:
		NormalBreakConnector(Point* _point0, Point* _point1, float _k, float _breakForce, NormalId _normalIdBody0)
			: PointToPointBreakConnector(_point0, _point1, _k, _breakForce),
			  normalIdBody0(_normalIdBody0)
		{
		}

		virtual void computeForce(const float dt, bool throttling);    // slot 1 (00606670)
	};

	// RotateConnector(base0, ray0, ref0, ref1, kValue, armLength) 00606170: k +0x8 = kValue * armLength * armLength,
	// base0 +0xc, ray0 +0x10, ref0 +0x14, ref1 +0x18, lastRotation +0x1c = 0, windings +0x20 = 0, kernelInput +0x24.
	class RotateConnector : public Connector
	{

	private:
		float k;                          // +0x8
		Point* base0;                     // +0xc
		Point* ray0;                      // +0x10
		Point* ref0;                      // +0x14
		Point* ref1;                      // +0x18
		float lastRotation;               // +0x1c
		int windings;                     // +0x20
		KernelInput kernelInput;          // +0x24

		void computeParams(G3D::Vector3& normal, float& rotation, float& rotVel);   // 006062e0

	public:
		RotateConnector(Point* base0, Point* ray0, Point* ref0, Point* ref1, float kValue, float armLength);   // 00606170
		KernelInput* getKernelInput()
		{
			return &kernelInput;
		}
		virtual void computeForce(const float dt, bool throttling);    // slot 1 (006064a0)
		virtual Body* getBody(int i);                                   // slot 4 (006061d0)
	};
}
