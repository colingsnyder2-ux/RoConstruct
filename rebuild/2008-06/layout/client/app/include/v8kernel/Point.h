// Point.h
// A point fixed to a body, where connectors apply forces.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <G3D/Vector3.h>
#include "v8kernel/KernelIndex.h"
#include "v8kernel/Body.h"

struct NativeBodyPrimitive2008Layout;

namespace RBX
{
	class Point : public KernelIndex
	{
		friend struct ::NativeBodyPrimitive2008Layout;

	public:
		int numOwners;                                    // +0x8

	protected:
		Body* body;                                       // +0xc
		G3D::Vector3 localPos;                            // +0x10
		G3D::Vector3 worldPos;                            // +0x1c
		G3D::Vector3 force;                               // +0x28

	public:
		// KernelData points IndexArray accessor. Out of line in the binary: Kernel::removePoint 005fb1a0 and newPoint
		// 005fb260 call 005fa610 (`lea eax, [ecx + 4]`: kernelIndex after the vptr), ICF-folded with
		// Connector::getKernelIndex; hence noinline, as Connector2008.h declares Connector's. The donor v8kernel/Point.h
		// declares it inline.
		int& getKernelIndex()        // 005fa610 (folded)
		{
			return kernelIndex;
		}
		Point(Body* _body);                               // 0064dc00
		virtual ~Point()                                  // slot 0 (??_G 0064dc50)
		{
		}

		void step();                                      // 0064dc90
		void forceToBody();                               // 0064dc70
		void setWorldPos(const G3D::Vector3& _worldPos);  // 0064dd40
		void accumulateForce(const G3D::Vector3& _force)
		{
			force += _force;
		}
		Body* getBody()
		{
			return body;
		}
		const G3D::Vector3& getWorldPos()
		{
			return worldPos;
		}
		// Donor v8kernel/Point.h (static inline): Kernel::newPoint 005fb260 inlines it (005fb2d2..005fb2ff: body +0xc,
		// then localPos +0x10 / +0x14 / +0x18 compared with fcomp).
		static bool sameBodyAndOffset(const Point& p1, const Point& p2)
		{
			return p1.body == p2.body && p1.localPos == p2.localPos;
		}
	};
}
