// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// 2008-06 DataModel::step(float) 00578e50 (155 B, ret 4) and the sub-step it calls, 00578ca0 (428 B, ret 4, INFERRED name doStep).
#define RBX_PROFILING_MARK_NOINLINE // 2008 calls Mark::Mark 005c3f80 / ~Mark 005c42d0 out of line here
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ICameraOwner.h"
#include "util/Profiling.h"
#include "util/RunStateOwner.h"
#include <G3D/System.h>
#include "v8datamodel/JointsService.h"
#include "v8datamodel/MouseCommand.h"

extern "C" int __cdecl fn_00574fe0(void* self); // run mode 0..4
extern bool g_flag_00974e61;                    // INFERRED: debug global

struct Fn00578ca0Array
{ // INFERRED: G3D::Array<Vector4> copy; copy constructor is 00496ef0, destructor frees the data
	void* data;
	char rest[8];
	Fn00578ca0Array(const Fn00578ca0Array& src); // 00496ef0

	~Fn00578ca0Array() { G3D::System::alignedFree(data); }
};

struct Fn00578ca0State
{ // INFERRED: copy of the shared state (array + two flags), copy constructor inline in 00578ca0
	Fn00578ca0Array array;
	bool flagA;
	bool flagB;

	Fn00578ca0State(const Fn00578ca0State& s) : array(s.array), flagA(s.flagA), flagB(s.flagB) {}
};

extern "C" Fn00578ca0State* __cdecl fn_00577690(); // INFERRED: function-local static (00577690)

struct Fn00578ca0Collector
{
	void collect(Fn00578ca0State* out);
}; // 00578c20

struct Fn00578ca0WsStep
{
	double stepWith(float dt, Fn00578ca0State* s);
}; // 005a2580 (INFERRED signature)

struct Fn00578e50Backpack
{
	void onHeartbeat();
};

struct Fn00578ca0Run
{
	void stepped(float dt);
	void heartbeat(float dt);
}; // 005571b0 / 00557150 (INFERRED names)

namespace RBX
{
	void DataModel::step(float dt)
	{
		if (renderEnabled)
		{
			Profiling::Mark mark(*workspace->profileWorkspaceStep, true);
			doStep(dt);
			workspace->getCamera()->onHeartbeat();
			((Fn00578e50Backpack*)localBackpack.get())->onHeartbeat();
		}
	}

	void DataModel::doStep(float dt)
	{
		int mode = fn_00574fe0(this);
		bool simulate = false;
		switch (mode)
		{
		case 0:
		case 3:
		case 4:
			simulate = runService->getRunState() == RS_RUNNING;
			break;
		case 1:
		case 2:
			simulate = g_flag_00974e61;
			break;
		}
		Fn00578ca0State state(*fn_00577690());
		if (g_flag_00974e61)
			((Fn00578ca0Collector*)this)->collect(&state);
		if (simulate)
		{
			{
				Profiling::Mark mark(*workspace->profileWorkspaceStepInner, true);
				((Fn00578ca0WsStep*)workspace.get())->stepWith(dt, &state);
			}
			{
				Profiling::Mark mark(*workspace->profileRunServiceStepped, true);
				((Fn00578ca0Run*)runService.get())->stepped(dt);
			}
		}
		else
		{
			Profiling::Mark mark(*workspace->profileWorkspaceAssemble, true);
			workspace->update();
		}
		{
			Profiling::Mark mark(*workspace->profileRunServiceHeartbeat, true);
			((Fn00578ca0Run*)runService.get())->heartbeat(dt);
		}
	}
}

struct Fn0057a6c0Collector
{
	void collect(void* out);
}; // 00578c20 DataModel render-state collector

extern bool g_flag_00974e62;

struct Fn0057a6c0Array
{ // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd (G3D::Array<Vector4> + two flags)
	void* data;
	int size;
	int alloc;
	bool b0;
	bool b1;

	Fn0057a6c0Array()
	{
		size = 0;
		alloc = 0;
		data = 0;
		b0 = false;
		b1 = true;
	}

	~Fn0057a6c0Array() { G3D::System::alignedFree(data); }

	void consume(RBX::Adorn* a); // 00608890
};

namespace RBX
{
	void DataModel::renderPass3dAdorn(Adorn* adorn)
	{
		if (renderEnabled)
		{
			++drawId;
			if (adorn)
			{
				workspace->render3dAdorn(adorn);
				if (JointsService* joints = find<JointsService>())
					joints->render3dAdornItems(adorn);
				if (!forceArrowCursor)
					workspace->peekMouseCommand()->render3dAdorn(adorn);
				if (g_flag_00974e61 && g_flag_00974e62)
				{
					Fn0057a6c0Array arr;
					((Fn0057a6c0Collector*)this)->collect(&arr);
					arr.consume(adorn);
				}
			}
		}
	}
}
