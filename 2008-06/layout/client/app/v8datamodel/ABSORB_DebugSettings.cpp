// 2008-06 native RBX::DebugSettings (inactive): the "Throttle" / "Profiling" accessors and setShowWorldCoordinateFrames
// of the original DebugSettings unit (getters 00563170..005631a0, setters 005639f0 / 00563a20 / 00565cb0..00565d10).
// The rest of the class is native-classes/DebugSettings.cpp and DebugSettingsCoordinateGetters.cpp (read-only); flags
// follow AppUnit560DebugProfile.cpp without /fp:fast. Evidence for the class in native-headers/v8datamodel/DebugSettings.h.
//   The setters for the bool properties are `if (value != global) { global = value; raisePropertyChanged(prop); }`
//   (the tail-jump to Instance::raisePropertyChanged 0040db00 pushes the descriptor), exactly like the sibling
//   setShowModelCoordinateFrames 00565c80. The double setters clamp at 0.001 (.rdata 00827988) and fire no event.
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Workspace.h"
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

// 2008-06 native RBX::DebugSettings (inactive); evidence in native-headers/v8datamodel/DebugSettings.h.
// Verified by tests/record_native_settings_items.py (unit profile: document-swap flags). Bodies that need World::EThrottle
// stay guarded by NATIVE_DEBUGSETTINGS_PENDING and are checked only against a generated header copy (pending-build-only,
// not counted). Remaining blocker: native v8world/World2008.h now declares EThrottle / environmentalThrottle, but this
// unit needs PartInstance::showAnchoredParts etc. and v8datamodel/PartInstance.h includes the donor v8world/World.h
// (class RBX::World redefinition, C2011, when World2008.h is also included); PartInstance.h only needs `class World;`.
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h" // showModelCoord for setShowModelCoordinateFrames (same include as DebugSettingsCoordinateGetters.cpp)
#include "reflection/enumconverter.h"
#include <G3D/format.h>
#include <stdexcept>

#include "AppUnit500/RenderSpecData.h"

namespace RBX
{
	const char sDebugSettings[] = "DebugSettings"; // 0082dfb8

	// Template members the shared headers only declare (same definitions as native-classes/NetworkSettings.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>* GlobalSettingsItem<Class, ClassName>::sing = NULL; // 0096c318

	// 005655b0: the 2008 item names itself after its class and refuses a second instance.
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
	{
		setName(ClassName);
		if (sing)
			throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
		sing = this;
	}

	// 005640a0 (deleting 00565bd0).
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

	// dedup: RBX::Reflection::EnumDesc<enum RBX::DebugSettings::ErrorReporting>::EnumDesc<enum RBX::DebugSettings::ErrorReporting> defined in client_app_v8datamodel_DebugSettings.cpp.obj







#ifdef NATIVE_DEBUGSETTINGS_PENDING
	// dedup: RBX::Reflection::EnumDesc<enum RBX::World::EThrottle>::EnumDesc<enum RBX::World::EThrottle> defined in client_app_v8datamodel_DebugSettings.cpp.obj







#endif

	// dedup: RBX::Reflection::EnumDesc<enum RBX::Debugable::AssertAction>::EnumDesc<enum RBX::Debugable::AssertAction> defined in client_app_v8datamodel_DebugSettings.cpp.obj






