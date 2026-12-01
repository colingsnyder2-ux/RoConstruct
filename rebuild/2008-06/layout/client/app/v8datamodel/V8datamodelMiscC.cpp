// 2008-06 native rows of the Creatable / FactoryProduct template instances for the Feature.cpp classes (Hole,
// MotorFeature, VelocityMotor) that the StandardVerbs / command verbs translation unit (0057d250..005831ff) emits at
// the start of the application range 00580000..00584000, inactive. Verified by tests/record_native_app_unit580.py.
// Every header is a committed native header, read-only here.
//
// The rows (COMDAT run of the verbs unit, link order):
//   * FactoryProduct<MotorFeature, Feature, sMotorFeature>::Creator::create() const 00580040 (175 B; calls
//     Creatable<Instance>::create<MotorFeature> 0057ffc0);
//   * shared_ptr<Hole>(Hole*, Creatable<Instance>::Deleter) 00580180 (171 B; calls the shared_count instance 005800f0,
//     counted by creatable-shared-count), Creatable<Instance>::create<Hole>() 00580230 (120 B: new 0x150 =
//     sizeof(Hole), Hole() 0060c840) and FactoryProduct<Hole, Feature, sHole>::Creator::create() const 005802b0;
//   * shared_ptr<VelocityMotor>(VelocityMotor*, Deleter) 005803f0 (shared_count instance 00580360), create<VelocityMotor>
//     005804a0 (new 0x170 = sizeof(VelocityMotor), VelocityMotor() 0060bbb0) and the VelocityMotor Creator 00580520.
// v8datamodel/Feature.h declares the const char class-name arrays the RTTI names (3QBDB). The Creator::create
// definition is the one native-classes/AppUnit578_2008Creators.cpp uses for the declaration in util/Object.h.
#include "v8datamodel/Feature.h"
#include "util/Object.h"

namespace RBX
{
	// util/Object.h declares Creator::create() only; this is the definition every Creator vtable slot 0 reaches.
	template<typename Class, typename DerivedClass, const char* ClassName>
	boost::shared_ptr<Object> FactoryProduct<Class, DerivedClass, ClassName>::Creator::create() const
	{
		return Creatable<Instance>::create<Class>();
	}
}

template boost::shared_ptr<RBX::Hole> RBX::Creatable<RBX::Instance>::create<RBX::Hole>();
template boost::shared_ptr<RBX::VelocityMotor> RBX::Creatable<RBX::Instance>::create<RBX::VelocityMotor>();

template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::MotorFeature, RBX::Feature, RBX::sMotorFeature>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::Hole, RBX::Feature, RBX::sHole>::Creator::create() const;
template boost::shared_ptr<RBX::Object> RBX::FactoryProduct<RBX::VelocityMotor, RBX::JointInstance, RBX::sVelocityMotor>::Creator::create() const;

#include "v8datamodel/DataModel.h"

namespace RBX {
extern template boost::shared_ptr<DataModel> Creatable<Instance>::create<DataModel>();

boost::shared_ptr<DataModel> DataModel::createDataModel(bool start) {
    boost::shared_ptr<DataModel> result = Creatable<Instance>::create<DataModel>();
    Lock lock(result);
    result->initializeContents(start);
    result->renderEnabled = true;
    return result;
}
}

#include "util/RunStateOwner.h"

double RBX::DataModel::getDutyCycle() const { return runService->dutyCycle(); }

// 2008-06 native DataModel::onChildAdded 00575750 and DataModel::onEvent(RunService, RunTransition) 00575840 (inactive).
// Same logic as the 2007 donor DataModel.cpp:82/96 (read for evidence): a NetworkClient child locks play mode and nulls the
// workspace mouse command; run-state transitions drive the workspace (RS_RUNNING -> start, RS_PAUSED -> stop, back to
// RS_NORMAL from running -> reset). The 2008 onEvent first tests the flag at +0x259 (renderEnabled) and has no TimeState.
#include "v8datamodel/Workspace.h"

namespace RBX
{
	void DataModel::onChildAdded(Instance* child)
	{
		ServiceProvider::onChildAdded(child);

		if (child->getClassName() == "NetworkClient")
		{
			Verb* lockPlayMode = getVerb("LockPlayMode");
			if (lockPlayMode)
				lockPlayMode->doIt(NULL);

			workspace->setNullMouseCommand();
		}
	}

	void DataModel::onEvent(const RunService* source, RunTransition event)
	{
		if (!renderEnabled)
			return;

		switch (event.newState)
		{
		case RS_NORMAL:
			if (event.oldState == RS_RUNNING)
				workspace->reset();
			break;
		case RS_RUNNING:
			workspace->start();
			break;
		case RS_PAUSED:
			workspace->stop();
			break;
		}
	}
}

// GuiBuilder is the native 2008-06 one (GuiHud2008/GuiBuilder2008.h: 8-byte dataModel/workspace, buildGui 00605c20),
// not the donor v8datamodel/GuiBuilder.h. 005756e0 reads DataModel::workspace at +0x204 and passes it with `this`.
// BLOCKED (core header): native-headers/v8datamodel/DataModel.h does not declare `void buildGui(Adorn*)`
// (?buildGui@DataModel@RBX@@QAEXPAVAdorn@2@@Z, identity registry 005756e0), so this unit fails with C2039 until
// the owner adds it. With that one declaration (plus `class Adorn;`) in a test overlay this body compiled
// byte-exact (prove.py, inactive_exact, 31 bytes).
#include "GuiHud2008/GuiBuilder2008.h"

namespace RBX {
// 005756e0
void DataModel::buildGui(Adorn* adorn)
{
    GuiBuilder builder;
    builder.buildGui(adorn, this, workspace.get());
}
}

