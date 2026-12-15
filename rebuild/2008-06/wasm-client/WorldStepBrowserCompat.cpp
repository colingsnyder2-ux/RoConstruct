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

// BROWSER DEVIATION (experimental solvers): physics-mode selection. rc_physics_mode
// (solver_mode.cpp) is always linked and defaults to 0 (2008 kernel); only
// experimental-solvers builds export rc_set_physics_mode, so on the standard
// build the mode can never leave 0. rc_world2008_jolt_tick exists only in
// experimental-solvers builds (world2008_snapshot.cpp) and is weak-declared:
// it is called only when the mode is 2, which the standard build cannot reach.
extern "C" uint32_t rc_physics_mode();
extern "C" int rc_world2008_jolt_tick(uintptr_t world, float dt) __attribute__((weak));

// World::step(float, unsigned, bool) 005e9fd0; v8world/World.h declares only step(float), so the two extra arguments
// reach the body through these (set by the mangled-name entry points below, reset after each call).
static unsigned gStepUpdateArgument = 0;
static bool gStepSkipBroadphase = false;

// BROWSER DEVIATION (gameplay stability): cap absurd accumulated kernel
// impulses before the solver consumes them. Explosion::doBlast 00629d60 adds
// one impulse PER WELDED PRIMITIVE into the shared assembly root's SimBody
// (accumulateImpulse 00629bb0), so a 100-part welded building gets ~100x the
// intended velocity: measured 28,000 studs/s parts after one blast, which
// instantly kill any character they touch. The same recovery headers the
// kernel uses document the offsets: Primitive body +0xa0 (PartInstance
// +0x2c8 = embedded Primitive +0x228, body +0xa0), Body root +0x10,
// SimBody +0x2c, massRecip +0x7c, impulse +0x9c, rotImpulse +0xa8
// (v8kernel/Body2008.h). Impulses are only accumulated by explosions/tools;
// contacts and gravity never touch them, so normal motion is unaffected.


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
	static World* shadow_pending_world = nullptr;
	static uint32_t shadow_pending_mode = 0;
	static bool shadow_pending = false;
	const uint32_t mode = rc_physics_mode();
	const bool paired_shadow = mode == 2 || mode == 3;
	if (!paired_shadow || shadow_pending_world != this || shadow_pending_mode != mode) {
		shadow_pending_world = paired_shadow ? this : nullptr;
		shadow_pending_mode = paired_shadow ? mode : 0;
		shadow_pending = false;
	}
	if ((rc_physics_mode() == 1 || rc_physics_mode() >= 2) && rc_world2008_jolt_tick) {   // 1 = 2016 PGS, 2 = Jolt, 3 = Bullet (shadow-tick modes)
		// Jolt mode (experimental): the shadow simulation owns the substeps
		// and writes poses back each tick; the 2008 kernel/contact-manager
		// loop below is skipped. The prelude above (clump graph processing,
		// break joints, UI joint stepping) still ran, so script-created
		// parts/joints appear in the tick's topology signature. If the tick
		// cannot build a shadow (unsupported topology), fall through to the
		// 2008 kernel loop instead of freezing the world.
		bool jolt_ok = true;
		int done = 0;
		// Jolt and Bullet integrate at 120 Hz. Pair two 2008 substeps so
		// elapsed simulation time is preserved while large worlds require
		// half as many expensive collision/constraint passes. Keep the
		// remainder across frames, but never across worlds or mode changes.
		for (int i = 0; i < steps; ++i) {
			if (paired_shadow && !shadow_pending) {
				shadow_pending = true;
				++worldStepId;
				++done;
				continue;
			}
			if (rc_world2008_jolt_tick(reinterpret_cast<uintptr_t>(this), Constants::worldDt() * (paired_shadow ? 2.0f : 1.0f)) < 0) { shadow_pending = false; jolt_ok = false; break; }
			shadow_pending = false;
			++worldStepId;
			++done;
			// Throttle parity with the kernel loop below: shadow ticks on
			// huge worlds (Bullet/PGS) can cost tens of ms per substep;
			// stop after the frame budget instead of spiraling into
			// slow-motion debt. Remaining time carries to the next frame.
			if (environmentalThrottleMode == 0 && desiredInterval > 0.0f &&
			    G3D::System::getTick() - startTick > desiredInterval) break;
		}
		if (jolt_ok) {
			inStepCode = false;
			throttlePercentage = 1.0f;
			return Constants::worldDt() * done;
		}
	}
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
