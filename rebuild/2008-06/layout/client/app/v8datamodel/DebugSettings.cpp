// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Workspace.h"
#include "AppUnit500/RenderSpecData.h"
#include <G3D/RegistryUtil.h>
#include <setupapi.h>
#include "tool/ToolsArrow.h"
#include "util/Sound.h"
#include "CRenderSettings.h"
#include <fmod_errors.h>
#include "v8datamodel/GlobalSettings.inl"

namespace RBX
{
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords;    // 009746a8
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle;      // 009746fc
	extern Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics; // 009745f8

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

// Bodies that need World::EThrottle
// stay guarded by NATIVE_DEBUGSETTINGS_PENDING and are checked only against a generated header copy (pending-build-only,
// not counted). Remaining blocker: native v8world/World2008.h now declares EThrottle / environmentalThrottle, but this
// (class RBX::World redefinition, C2011, when World2008.h is also included); PartInstance.h only needs `class World;`.

namespace RBX
{
	const char sDebugSettings[] = "DebugSettings"; // 0082dfb8

	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className()
	{
		return Name::declare<N>();
	}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const
	{
		return className();
	}

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable() : Reflection::Described<C, N, FactoryProduct<C, D, N> >()
	{
	}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>* GlobalSettingsItem<Class, ClassName>::sing = NULL; // 0096c318

	// 005655b0: the 2008 item names itself after its class and refuses a second instance.

	// 005640a0 (deleting 00565bd0).

	Reflection::EnumDesc<DebugSettings::ErrorReporting>::EnumDesc() // 00564a60
	    : EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
	{
		addPair(DebugSettings::DontReport, "DontReport");
		addPair(DebugSettings::Prompt, "Prompt");
		addPair(DebugSettings::Report, "Report");
	}

	Reflection::EnumDesc<World::EThrottle>::EnumDesc() // 00564be0
	    : EnumDescriptor("EnviromentalPhysicsThrottle", typeid(World::EThrottle))
	{
		addPair(World::DefaultAuto, "DefaultAuto");
		addPair(World::Disabled, "Disabled");
		addPair(World::Random, "Random");
		addPair(World::Always, "Always");
	}

	Reflection::EnumDesc<Debugable::AssertAction>::EnumDesc() // 00564d70
	    : EnumDescriptor("AssertAction", typeid(Debugable::AssertAction))
	{
		addPair(Debugable::CrashOnAssert, "CrashOnAssert");
		addPair(Debugable::IgnoreAssert, "IgnoreAssert");
	}

