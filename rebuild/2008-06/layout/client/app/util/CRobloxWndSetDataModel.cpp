// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRobloxView.h"
#include "CWorkspace.h"
#include "CRenderSettings.h"
#include "util/DxUserInput.h"
#include "GLG3D/GWindow.h"
#include "GLG3D/RenderDevice.h"
#include "RenderLib/ViewBase2008.h"
#include "RbxGraphics/Adorn2008.h"
#include "util/Profiling.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/Stats.h"

// INFERRED: callees whose real declarations are not recovered, as plain thiscall shims at the addresses given.
struct SharedPtrResetShim
{
	void reset();
};

struct StatsItemShim
{
	void setProfiler(void* profiler);
}; // 005ca240 (Stats::Item, argument source_98)

struct ViewStatsShim
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual RBX::Instance* getStatsItem();
}; // slot 7 (+0x1c)

boost::shared_ptr<RBX::RunService> sub_00618a40(RBX::RunService* raw);
boost::shared_ptr<RBX::Instance> sub_0045f730(RBX::Instance* raw);

// INFERRED: the target stores the hardware device directly (mov [eax+0x130], x) in both places, so the setter is inline here.
inline void RBX::ControllerService::setHardwareDevice(RBX::UserInputBase* device)
{
	hardwareDevice = device;
}
