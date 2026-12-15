// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /fp:fast
// 2008-06 native RBX::Constants step-rate statics used on the Run path (Kernel::stepWorld / World::step), originals in RobloxOrig:
// uiStepsPerSec 006492c0 (mov eax,0x1e), kernelStepsPerWorldStep 006492d0 (mov eax,0x13), worldDt 00649300 (fld [0084afd8] = 1/240).
// kernelStepsPerUiStep is INFERRED = kernelStepsPerWorldStep * worldStepsPerUiStep = 19 * 8 = 152 (kernelDt = 1/4560, uiDt = 1/30).
// Standalone declaration like Q3_WorldStepsPerSec.cpp (the core Constants header keeps these commented out).
namespace RBX
{
	class Constants
	{
	public:
		static const int uiStepsPerSec();
		static const int kernelStepsPerWorldStep();
		static const int kernelStepsPerUiStep();
		static const float worldDt();
	};

	const int Constants::uiStepsPerSec() { return 30; }
	const int Constants::kernelStepsPerWorldStep() { return 19; }
	const int Constants::kernelStepsPerUiStep() { return 152; }
	const float Constants::worldDt() { return 1.0f / 240.0f; }

	// 0097ac54 (.bss, zero at load): World::step reads it to pick the throttle mode.
	int environmentalThrottleMode;
}
