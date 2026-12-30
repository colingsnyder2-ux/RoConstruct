// Visit.cpp
// Visit service upload URL and periodic HTTP ping.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Workspace.h"
#include "StandardVerbs.h"
#include "tool/ModelTools.h"
#include "v8world/SleepStage.h"
#include "v8datamodel/ToolsPart.h"
#include "tool/SurfaceTools.h"
#include "tool/BasicMouseTools.h"
#include "tool/FlatTool.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/GameSettings.h"
#include "tool/NullTool.h"
#include "tool/ResizeTool.h"
#include "tool/ShootTools.h"
#include <afxdisp.h>
#include "util/Http.h"
#include "v8datamodel/UserController.h"
#include "Network/Players.h"
#include "script/ScriptContext.h"
#include "v8datamodel/Flag.h"
#include "humanoid/Humanoid.h"
#include "v8xml/SerializerV2.h"
#include "tool/DecalTool.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/ServiceFind.h"
#include "v8tree/InstanceAncestry.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/DataModel.h"
#include "tool/AxisMoveTool.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/HistoryRecord.h"
#include "v8datamodel/Lighting.h"
#include "DHTMLWindowService.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/DebugSettings.h"
#include "RenderLib/RenderSpecData.h"
#include "util/Sound.h"
#include "CRenderSettings.h"
#include "GlobalSettingsValues.h"
#include <setupapi.h>
#include <G3D/RegistryUtil.h>
#include "util/FileSystem.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/ClickDetector.h"
#include "v8datamodel/Explosion.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"


namespace RBX
{
	char sVisit[] = "Visit";

	// INFERRED: security value 4 is pushed by the initializers 007f5ba0 / 007f5bd0 / 007f5c00; function.h names only 0 and
	// 1.
	static Reflection::BoundFuncDesc<Visit, void(std::string), 1> UploadUrlFunction(
	    &Visit::setUploadUrl, "SetUploadUrl", "url", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, std::string(void), 0> getUploadUrl(
	    &Visit::getUploadUrl, "GetUploadUrl", (Reflection::FunctionDescriptor::Security)4);
	static Reflection::BoundFuncDesc<Visit, void(std::string, int), 2> desc_setPing(
	    &Visit::setPing, "SetPing", "pingUrl", "interval", (Reflection::FunctionDescriptor::Security)4);

	namespace
	{
		// INFERRED: file-local mirror of the Http layout; the original inlines its constructor and destructor.
		struct PingHttp
		{
			std::string url;
			std::string extra;

			PingHttp(const std::string& u) : url(u), extra() {}
		};
	}

	// Fetches the URL, ignoring failures, sleeps for the interval and asks to run again.
	worker_thread::work_result Visit::ping(std::string url, int interval)
	{
		try
		{
			std::string message;
			PingHttp h(url);
			reinterpret_cast<Http*>(&h)->get(message);
		}
		catch (...)
		{
			// INFERRED: the 2008 handler is an empty catch(...) that resumes at 005c464b (no failure message)
		}

		boost::xtime xt;
		boost::xtime_get(&xt, boost::TIME_UTC);

		xt.sec += interval;

		boost::thread::sleep(xt);

		return worker_thread::more;
	}

	// Template members the shared headers only declare.

	Visit::Visit() : uploadUrl("NoVisit")
	{
		setName("Visit");
	}

	Visit::~Visit() {}

	// Starts the ping thread for the URL, or stops it when the URL is empty.
	void Visit::setPing(std::string url, int interval)
	{
		if (url != "")
		{
			pingThread.reset(new worker_thread(boost::bind(&Visit::ping, url, interval), "rbx_visit"));
		}
		else
		{
			pingThread.reset();
		}
	}
}