// 2008-06 RBX::DataModel::getMutex() const (00464710). The static DataModel::getMutex(Instance*) 00464750
// (Inferred_00464750.cpp) calls it out of line after the DataModel dynamic_cast (call at 0046479b), so it is a separate
// out-of-line member and not inlined there.

namespace RBX
{
	// 00464710 (registry placeholder func_00464710): copies the shared_ptr<recursive_mutex> member (+0x25c / count
	// +0x260, lock xadd) into the return slot; ret 4.
	boost::shared_ptr<boost::recursive_mutex> DataModel::getMutex() const
	{
		return mutex;
	}
}

#include "v8tree/PropertyChanged.h"

namespace RBX {
void DataModel::onChildChanged(Instance* instance, const PropertyChanged& event)
{
    Instance::onChildChanged(instance, event);
    setDirty(true);
    Instance::event_itemChanged.fire(this, shared_from(instance), &event.getProperty().getDescriptor());
}
}

// DataModel vtable 008303cc slots 5 / 6 (vtable-slot-base over ??_7ServiceProvider slots 5 / 6, onDescendentAdded
// 005726a0 / onDescendentRemoving 005726c0): each calls the ServiceProvider override, then setDirty(true) through the
// IDataState subobject at +0x1f0 (virtual slot 0, tail call). Both overrides are now declared in the core headers
// v8tree/Service.h (ServiceProvider) and v8datamodel/DataModel.h (DataModel), so the former
// DATAMODEL_HEADER_DECLARES_DESCENDENT_HOOKS guard is dropped.
namespace RBX {
// 0057b040
void DataModel::onDescendentAdded(Instance* instance)
{
    ServiceProvider::onDescendentAdded(instance);
    setDirty(true);
}

// 0057b070
void DataModel::onDescendentRemoving(const boost::shared_ptr<Instance>& instance)
{
    ServiceProvider::onDescendentRemoving(instance);
    setDirty(true);
}
}

double RBX::DataModel::getGameTime() const { return runService->gameTime(); }
double RBX::DataModel::getFrameRate() const { return runService->frameRate(); }

// 2008-06 native RBX::DebugSettings (inactive): the "Throttle" / "Profiling" accessors and setShowWorldCoordinateFrames
// of the original DebugSettings unit (getters 00563170..005631a0, setters 005639f0 / 00563a20 / 00565cb0..00565d10).
// The rest of the class is native-classes/DebugSettings.cpp and DebugSettingsCoordinateGetters.cpp (read-only); flags
// follow AppUnit560DebugProfile.cpp without /fp:fast. Evidence for the class in native-headers/v8datamodel/DebugSettings.h.
//   The setters for the bool properties are `if (value != global) { global = value; raisePropertyChanged(prop); }`
//   (the tail-jump to Instance::raisePropertyChanged 0040db00 pushes the descriptor), exactly like the sibling
//   setShowModelCoordinateFrames 00565c80. The double setters clamp at 0.001 (.rdata 00827988) and fire no event.
#include "v8datamodel/DebugSettings.h"
#include <algorithm>

namespace RBX
{
	// Defined in native-classes/DebugSettings.cpp (dynamic initializers 007f2c30..007f3200).
	// Proposal: drop `static` there so this unit can link to them.
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords;      // 009746a8
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle;        // 009746fc
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics;   // 009745f8

	// INFERRED: process-wide settings read by these accessors; no header declares them and their owners are unnamed.
	//   distributedPhysics: bool at 00974e61, also read by func_00578ca0 / func_0057a6c0 (world stepping).
	//   throttleAt30Fps:    bool at 00946790 (.data, initial 1), read by the RunService step 00555190.
	//   profilerWindow:     double at 0094f640 (.data, initial 3.0), read by func_005a02e0 / func_005c9fe0.
	//   profilerBucketTimeSpan: double at 0094f638 (.data, initial 0.01), read by Profiling::Profiler::Profiler 005c4340.
	extern bool distributedPhysics;
	extern bool throttleAt30Fps;
	extern double profilerWindow;
	extern double profilerBucketTimeSpan;

	// 00563170
	double DebugSettings::getProfilerWindow() const
	{
		return profilerWindow;
	}

	// 00563180
	double DebugSettings::getProfilerBucketTimeSpan() const
	{
		return profilerBucketTimeSpan;
	}

	// 00563190
	bool DebugSettings::getDistributedPhysics() const
	{
		return distributedPhysics;
	}

	// 005631a0
	bool DebugSettings::get30FpsThrottle() const
	{
		return throttleAt30Fps;
	}

	// 005639f0
	void DebugSettings::setProfilerWindow(double value)
	{
		profilerWindow = std::max(value, 0.001);
	}

	// 00563a20
	void DebugSettings::setProfilerBucketTimeSpan(double value)
	{
		profilerBucketTimeSpan = std::max(value, 0.001);
	}

	// 00565cb0
	void DebugSettings::setShowWorldCoordinateFrames(bool value)
	{
		if (value != Workspace::showWorldCoord)
		{
			Workspace::showWorldCoord = value;
			raisePropertyChanged(prop_ShowWorldCoords);
		}
	}

	// 00565ce0
	void DebugSettings::setDistributedPhysics(bool value)
	{
		if (value != distributedPhysics)
		{
			distributedPhysics = value;
			raisePropertyChanged(prop_DistributedPhysics);
		}
	}

	// 00565d10
	void DebugSettings::set30FpsThrottle(bool value)
	{
		if (value != throttleAt30Fps)
		{
			throttleAt30Fps = value;
			raisePropertyChanged(prop_30FpsThrottle);
		}
	}
}
