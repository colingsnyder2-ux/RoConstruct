// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
#include <G3D/Vector3.h>
#include <G3D/g3dmath.h>
#include <algorithm>
#include "util/Velocity.h"
#include "v8kernel/Body2008.h"
#include "v8world/Primitive2008.h"
#include "v8kernel/KernelIndex.h"
#include "humanoid/HumanoidStates1.h"
#include "humanoid/HumanoidStates2.h"

namespace RBX
{
	class Body;

	class Connector : public KernelIndex
	{
	public:
		Connector() {}
		__declspec(noinline) int& getKernelIndex() { return kernelIndex; }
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
		virtual Body* getBody(int i) = 0;
		virtual float potentialEnergy()                                 // slot 5 (005e72c0)
		{
			return 0;
		}
	};
}

#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "AppUnit664/HumanoidForceLimits.h"

namespace RBX {
namespace HUMAN {
// 0066e6a0

// 00666550

}
}
