// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// Inactive recovery of the helper referenced by HumanoidState::tipped 00643a30.
#include "v8kernel/Body2008.h"
#include "v8kernel/KernelIndex.h"

// Unit-local Connector declaration used by RunningBaseForce.cpp; it keeps the
// donor v8kernel/Body.h out of this Body2008.h unit.
namespace RBX
{
    class Body;

    class Connector : public KernelIndex
    {
    public:
        Connector() {}
        __declspec(noinline) int& getKernelIndex() { return kernelIndex; }
        virtual ~Connector() {}
        virtual void computeForce(const float dt, bool throttling) = 0;
        virtual bool canThrottle() const { return true; }
        virtual bool getBroken() { return false; }
        virtual Body* getBody(int i) = 0;
        virtual float potentialEnergy() { return 0.0f; }
    };
}

#define NATIVE_HUMANOID_UNIT_CONNECTOR
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidState.h"

namespace RBX {
namespace HUMAN {

float HumanoidState::getRatio() const
{
    Body* body = humanoid->getTorsoBody();
    if (body)
        return body->getCoordinateFrame().vectorToObjectSpace(G3D::Vector3::unitY()).y;
    return 1.0f;
}

}
}
