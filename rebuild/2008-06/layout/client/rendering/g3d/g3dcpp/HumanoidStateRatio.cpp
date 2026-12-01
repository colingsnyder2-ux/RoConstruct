// =============================================================================
// Vector3__Exact_HumanoidStateRatio.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/g3dcpp/Vector3__Exact_HumanoidStateRatio.cpp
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

#include "v8kernel/Body2008.h"
#include "v8kernel/KernelIndex.h"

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

namespace RBX
{
namespace HUMAN
{

float HumanoidState::getRatio() const
{
    Body* body = humanoid->getTorsoBody();
    if (body)
        return body->getCoordinateFrame().vectorToObjectSpace(G3D::Vector3::unitY()).y;
    return 1.0f;
}

}
}
