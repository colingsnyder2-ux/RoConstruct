// Stats.cpp
// Stats service, StatsItem, and ProfilingItem performance counters.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DebrisService.h"
#include "v8datamodel/TimerService.h"
#include "v8tree/ServiceFind.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/GeometryService.h"
#include "v8datamodel/Workspace.h"
#include "v8world/ContactManager.h"
#include "v8datamodel/Filters.h"
#include "v8datamodel/PhysicsService.h"
#include "util/Log.h"
#include "GlobalSettingsValues.h"
#include "v8datamodel/ForceField.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/Message.h"
#include "Network/Players.h"
#include "gui/GuiBuilder.h"
#include <boost/algorithm/string/trim.hpp>
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/Sparkles.h"
#include "tool/Dragger.h"
#include "tool/MegaDragger.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Decal.h"
#include "StandardVerbs.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Selection.h"
#include "util/Sound.h"
#include "CameraCommands.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/Rocket.h"
#include "v8kernel/Kernel.h"
#include "v8datamodel/JointsService.h"
#include "v8tree/InstanceAncestry.h"


namespace RBX
{
	namespace Stats
	{
		// Creates a named child item.
		Item* Item::createChildItem(const char* name)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
			item->setName(name);
			item->setParent(this);
			return item.get();
		}
	}
}

extern const char sProfilingItem[];

class ProfilingItem : public RBX::DescribedNonCreatable<ProfilingItem, RBX::Stats::Item, sProfilingItem>
{
	const RBX::Profiling::Profiler& profiler; // +0x158

public:
	ProfilingItem(const RBX::Profiling::Profiler& profiler)
	    : profiler(profiler)
	{
	}

	// Returns total time, sample span and frame count over a profiler window.
	RBX::Reflection::Tuple getTimes(double window)
	{
		RBX::Profiling::Bucket data = profiler.getData(window);
		RBX::Reflection::Tuple result(3);
		result.values[0] = data.getTotalTime();
		double span = data.sampleTimeSpan;
		result.values[1] = span;
		result.values[2] = data.frames;
		return result;
	}

protected:
	virtual void update();
};

const char sProfilingItem[] = "ProfilingItem";

namespace RBX
{
	namespace Stats
	{
		char sStatsItem[] = "StatsItem";
		char sStats[] = "Stats";

		static Reflection::BoundFuncDesc<Item, std::string(), 0> func_GetValueString(
		    &Item::getStringValue2, "GetValueString", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<Item, double(), 0> func_GetValue(
		    &Item::getValue, "GetValue", Reflection::FunctionDescriptor::AnyCaller);
		static Reflection::BoundFuncDesc<ProfilingItem, Reflection::Tuple(double), 1> func_GetTimes(
		    &ProfilingItem::getTimes, "GetTimes", "window", 0.0, Reflection::FunctionDescriptor::AnyCaller);

		double Item::getValue()
		{
			update();
			return val;
		}

		std::string Item::getStringValue2()
		{
			update();
			return sValue;
		}

		void Item::formatMem(size_t bytes)
		{
			setValue(bytes, Log::formatMem(bytes));
		}

		// Sets the value with printf-style display text.
		void __cdecl Item::formatValue(double value, const char* format, ...)
		{
			va_list args;
			va_start(args, format);
			setValue(value, G3D::vformat(format, args));
			va_end(args);
		}

		template<>
		void Item::formatValue<double>(const double& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<float>(const float& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<int>(const int& value)
		{
			formatValue(value, "%d", value);
		}

		template<>
		void Item::formatValue<unsigned int>(const unsigned int& value)
		{
			formatValue(value, "%d", value);
		}

		template<>
		void Item::formatValue<bool>(const bool& value)
		{
			sValue = value ? "true" : "false";
			val = value ? 1 : 0;
		}

		bool Item::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		// Creates a child item bound to a memory size.
		Item* Item::createBoundMemChildItem(const char* name, const size_t& value)
		{
			boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedMemItem>(&value);
			item->setName(name);
			item->setParent(this);
			return item.get();
		}

		// Creates a child item bound to a profiler.
		Item* Item::createBoundChildItem(const Profiling::Profiler& profiler)
		{
			boost::shared_ptr<Item> item =
			    Creatable<Instance>::create<ProfilingItem, const Profiling::Profiler&>(profiler);
			item->setName(profiler.name.c_str());
			item->setParent(this);
			return item.get();
		}

		TypedMemItem::TypedMemItem(const size_t* value) : TypedStatsItem<size_t>(value) {}

		void TypedMemItem::update()
		{
			formatMem(func());
		}

		StatsService::StatsService() : DescribedNonCreatable<StatsService, Instance, sStats>("Stats") {}

		bool StatsService::askAddChild(const Instance* instance) const
		{
			return dynamic_cast<const Item*>(instance) != NULL;
		}

		XmlElement* StatsService::write()
		{
			return NULL;
		}
	}

	// INFERRED: process-wide profiling window, double at 0094f640 (.data, initial 3.0); no header declares it (the same
}

// Refreshes the item's value and text from the profiler.
void ProfilingItem::update()
{
	RBX::Profiling::Bucket data = profiler.getData(RBX::profilerWindow);
	if (data.sampleTimeSpan > 0)
	{
		val = data.wallTimeSpan / data.sampleTimeSpan;
		__declspec(align(64)) char buffer[256]; // INFERRED: size; the frame keeps it 64-byte aligned
		if (dynamic_cast<const RBX::Profiling::CountProfiler*>(&profiler))
			sprintf(buffer, "%.3g/s", val);
		else if (data.frames > 0)
		{
			std::string frameTime = RBX::Log::formatTime(data.getFrameTime());
			sprintf(buffer, "%s, %.3gfps (%.3g%%)", frameTime.c_str(), data.getNominalFPS(), 100 * val);
		}
		else
			sprintf(buffer, "%.3g%%", 100 * val);
		sValue = buffer;
	}
	else
	{
		val = 0;
		sValue = "?";
	}
}

namespace RBX
{
	template boost::shared_ptr<Stats::Item> Creatable<Instance>::create<Stats::Item, const char*>(const char*);

	namespace Stats
	{
		template Item* Item::createBoundChildItem<unsigned int>(const char*, const unsigned int&);
	}

}