	// Dynamic initializers 007f2c30..007f3200, in this order (Functionality 5 = STANDARD, 4 = STREAMING).
	static Reflection::PropDescriptor<DebugSettings, float> prop_ShaderModel(
	    "ShaderModel", "Profile", &DebugSettings::shaderModel, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_VideoMemory(
	    "VideoMemory", "Profile", &DebugSettings::videoMemory, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuSpeed(
	    "CpuSpeed", "Profile", &DebugSettings::cpuSpeed, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_CpuCount(
	    "CpuCount", "Profile", &DebugSettings::cpuCount, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_OsPlatformId(
	    "OsPlatformId", "Profile", &DebugSettings::osPlatformId, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_OsVer(
	    "OsVer", "Profile", &DebugSettings::osVer, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_SystemProductName("SystemProductName", "Profile",
	    &DebugSettings::systemProductName, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GlVendor(
	    "GlVendor", "Profile", &DebugSettings::glVendor, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_GfxCard(
	    "GfxCard", "Profile", &DebugSettings::gfxcard, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_CPU(
	    "CPU", "Profile", &DebugSettings::cpu, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, int> prop_RAM(
	    "RAM", "Profile", &DebugSettings::ram, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, std::string> prop_Resolution(
	    "Resolution", "Profile", &DebugSettings::resolution, NULL, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_SoundWarnings(
	    "SoundWarnings", "Errors", &DebugSettings::soundWarnings, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_StackTracingEnabled("stackTracingEnabled", "Scripts",
	    &DebugSettings::stackTracingEnabled, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::BoundProp<bool, 1> prop_IoEnabled(
	    "ioEnabled", "Scripts", &DebugSettings::ioEnabled, Reflection::PropertyDescriptor::STREAMING);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowAnchors("ShowAnchors", "Display",
	    &DebugSettings::getShowAnchoredParts, &DebugSettings::setShowAnchoredParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowPartCoords("ShowPartCoords", "Display",
	    &DebugSettings::getShowPartCoordinateFrames, &DebugSettings::setShowPartCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowUnalignedParts("ShowUnalignedParts", "Display",
	    &DebugSettings::getShowUnalignedParts, &DebugSettings::setShowUnalignedParts,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ShowModelCoords("ShowModelCoords", "Display",
	    &DebugSettings::getShowModelCoordinateFrames, &DebugSettings::setShowModelCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_ShowWorldCoords("ShowWorldCoords", "Display",
	    &DebugSettings::getShowWorldCoordinateFrames, &DebugSettings::setShowWorldCoordinateFrames,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, World::EThrottle> prop_PhysicsEnviromentalThrottle(
	    "PhysicsEnviromentalThrottle", "Throttle", &DebugSettings::getEnvironmentalThrottle,
	    &DebugSettings::setEnvironmentalThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_30FpsThrottle("30FpsThrottle", "Throttle",
	    &DebugSettings::get30FpsThrottle, &DebugSettings::set30FpsThrottle, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<DebugSettings, bool> prop_DistributedPhysics("DistributedPhysics", "Throttle",
	    &DebugSettings::getDistributedPhysics, &DebugSettings::setDistributedPhysics,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerWindow("ProfilerWindow", "Profiling",
	    &DebugSettings::getProfilerWindow, &DebugSettings::setProfilerWindow, Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, double> prop_ProfilerBucketTimeSpan("ProfilerBucketTimeSpan",
	    "Profiling", &DebugSettings::getProfilerBucketTimeSpan, &DebugSettings::setProfilerBucketTimeSpan,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::PropDescriptor<DebugSettings, bool> prop_ValidatingDebug("ValidatingDebug", "Errors",
	    &DebugSettings::getValidatingDebug, &DebugSettings::setValidatingDebug,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, Debugable::AssertAction> prop_AssertAction("AssertAction",
	    "Errors", &DebugSettings::getAssertAction, &DebugSettings::setAssertAction,
	    Reflection::PropertyDescriptor::STANDARD);
	static Reflection::EnumPropDescriptor<DebugSettings, DebugSettings::ErrorReporting> prop_ErrorReporting(
	    "errorReporting", "Errors", &DebugSettings::getErrorReporting, &DebugSettings::setErrorReporting,
	    Reflection::PropertyDescriptor::STANDARD);

	DebugSettings::DebugSettings()
	    : stackTracingEnabled(true),
	      ioEnabled(false),
	      soundWarnings(false),
	      errorReporting(Prompt)
	{
		setName("Diagnostics");
	}

	bool DebugSettings::getValidatingDebug() const
	{
		return Debugable::validatingDebug;
	}

	Debugable::AssertAction DebugSettings::getAssertAction() const
	{
		return Debugable::assertAction;
	}

	bool DebugSettings::getShowAnchoredParts() const
	{
		return PartInstance::showAnchoredParts;
	}

	bool DebugSettings::getShowUnalignedParts() const
	{
		return PartInstance::showUnalignedParts;
	}

	bool DebugSettings::getShowPartCoordinateFrames() const
	{
		return PartInstance::showPartCoord;
	}

	bool DebugSettings::getShowModelCoordinateFrames() const
	{
		return ModelInstance::showModelCoord;
	}

	void DebugSettings::setShowAnchoredParts(bool value)
	{
		if (value != PartInstance::showAnchoredParts)
		{
			PartInstance::showAnchoredParts = value;
			raisePropertyChanged(prop_ShowAnchors);
		}
	}

	void DebugSettings::setShowUnalignedParts(bool value)
	{
		if (value != PartInstance::showUnalignedParts)
		{
			PartInstance::showUnalignedParts = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	void DebugSettings::setShowPartCoordinateFrames(bool value)
	{
		if (value != PartInstance::showPartCoord)
		{
			PartInstance::showPartCoord = value;
			raisePropertyChanged(prop_ShowPartCoords);
		}
	}

	void DebugSettings::setShowModelCoordinateFrames(bool value) // 00565c80
	{
		if (value != ModelInstance::showModelCoord)
		{
			ModelInstance::showModelCoord = value;
			raisePropertyChanged(prop_ShowModelCoords);
		}
	}

	void DebugSettings::setValidatingDebug(bool value)
	{
		if (value != Debugable::validatingDebug)
		{
			Debugable::validatingDebug = value;
			raisePropertyChanged(prop_ValidatingDebug);
		}
	}

	// 00565da0. Not counted exact: identity-registry also names 00565d40 and 00448ed0 setAssertAction (library-replay
	// evidence); by source order and its int global 0x97ac54 / prop 0x9744f4, 00565d40 is setEnvironmentalThrottle (proposal).
	void DebugSettings::setAssertAction(Debugable::AssertAction value)
	{
		if (value != Debugable::assertAction)
		{
			Debugable::assertAction = value;
			raisePropertyChanged(prop_AssertAction);
		}
	}

	World::EThrottle DebugSettings::getEnvironmentalThrottle() const
	{
		return World::environmentalThrottle;
	}

	void DebugSettings::setEnvironmentalThrottle(World::EThrottle value)
	{
		if (value != World::environmentalThrottle)
		{
			World::environmentalThrottle = value;
			raisePropertyChanged(prop_PhysicsEnviromentalThrottle);
		}
	}

	void DebugSettings::setErrorReporting(ErrorReporting value)
	{
		if (value != errorReporting)
		{
			errorReporting = value;
			raisePropertyChanged(prop_ErrorReporting);
		}
	}

	float DebugSettings::shaderModel() const
	{
		return Render::SpecData().shaderModel;
	}

	int DebugSettings::ram(void) const
	{
		return RBX::Render::SpecData().ram;
	}

	int DebugSettings::cpuSpeed() const
	{
		return Render::SpecData().CPUSpeed;
	}

	int DebugSettings::cpuCount() const
	{
		return Render::SpecData().cpuCount;
	}

	int DebugSettings::videoMemory() const
	{
		return Render::SpecData().videoMemory;
	}
}

// 00565ac0: 2008 RBX::DebugSettings ctor. Base GlobalSettingsItem ctor (005655b0) runs first,
// then vtables are set, then the members, then setName("Diagnostics") (0055af90).

namespace RBX
{
	std::string DebugSettings::gfxcard() const // 005634b0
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
			if (SetupDiGetDeviceRegistryPropertyA(
			        devices, &device, SPDRP_CLASS, NULL, reinterpret_cast<PBYTE>(className), MAX_PATH - 1, NULL) &&
			    SetupDiGetClassImageIndex(&images, &device.ClassGuid, &imageIndex) &&
			    SetupDiGetClassDescriptionA(&device.ClassGuid, className, MAX_PATH, &required))
			{
				if (SetupDiGetDeviceRegistryPropertyA(
				        devices, &device, SPDRP_FRIENDLYNAME, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
				{
					if (strcmp(name, display.DeviceString) == 0)
						break;
				}
				else if (SetupDiGetDeviceRegistryPropertyA(
				             devices, &device, SPDRP_DEVICEDESC, NULL, reinterpret_cast<PBYTE>(name), 63, NULL))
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
		if (SetupDiGetDeviceRegistryPropertyA(
		        devices, &device, SPDRP_DRIVER, NULL, reinterpret_cast<PBYTE>(driver), 63, NULL))
			driverKey = driver;
		std::string version("?");
		G3D::RegistryUtil::readString(
		    "HKEY_LOCAL_MACHINE\\SYSTEM\\CurrentControlSet\\Control\\Class\\" + driverKey + "\\DriverVersion", version);
		return std::string(display.DeviceString) + " drv=" + version;
	}

	std::string DebugSettings::systemProductName() const // 00563370
	{
		std::string name;
		if (G3D::RegistryUtil::readString(
		        "HKEY_LOCAL_MACHINE\\HARDWARE\\DESCRIPTION\\System\\BIOS\\SystemProductName", name))
			return name;
		else
			return "?";
	}

	int DebugSettings::osPlatformId() const // 00563330
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return osvi.dwPlatformId;
	}

	std::string DebugSettings::osVer() const // 005632c0
	{
		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		return G3D::format(
		    "%d.%d.%d.%d", osvi.dwOSVersionInfoSize, osvi.dwMajorVersion, osvi.dwMinorVersion, osvi.dwBuildNumber);
	}

	bool DebugSettings::getShowWorldCoordinateFrames() const
	{
		return Workspace::showWorldCoord;
	}
}

// 0056e200

namespace RBX
{
	namespace Reflection
	{
		template<>
		std::string TypedPropertyDescriptor<double>::getStringValue(const DescribedBase* instance) const
		{
			return StringConverter<double>::convertToString(getValue(instance));
		}

	}
}

// 0056e240

namespace RBX
{
	namespace Reflection
	{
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

namespace RBX
{
	namespace Soundscape
	{
		Reflection::PropDescriptor<SoundChannel, int> playCountProperty("PlayCount", "Data",
		    &SoundChannel::getPlayCount, &SoundChannel::setPlayCount, Reflection::PropertyDescriptor::STREAMING);
	}
}

// INFERRED: no native headers were available for this class, so the layout and the
// callee signatures below are reconstructed from the disassembly alone.
// The disassembly has SEH states 0..0xc, so the original has member destructors that
// this version does not reproduce.

struct TreeHead
{
	void* head; // +0x00 sentinel node pointer
	int pad[2]; // +0x04, +0x08
	int f0c;    // +0x0c
	int f10;    // +0x10
	int f14;    // +0x14
};

struct ErrorReportingEnumDesc
{
	void* vtable;    // +0x00
	char base[0x2c]; // +0x04 .. +0x2f (base EnumDescriptor data)
	char mapA[0x20]; // +0x30
	char mapB[0x20]; // +0x50
	TreeHead t0;     // +0x70
	TreeHead t1;     // +0x88
	TreeHead t2;     // +0xa0
	TreeHead t3;     // +0xb8
	TreeHead t4;     // +0xd0
};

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
	void** node = (void**)::operator new(4);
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

	if (*maxQ != *q)
	{
		*maxQ = *q;
		((RBX::Instance*)self)->raisePropertyChanged(*(RBX::Reflection::PropertyDescriptor*)g_prop_0096d464);
	}
}

// ---- merged from DebugSettings_singleton.cpp ----
// INFERRED: this is the ERRCHECK(FMOD_RESULT) helper from the FMOD vendor code.
// INFERRED: the settings class is DebugSettings. Its flag byte at +0x133 is read by raw offset.
extern "C" void fn_005b87a0(FMOD_RESULT result)
{
	if (result != FMOD_OK)
	{
		char* settings = reinterpret_cast<char*>(&RBX::DebugSettings::singleton());
		if (settings[0x133])
		{
			char buf[512];
			strncpy(buf, FMOD_ErrorString(result), 512);
			RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "FMOD %d: %s", result, buf);
		}
	}
}

template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::DebugSettings::ErrorReporting>;
template class RBX::Reflection::TypedPropertyDescriptor<enum RBX::Debugable::AssertAction>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::DebugSettings::ErrorReporting> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Debugable::AssertAction> > >;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::DebugSettings::ErrorReporting, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::DebugSettings::ErrorReporting> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum RBX::Debugable::AssertAction, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum RBX::Debugable::AssertAction> >, 0>;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum RBX::DebugSettings::ErrorReporting, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::DebugSettings::ErrorReporting> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum RBX::Debugable::AssertAction, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::Debugable::AssertAction> >, 0> >;
template class std::_Vector_const_iterator<enum RBX::DebugSettings::ErrorReporting,
    std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Vector_const_iterator<enum RBX::Debugable::AssertAction,
    std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::_Vector_iterator<enum RBX::DebugSettings::ErrorReporting,
    std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::_Vector_iterator<enum RBX::Debugable::AssertAction,
    std::allocator<enum RBX::Debugable::AssertAction> >;
template class std::allocator<std::_Tree_nod<
    std::_Tmap_traits<RBX::Name const*, enum RBX::DebugSettings::ErrorReporting, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::DebugSettings::ErrorReporting> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum RBX::Debugable::AssertAction, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum RBX::Debugable::AssertAction> >, 0> >::_Node*>;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::DebugSettings::ErrorReporting> >;
template class std::allocator<std::pair<RBX::Name const* const, enum RBX::Debugable::AssertAction> >;
template class std::vector<enum RBX::DebugSettings::ErrorReporting,
    std::allocator<enum RBX::DebugSettings::ErrorReporting> >;
template class std::vector<enum RBX::Debugable::AssertAction, std::allocator<enum RBX::Debugable::AssertAction> >;
template void RBX::Name::callDoDeclare<RBX::sDebugSettings>();
template void RBX::Name::callDoDeclare<RBX::sBoxSelectCommand>();
template void RBX::Name::callDoDeclare<RBX::sCamera>();
template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::Debugable::AssertAction>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*,
    RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*,
    RBX::Debugable::AssertAction (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*,
    RBX::Debugable::AssertAction (RBX::DebugSettings::*)(), void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::Debugable::AssertAction>::EnumPropDescriptor(char const*, char const*,
    RBX::Debugable::AssertAction (RBX::DebugSettings::*)(),
    void (RBX::DebugSettings::*)(RBX::Debugable::AssertAction const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template class RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings, enum RBX::DebugSettings::ErrorReporting>;
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*,
    RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*,
    RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)() const,
    void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*,
    RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(),
    void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class RBX::DebugSettings,
    enum RBX::DebugSettings::ErrorReporting>::EnumPropDescriptor(char const*, char const*,
    RBX::DebugSettings::ErrorReporting (RBX::DebugSettings::*)(),
    void (RBX::DebugSettings::*)(RBX::DebugSettings::ErrorReporting const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

namespace RBX
{
	std::string DebugSettings::glVendor() const
	{
		return Render::SpecData().glVendor;
	}

	std::string DebugSettings::cpu() const
	{
		return Render::SpecData().cpu;
	}

	std::string DebugSettings::resolution() const
	{
		return Render::SpecData().resolution;
	}

	template DebugSettings& GlobalSettingsItem<DebugSettings, sDebugSettings>::singleton();

	template<>
	GlobalSettingsItem<DebugSettings, sDebugSettings>* GlobalSettingsItem<DebugSettings, sDebugSettings>::sing = NULL;
}

// ---- merged StdVector.cpp ----
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

template void std::vector<RBX::DebugSettings::ErrorReporting, std::allocator<RBX::DebugSettings::ErrorReporting> >::
    _Insert_n(std::_Vector_const_iterator<RBX::DebugSettings::ErrorReporting,
                  std::allocator<RBX::DebugSettings::ErrorReporting> >,
        unsigned int, RBX::DebugSettings::ErrorReporting const&);

template void std::vector<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
                              std::allocator<void> >,
    std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
        std::allocator<void> > > >::
    _Insert_n(
        std::_Vector_const_iterator<
            boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
                std::allocator<void> >,
            std::allocator<boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
                std::allocator<void> > > >,
        unsigned int,
        boost::function<void(RBX::RequestResult, std::basic_istream<char, std::char_traits<char> >&),
            std::allocator<void> > const&);

template void std::vector<std::string, std::allocator<std::string> >::_Construct_n(unsigned int, std::string const&);

struct FloatVec
{
	int pad[3];
	float* first;
	float* last;
	float* end;
};

extern "C" void __cdecl fn_004c6d40();                             // _Xlen
extern "C" float* __cdecl fn_00420b50(unsigned count, void* hint); // _Allocate
extern "C" float* __fastcall fn_00423c00(void* self, int unusedEdx, float* first, float* last, float* dest); // _Umove
extern "C" float* __fastcall fn_004c7700(
    void* self, int unusedEdx, float* dest, unsigned count, const float* val); // _Ufill
extern "C" void __cdecl fn_004c71b0(float* first, float* last, const float* val);
extern "C" float* __cdecl fn_00459670(float* first, float* last, float* dest); // copy_backward

extern "C" void __fastcall fn_004c7a90(
    FloatVec* self, int unusedEdx, int unused, float* where, unsigned count, const float* val)
{
	unsigned cap = self->first ? (unsigned)(self->end - self->first) : 0;
	if (count == 0)
		return;

	unsigned size = (unsigned)(self->last - self->first);
	if (0x3fffffffu - size < count)
		fn_004c6d40();

	if (cap < size + count)
	{
		unsigned half = cap >> 1;
		if (0x3fffffffu - half < cap)
			cap = 0;
		else
			cap += half;
		if (cap < size + count)
			cap = size + count;

		float* newvec = fn_00420b50(cap, 0);
		float* p = fn_00423c00(self, 0, self->first, where, newvec);
		p = fn_004c7700(self, 0, p, count, val);
		fn_00423c00(self, 0, where, self->last, p);

		unsigned newsize = count + (unsigned)(self->last - self->first);
		if (self->first)
			::operator delete(self->first);
		self->end = newvec + cap;
		self->last = newvec + newsize;
		self->first = newvec;
	}
	else if ((unsigned)(self->last - where) < count)
	{
		float tmp = *val;
		fn_00423c00(self, 0, where, self->last, where + count);
		fn_004c7700(self, 0, self->last, count - (unsigned)(self->last - where), &tmp);
		self->last += count;
		fn_004c71b0(where, self->last - count, &tmp);
	}
	else
	{
		float tmp = *val;
		float* oldlast = self->last;
		self->last = fn_00423c00(self, 0, oldlast - count, oldlast, oldlast);
		fn_00459670(where, oldlast - count, oldlast);
		fn_004c71b0(where, where + count, &tmp);
	}
}
