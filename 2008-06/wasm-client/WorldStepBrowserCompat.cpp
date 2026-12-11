// native-flags: /I{headers}/kernel-stages /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/engine-world
// Header-compiled 2008-06 RBX::World::step(float, unsigned, bool) matching WorldLifetime.cpp's real Wasm32 layout
// (replaces MSVC-offset-hardcoded L2_WorldStep_005e9fd0.cpp).
#undef _RELEASEASSERT
#include "v8world/World.h"
#include "v8world/CleanStage2008.h"
#include "v8world/ContactManager.h"
#include "v8world/ClumpStage.h"
#include "v8kernel/Constants.h"
#include <G3D/g3dmath.h>
#include <cmath>
#include <G3D/System.h>

namespace RBX {

class SimJobStage {
public:
	void notifyMovingPrimitives();
};

ClumpStage* World::getClumpStage() {
	return jointStage ? static_cast<ClumpStage*>(jointStage->findStage(IStage::CLUMP_STAGE)) : 0;
}

extern "C" void _ZN3RBX14ContactManager9stepWorldERKN3G3D5ArrayIPNS_9PrimitiveEEE(void*, const void*);
// World2008.h members, real bodies in RBXWorldRecovery_005e9170.cpp: preparePrimitives 005e9550 (once per step call)
// and gatherActivePrimitives 005e9bb0 (per world step: moving primitives into +0xb8, the broadphase input).
extern "C" void _ZN3RBX5World12sub_005e9550Ei(World*, int);
extern "C" void _ZN3RBX5World12sub_005e9bb0Ev(World*);
extern int environmentalThrottleMode;   // 0097ac54 (.bss 0 = auto: throttle once stepping falls behind real time)

// World::step(float, unsigned, bool) 005e9fd0; v8world/World.h declares only step(float), so the two extra arguments
// reach the body through these (set by the mangled-name entry points below, reset after each call).
static unsigned gStepUpdateArgument = 0;
static bool gStepSkipBroadphase = false;

// 005e9fd0, same sequence as the server-exact Q3_Step005e9fd0.cpp (which uses unit-local MSVC layout stubs).
float World::step(float desiredInterval) {
	const unsigned updateArgument = gStepUpdateArgument;
	const bool skipBroadphase = gStepSkipBroadphase;
	gStepUpdateArgument = 0;
	gStepSkipBroadphase = false;
	inStepCode = true;
	double startTick = G3D::System::getTick();
	int steps = G3D::max(1, G3D::iRound(std::floor(desiredInterval * Constants::worldStepsPerSec())));
	int uiStep = worldStepId / Constants::worldStepsPerUiStep();
	if (ClumpStage* clump = getClumpStage()) clump->process();
	inStepCode = false;
	doBreakJoints();
	inStepCode = true;
	touch.fastClear();
	touchOther.fastClear();
	if (ClumpStage* clump = getClumpStage()) clump->stepUi(uiStep);
	getSimJobStage().notifyMovingPrimitives();
	_ZN3RBX5World12sub_005e9550Ei(this, (int)updateArgument);
	bool throttling = false;
	int unthrottled = 0;
	for (int i = 0; i < steps; ++i) {
		_ZN3RBX5World12sub_005e9bb0Ev(this);
		if (!skipBroadphase && contactManager)
			_ZN3RBX14ContactManager9stepWorldERKN3G3D5ArrayIPNS_9PrimitiveEEE(contactManager, &unknownB8);
		if (jointStage) jointStage->stepWorld(worldStepId, uiStep, throttling, skipBroadphase);
		unthrottled += !throttling;
		switch (environmentalThrottleMode) {
		case 0: throttling = G3D::System::getTick() - startTick > (i + 1) * Constants::worldDt(); break;
		case 2: throttling = i % 2 == 0; break;
		case 3: throttling = true; break;
		default: throttling = false;
		}
		++worldStepId;
	}
	inStepCode = false;
	throttlePercentage = (float)unthrottled / (float)steps;
	return Constants::worldDt() * steps;
}

} // namespace RBX

static float stepWithArgs(RBX::World* self, float desiredInterval, unsigned update, bool skip) {
	if (!self) return 0.0f;
	RBX::gStepUpdateArgument = update;
	RBX::gStepSkipBroadphase = skip;
	return self->step(desiredInterval);
}
extern "C" float _ZN3RBX5World4stepEfjb(RBX::World* self, float desiredInterval, unsigned update, bool skip) {
	return stepWithArgs(self, desiredInterval, update, skip);
}
extern "C" float _ZN3RBX5World4stepEfib(RBX::World* self, float desiredInterval, int update, bool skip) {
	return stepWithArgs(self, desiredInterval, (unsigned)update, skip);
}