	// Dynamic initializers 007f2c30..007f3200, in this order (Functionality 5 = STANDARD, 4 = STREAMING).
	static Reflection::PropDescriptor<DebugSettings, float> prop_ShaderModel("ShaderModel", "Profile", &DebugSettings::shaderModel, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_VideoMemory("VideoMemory", "Profile", &DebugSettings::videoMemory, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuSpeed("CpuSpeed", "Profile", &DebugSettings::cpuSpeed, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuCount("CpuCount", "Profile", &DebugSettings::cpuCount, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_OsPlatformId("OsPlatformId", "Profile", &DebugSettings::osPlatformId, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsVer("OsVer", "Profile", &DebugSettings::osVer, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_SystemProductName("SystemProductName", "Profile", &DebugSettings::systemProductName, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GlVendor("GlVendor", "Profile", &DebugSettings::glVendor, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GfxCard("GfxCard", "Profile", &DebugSettings::gfxcard, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_CPU("CPU", "Profile", &DebugSettings::cpu, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_RAM("RAM", "Profile", &DebugSettings::ram, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_Resolution("Resolution", "Profile", &DebugSettings::resolution, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundWarnings("SoundWarnings", "Errors", &DebugSettings::soundWarnings, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_StackTracingEnabled("stackTracingEnabled", "Scripts", &DebugSettings::stackTracingEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_IoEnabled("ioEnabled", "Scripts", &DebugSettings::ioEnabled, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowAnchors("ShowAnchors", "Display", &DebugSettings::getShowAnchoredParts, &DebugSettings::setShowAnchoredParts, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowPartCoords("ShowPartCoords", "Display", &DebugSettings::getShowPartCoordinateFrames, &DebugSettings::setShowPartCoordinateFrames, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowUnalignedParts("ShowUnalignedParts", "Display", &DebugSettings::getShowUnalignedParts, &DebugSettings::setShowUnalignedParts, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowModelCoords("ShowModelCoords", "Display", &DebugSettings::getShowModelCoordinateFrames, &DebugSettings::setShowModelCoordinateFrames, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords("ShowWorldCoords", "Display", &DebugSettings::getShowWorldCoordinateFrames, &DebugSettings::setShowWorldCoordinateFrames, Reflection::PropertyDescriptor::STANDARD);
#ifdef NATIVE_DEBUGSETTINGS_PENDING
	static Reflection::EnumPropDescriptor<DebugSettings, World::EThrottle> prop_PhysicsEnviromentalThrottle("PhysicsEnviromentalThrottle", "Throttle", &DebugSettings::getEnvironmentalThrottle, &DebugSettings::setEnvironmentalThrottle, Reflection::PropertyDescriptor::STANDARD);
#endif
	Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle("30FpsThrottle", "Throttle", &DebugSettings::get30FpsThrottle, &DebugSettings::set30FpsThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics("DistributedPhysics", "Throttle", &DebugSettings::getDistributedPhysics, &DebugSettings::setDistributedPhysics, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerWindow("ProfilerWindow", "Profiling", &DebugSettings::getProfilerWindow, &DebugSettings::setProfilerWindow, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerBucketTimeSpan("ProfilerBucketTimeSpan", "Profiling", &DebugSettings::getProfilerBucketTimeSpan, &DebugSettings::setProfilerBucketTimeSpan, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ValidatingDebug("ValidatingDebug", "Errors", &DebugSettings::getValidatingDebug, &DebugSettings::setValidatingDebug, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, Debugable::AssertAction> prop_AssertAction("AssertAction", "Errors", &DebugSettings::getAssertAction, &DebugSettings::setAssertAction, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, DebugSettings::ErrorReporting> prop_ErrorReporting("errorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting, Reflection::PropertyDescriptor::STANDARD);

	// dedup: RBX::DebugSettings::DebugSettings defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// dedup: RBX::DebugSettings::getValidatingDebug defined in client_app_v8datamodel_DebugSettings.cpp.obj




	// dedup: RBX::DebugSettings::getAssertAction defined in client_app_v8datamodel_DebugSettings.cpp.obj




	// dedup: RBX::DebugSettings::getShowAnchoredParts defined in client_app_v8datamodel_DebugSettings.cpp.obj




	// dedup: RBX::DebugSettings::getShowUnalignedParts defined in client_app_v8datamodel_DebugSettings.cpp.obj




	// dedup: RBX::DebugSettings::getShowPartCoordinateFrames defined in client_app_v8datamodel_DebugSettings.cpp.obj




#ifdef NATIVE_DEBUGSETTINGS_PENDING
	// dedup: RBX::DebugSettings::getShowModelCoordinateFrames defined in client_app_v8datamodel_DebugSettings.cpp.obj



#endif

	// dedup: RBX::DebugSettings::setShowAnchoredParts defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// dedup: RBX::DebugSettings::setShowUnalignedParts defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// dedup: RBX::DebugSettings::setShowPartCoordinateFrames defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// dedup: RBX::DebugSettings::setShowModelCoordinateFrames defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// dedup: RBX::DebugSettings::setValidatingDebug defined in client_app_v8datamodel_DebugSettings.cpp.obj








	// 00565da0. Not counted exact: identity-registry also names 00565d40 and 00448ed0 setAssertAction (library-replay
	// evidence); by source order and its int global 0x97ac54 / prop 0x9744f4, 00565d40 is setEnvironmentalThrottle (proposal).
	// dedup: RBX::DebugSettings::setAssertAction defined in client_app_v8datamodel_DebugSettings.cpp.obj








#ifdef NATIVE_DEBUGSETTINGS_PENDING
	// dedup: RBX::DebugSettings::getEnvironmentalThrottle defined in client_app_v8datamodel_DebugSettings.cpp.obj




	// dedup: RBX::DebugSettings::setEnvironmentalThrottle defined in client_app_v8datamodel_DebugSettings.cpp.obj







#endif

	// dedup: RBX::DebugSettings::setErrorReporting defined in client_app_v8datamodel_DebugSettings.cpp.obj







}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::DebugSettings::ErrorReporting>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Debugable::AssertAction>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::DebugSettings::ErrorReporting> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,enum RBX::Debugable::AssertAction> > >;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::DebugSettings::ErrorReporting,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::DebugSettings::ErrorReporting> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum RBX::Debugable::AssertAction,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Debugable::AssertAction> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::DebugSettings::ErrorReporting,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::DebugSettings::ErrorReporting> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum RBX::Debugable::AssertAction,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Debugable::AssertAction> >,0> >;
template class std::_Vector_const_iterator<enum RBX::DebugSettings::ErrorReporting,std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Vector_const_iterator<enum RBX::Debugable::AssertAction,std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::_Vector_iterator<enum RBX::DebugSettings::ErrorReporting,std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Vector_iterator<enum RBX::Debugable::AssertAction,std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::DebugSettings::ErrorReporting,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::DebugSettings::ErrorReporting> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,enum RBX::Debugable::AssertAction,std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,enum RBX::Debugable::AssertAction> >,0> >::_Node *>;
template class std::allocator<std::pair<RBX::Name const * const,enum RBX::DebugSettings::ErrorReporting> >;
template class std::allocator<std::pair<RBX::Name const * const,enum RBX::Debugable::AssertAction> >;
template class std::vector<enum RBX::DebugSettings::ErrorReporting,std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::vector<enum RBX::Debugable::AssertAction,std::allocator<enum RBX::Debugable::AssertAction> >;

// Name registrations emitted by this unit (bytes and sX relocation identity proven against the 2008-06 client).
template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();

namespace RBX {
// dedup: RBX::DebugSettings::shaderModel defined in client_app_v8datamodel_DebugSettings.cpp.obj



}

namespace RBX {
// dedup: RBX::DebugSettings::ram defined in client_app_v8datamodel_DebugSettings.cpp.obj



}

namespace RBX {
// dedup: RBX::DebugSettings::cpuSpeed defined in client_app_v8datamodel_DebugSettings.cpp.obj



}

namespace RBX {
// dedup: RBX::DebugSettings::cpuCount defined in client_app_v8datamodel_DebugSettings.cpp.obj



}

namespace RBX {
// dedup: RBX::DebugSettings::videoMemory defined in client_app_v8datamodel_DebugSettings.cpp.obj



}

// 00565ac0: 2008 RBX::DebugSettings ctor. Base GlobalSettingsItem ctor (005655b0) runs first,
// then vtables are set, then the members, then setName("Diagnostics") (0055af90).
#include <string>

namespace RBX
{
	DebugSettings::DebugSettings()
		: stackTracingEnabled(true), ioEnabled(false), soundWarnings(false), errorReporting(Prompt) // +0x130/+0x131/+0x133/+0x134
	{
		setName("Diagnostics");
	}
}

#include <G3D/RegistryUtil.h>
#include <windows.h>
#include <setupapi.h>
#include <cstring>

namespace RBX {
std::string DebugSettings::gfxcard() const     // 005634b0
	{
		DISPLAY_DEVICEA display;
		memset(&display, 0, sizeof(display));
		display.cb = sizeof(display);
		EnumDisplayDevicesA(NULL, 0, &display, 0);
		SP_CLASSIMAGELIST_DATA images;
		memset(&images, 0, sizeof(images));
		SetupDiDestroyClassImageList(&images);
		images = SP_CLASSIMAGELIST_DATA();
		images.cbSize = sizeof(images);
		SetupDiGetClassImageList(&images);
		SP_DEVINFO_DATA device = {0};
		char name[64] = {0};
		HDEVINFO devices = SetupDiGetClassDevsA(NULL, NULL, NULL, DIGCF_PROFILE | DIGCF_ALLCLASSES | DIGCF_PRESENT);
		if (devices == INVALID_HANDLE_VALUE)
			return "";
		short index = 0;
		device.cbSize = sizeof(device);
		while (SetupDiEnumDeviceInfo(devices, index, &device))
		{
			char className[MAX_PATH] = "";
			int imageIndex = 0;
			DWORD required;
			if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_CLASS, NULL, reinterpret_cast<PBYTE>(className), MAX_PATH - 1, NULL)
				&& SetupDiGetClassImageIndex(&images, &device.ClassGuid, &imageIndex)
				&& SetupDiGetClassDescriptionA(&device.ClassGuid, className, MAX_PATH, &required))
			{
				if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_FRIENDLYNAME, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
				else if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_DEVICEDESC, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
			}
			++index;
		}
		std::string driverKey("unknown");
		char driver[64] = {0};
		device.cbSize = sizeof(device);
		if (SetupDiGetDeviceRegistryPropertyA(devices, &device, SPDRP_DRIVER, NULL, reinterpret_cast<PBYTE>(driver), 63, NULL))
			driverKey = driver;
		std::string version("?");
		G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driverKey + "\\DriverVersion", version);
		return std::string(display.DeviceString) + " drv=" + version;
	}
}

namespace RBX {
std::string DebugSettings::systemProductName() const // 00563370
	{
		std::string name;
		if (G3D::RegistryUtil::readString("HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", name))
			return name;
		else
			return "?";
	}
}

namespace RBX {
int DebugSettings::osPlatformId() const        // 00563330
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return osvi.dwPlatformId;
	}
}

namespace RBX {
std::string DebugSettings::osVer() const       // 005632c0
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return G3D::format("%d.%d.%d.%d", osvi.dwOSVersionInfoSize, osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
	}
}

#include "v8datamodel/ModelInstance.h"

namespace RBX {
#ifndef NATIVE_DEBUGSETTINGS_PENDING
bool DebugSettings::getShowModelCoordinateFrames() const
{
    return ModelInstance::showModelCoord;
}
#endif

bool DebugSettings::getShowWorldCoordinateFrames() const
{
    return Workspace::showWorldCoord;
}
}

// 00565430: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "tool/ToolsArrow.h"
#include "util/Name.h"

template void RBX::Name::callDoDeclare<RBX::sBoxSelectCommand>();

// INFERRED: RBX::Reflection::TypedPropertyDescriptor::sub_00564290 (placeholder name for 00564290 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "reflection/property.h"

template<>
void RBX::Reflection::TypedPropertyDescriptor<double>::sub_00564290(DescribedBase* instance, const Value& value) const
{
	double converted = value.get<double>();
	getset->setValue(instance, converted);
}

// 0056e200: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/reflection.h"

namespace RBX {
namespace Reflection {

template<>
std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
{
	return StringConverter<double>::convertToString(getValue(instance));
}

}
}

// 0056e240: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "reflection/Property.h"

namespace RBX {
namespace Reflection {

template<>
bool TypedPropertyDescriptor<double>::setStringValue(DescribedBase* instance, const std::string& text) const
{
	double value;
	if (StringConverter<double>::convertToValue(text, value))
	{
		setValue(instance, value);
		return true;
	}
	return false;
}

}
}

// Soundscape::playCountProperty 00977010: PropDescriptor<SoundChannel, int> "PlayCount" / "Data", getter 005b65a0, setter
// 005bda10, flags 4 (STREAMING); constructed by the static initializer at 007f5370 (ctor 005bbb70) and read by
// SoundChannel::play/stop/setPlayCount through raisePropertyChanged. External linkage: SoundChannel.cpp declares it extern.
#include "util/Sound.h"

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, int> playCountProperty("PlayCount", "Data", &SoundChannel::getPlayCount, &SoundChannel::setPlayCount, Reflection::PropertyDescriptor::STREAMING);
	}
}

// INFERRED: no native headers were available for this class, so the layout and the
// callee signatures below are reconstructed from the disassembly alone.
// The disassembly has SEH states 0..0xc, so the original has member destructors that
// this version does not reproduce.

struct TreeHead {
    void* head;      // +0x00 sentinel node pointer
    int   pad[2];    // +0x04, +0x08
    int   f0c;       // +0x0c
    int   f10;       // +0x10
    int   f14;       // +0x14
};

struct ErrorReportingEnumDesc {
    void*    vtable;          // +0x00
    char     base[0x2c];      // +0x04 .. +0x2f (base EnumDescriptor data)
    char     mapA[0x20];      // +0x30
    char     mapB[0x20];      // +0x50
    TreeHead t0;              // +0x70
    TreeHead t1;              // +0x88
    TreeHead t2;              // +0xa0
    TreeHead t3;              // +0xb8
    TreeHead t4;              // +0xd0
};

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_0056c590(void* self, int unusedEdx, const char* name, const void* typeInfo);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, void* a, void* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern char g_009452c4[];
extern char g_0082e308[];
extern char g_0082e3a0[];
extern char g_0082e390[];
extern char g_0082e380[];

static inline void initTree(TreeHead* t)
{
    void** node = (void**)fn_006a0920(4);
    if (node)
        *node = t;
    else
        node = 0;
    t->head = node;
    t->f0c = 0;
    t->f10 = 0;
    t->f14 = 0;
}

extern "C" ErrorReportingEnumDesc* __fastcall fn_00564d70(ErrorReportingEnumDesc* self, int unusedEdx)
{
    char tmpA;
    char tmpB;

    fn_0056c590(self, 0, g_0082e3a0, g_009452c4);
    self->vtable = g_0082e308;
    fn_00446110(self->mapA, 0, &tmpA, &tmpB);
    fn_00446110(self->mapB, 0, &tmpA, &tmpB);
    initTree(&self->t0);
    initTree(&self->t1);
    initTree(&self->t2);
    initTree(&self->t3);
    initTree(&self->t4);
    fn_0064d530(self, 0, 0, g_0082e390);
    fn_0064d530(self, 0, 1, g_0082e380);
    return self;
}

// 005654a0: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Camera.h"

template void RBX::Name::callDoDeclare<RBX::sCamera>();

// 00565790: explicit instantiation of the class the body at 00565790 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include "reflection/Metadata.h"

template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*, RBX::Debugable::AssertAction (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&), RBX::Reflection::PropertyDescriptor::Functionality);

// 00565870: explicit instantiation of the class the body at 00565870 stores the vftable of (RTTI identity, twin_lane.py, no model)
template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const, void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*, RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&), RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: header-free model of the compiler-generated atexit destructor
// for Sky::prop_SkyRt. The static object lives at 0x974750; its member at
// 0x974768 is a heap pointer, and the vtable is reset to 0x80b730.
extern void* g_00974768;
extern const void* g_00974750;
extern const char g_0080b730[];

extern "C" void fn_007fced0(void)
{
    if (g_00974768)
        operator delete(g_00974768);
    g_00974750 = g_0080b730;
}

// INFERRED: sub_00408ce0 (placeholder name for 00408ce0 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "v8datamodel/Teams.h"

namespace RBX {

boost::shared_ptr<Object> __stdcall sub_00408ce0()
{
	return Creatable<Instance>::create<Teams>();
}

}

#include "CRenderSettings.h"
#include "v8tree/Instance.h"

// INFERRED: global property descriptor at 0x0096d464 (MaxShadingQuality); the type is abstract, so it is declared as raw storage and cast.
extern "C" char g_prop_0096d464[];
// INFERRED: float constant at 0x008163a4, upper clamp bound.
extern const float kShadingQualityUpper;

// INFERRED: unnamed setter; clamps value to [minShadingQuality, upper] and raises change.
extern "C" void __fastcall fn_00448fd0(CRenderSettings* self, int unusedEdx, float value)
{
    float* minQ = (float*)((char*)self + 0x144);
    float* maxQ = (float*)((char*)self + 0x148);

    if (value < *minQ)
        self->setMinShadingQuality(value);

    const float* p = (*minQ < value) ? &value : minQ;
    float v = *p;
    const float* q = (v < kShadingQualityUpper) ? &v : &kShadingQualityUpper;

    if (*maxQ != *q) {
        *maxQ = *q;
        ((RBX::Instance*)self)->raisePropertyChanged(*(RBX::Reflection::PropertyDescriptor*)g_prop_0096d464);
    }
}

// INFERRED: the original headers were not available, so the types below are minimal
// stand-ins that only reproduce the mangled symbol name and the layout the destructor
// touches: the vptr at +0, a 0x18-byte block after it, and the owned pointer at +0x1c.
// Both destructors are __forceinline so the atexit thunk gets the body inlined
// instead of a jump to an out-of-line destructor.
namespace RBX {
class TextureId {};
namespace Reflection {
struct DescriptorBase {
    virtual __forceinline ~DescriptorBase() {}
    char pad[0x18];
};
template <class T, bool B>
class BoundProp : public DescriptorBase {
public:
    char* ptr;
    BoundProp() : ptr(0) {}
    __forceinline ~BoundProp() {
        if (ptr)
            delete ptr;
    }
};
}
class Sky {
public:
    static Reflection::BoundProp<TextureId, true> prop_SkyRt;
};
Reflection::BoundProp<TextureId, true> Sky::prop_SkyRt;
}
