// Flying.cpp
// The humanoid Flying state: its name, constructor and empty force step.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: a separate file in the original; Jumping (00667c40, 00667a40) calls both of these small bodies instead of
// inlining them.
#include "humanoid/Humanoid2008.h"
#include "humanoid/HumanoidStates2.h"

namespace RBX
{
	namespace HUMAN
	{
		const char sFlying[] = "Flying";

		Flying::Flying(Humanoid* humanoid) : Base(humanoid, 300.0f, 50.0f) {}

		void Flying::onComputeForce(float dt) {}
	}
}
