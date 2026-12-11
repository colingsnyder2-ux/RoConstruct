// 2008-06 native RBX::Lighting (inactive); evidence in native-headers/v8datamodel/Lighting2008.h.
// Verified by tests/record_native_lighting2008.py. Original unit 005df0c0..005e2760 (constructor 005e1a40,
// destructor 005e1d60); classDescriptor 005e1100, doDeclare 004ab0f0.
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Sky.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	char sLighting[] = "Lighting"; // 0095442c (doDeclare 004ab0f0, classDescriptor 005e1100)

	// Template members the shared headers only declare (same definitions as ClickDetector.cpp / Tool.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	// Dynamic initializer 007f69b0 (the other Lighting descriptors, 007f6a50..007f6c40, are not recovered yet).
	Reflection::SignalDesc<Lighting, void(bool)> Lighting::event_LightingChanged("LightingChanged", "skyboxChanged");

	// 0097a91c, dynamic initializer 007f69d0 (??__Eprop_Time@RBX@@YAXXZ: a namespace-scope static, as in the donor
	// Lighting.cpp): PropDescriptor<Lighting, std::string> ctor 005e1170, "TimeOfDay" 0083df58 / "Data" 00822490,
	// getter getTimeStr 005e0be0, setter setTimeStr 005e2730, flags 5 (STANDARD).
	Reflection::PropDescriptor<Lighting, std::string> prop_Time("TimeOfDay", "Data", &Lighting::getTimeStr, &Lighting::setTimeStr, Reflection::PropertyDescriptor::STANDARD);

	// Reflected functions, initializers 007f6a50..007f6b10 (after prop_GeographicLatitude 007f6a10, before ShadowColor):
	// BoundFuncDesc ctors 005e1560 (float), 005e1690 (Vector3), 005e1780 (double), 005e18c0 (void(double), "minutes"),
	// all NeedTrustedCaller (push 0). INFERRED: object names; the binary records none.
	static Reflection::BoundFuncDesc<Lighting, float(), 0> func_GetMoonPhase(&Lighting::getMoonPhase, "GetMoonPhase", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0097a8c0
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetMoonDirection(&Lighting::getMoonPosition, "GetMoonDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0097aa18
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetSunDirection(&Lighting::getSunPosition, "GetSunDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0097a9b8
	static Reflection::BoundFuncDesc<Lighting, double(), 0> func_GetMinutesAfterMidnight(&Lighting::getMinutesAfterMidnight, "GetMinutesAfterMidnight", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0097aa90
	static Reflection::BoundFuncDesc<Lighting, void(double), 1> func_SetMinutesAfterMidnight(&Lighting::setMinutesAfterMidnight, "SetMinutesAfterMidnight", "minutes", Reflection::FunctionDescriptor::NeedTrustedCaller);   // 0097a938

	// 005df480: fld skyParameters.moonPhase (+0x130 + 0x80). Donor Lighting::getMoonPhase.
	float Lighting::getMoonPhase()
	{
		return skyParameters.moonPhase;
	}

	// 005e0610: timeOfDay.total_milliseconds() (__alldiv by 1000) * (1/60000) (0083dc60). Donor Lighting::getMinutesAfterMidnight.
	double Lighting::getMinutesAfterMidnight()
	{
		return timeOfDay.total_milliseconds() / 60000.0;
	}

	// 0097aa58, dynamic initializer 007f6b40: PropDescriptor<Lighting, G3D::Color3> ctor 005e12d0, "ShadowColor"
	// 0083dfe4 / "Appearance" 008329ac, getter 005df4a0, setter 005e2540, flags 5 (STANDARD).
	// INFERRED: the object name (desc_ShadowColor) follows the donor desc_ClearColor pattern; the binary records none.
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ShadowColor("ShadowColor", "Appearance", &Lighting::getShadowColor3, &Lighting::setClearColor3, Reflection::PropertyDescriptor::STANDARD);

	Lighting::Lighting()
		: ambientTop(209/255.0f, 208/255.0f, 217/255.0f),
		  ambientBottom(122/255.0f, 134/255.0f, 120/255.0f),
		  hasSky(true),
		  clearColor(G3D::Color3::white()),
		  shadowColor(0.7f, 0.7f, 0.72f, 1.0f),
		  timeOfDay(boost::posix_time::duration_from_string("14:00:00")),
		  colorShiftTop(0.0f, 0.0f, 0.0f),
		  colorShiftBottom(0.0f, 0.0f, 0.0f),
		  brightness(1.0f),
		  ambient(0.5f, 0.5f, 0.5f),
		  mainDiffuse(1.0f, 1.0f, 1.0f),
		  mainSpecular(1.0f, 1.0f, 1.0f),
		  fillDiffuse(1.0f, 1.0f, 1.0f),
		  fillSpecular(0.0f, 0.0f, 0.0f),
		  fillScale(1.0f, 1.0f, 1.0f)
	{
		skyParameters.lightColor = G3D::Color3(152/255.0f, 137/255.0f, 102/255.0f);
		skyParameters.setTime(timeOfDay.total_seconds());
		setName("Lighting");
	}

	bool Lighting::askAddChild(const Instance* instance) const
	{
		return dynamic_cast<const Sky*>(instance) != 0;
	}

	G3D::Vector3 Lighting::getMoonPosition()
	{
		return (skyParameters.physicallyCorrect) ? skyParameters.trueMoonPosition : skyParameters.moonPosition;
	}

	G3D::Vector3 Lighting::getSunPosition()
	{
		return (skyParameters.physicallyCorrect) ? skyParameters.trueSunPosition : skyParameters.sunPosition;
	}

	// 005e2030: Color4 by value (ret 0x10); compares r, g, b, a with +0x254, stores, raises desc_ShadowColor 0097aa58
	// (raisePropertyChanged 0040db00), fires event_LightingChanged(false) (findSignalInstance 0056b620, signal1
	// operator() 005e1f00), then ServiceProvider::find<RunService> 004651c0 and invalidateRunViews 00555350.
	void Lighting::setShadowColor(G3D::Color4 value)
	{
		if (value != shadowColor)
		{
			shadowColor = value;

			raisePropertyChanged(desc_ShadowColor);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// 005e2420 (103 B, float by value, ret 4): compares with brightness +0x288 (fucom, test ah 0x44), stores, raises the
	// Brightness descriptor 0097a980, fires event_LightingChanged(false), then RunService::invalidateRunViews 00555350.
	// INFERRED: descriptor object name and "Appearance" category follow desc_ShadowColor above.
	Reflection::PropDescriptor<Lighting, float> desc_Brightness("Brightness", "Appearance", &Lighting::getBrightness, &Lighting::setBrightness, Reflection::PropertyDescriptor::STANDARD);

	// 005e2420
	void Lighting::setBrightness(float value)
	{
		if (value != brightness)
		{
			brightness = value;

			raisePropertyChanged(desc_Brightness);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// 005e2570: total_seconds() (__alldiv by 1000000), modulo 86400, compared with timeOfDay.total_seconds(); stores
	// seconds(totalSeconds) as ticks (__allmul 006a16d0) at +0x268, skyParameters.setTime 007b59b0, raises prop_Time
	// 0097a91c, fires event_LightingChanged(false) and RunService::invalidateRunViews (donor body).
	void Lighting::setTime(const boost::posix_time::time_duration& value)
	{
		int totalSeconds = value.total_seconds();
		totalSeconds -= (totalSeconds / 86400) * 86400;

		if (timeOfDay.total_seconds() != totalSeconds)
		{
			timeOfDay = boost::posix_time::seconds(totalSeconds);
			skyParameters.setTime(timeOfDay.total_seconds());

			raisePropertyChanged(prop_Time);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// 005e2730: setTime(duration_from_string(value)) (str_from_delimited_time_duration 005e0c20, setTime 005e2570).
	void Lighting::setTimeStr(const std::string& value)
	{
		setTime(boost::posix_time::duration_from_string(value));
	}

	// 005e2540: by-value Color4(value, 1) (fld1 into +0xc), then setShadowColor 005e2030; ret 0xc.
	void Lighting::setClearColor3(G3D::Color3 value)
	{
		setShadowColor(G3D::Color4(value, 1.0f));
	}

	// 005e26e0 ("SetMinutesAfterMidnight" BoundFuncDesc 0097a938, initializer 007f6b10): value * 60.0 (0083df30),
	// __ftol2_sse, seconds -> ticks (__allmul by 1000000), setTime 005e2570.
	void Lighting::setMinutesAfterMidnight(double value)
	{
		setTime(boost::posix_time::seconds(value * 60.0));
	}


	// getGeographicLatitude / setGeographicLatitude are declared in native-headers/v8datamodel/Lighting2008.h since batch 46.
	// 0097a9f8, dynamic initializer 007f6a10 (??__Eprop_GeographicLatitude@RBX@@YAXXZ, a namespace-scope static as
	// prop_Time): PropDescriptor<Lighting, float> ctor, "GeographicLatitude" 0083df64 / "Data" 00822490, getter 005df490,
	// setter 005e2670, flags 5 (STANDARD).
	Reflection::PropDescriptor<Lighting, float> prop_GeographicLatitude("GeographicLatitude", "Data", &Lighting::getGeographicLatitude, &Lighting::setGeographicLatitude, Reflection::PropertyDescriptor::STANDARD);

	// 005df490 (registry placeholder func_005df490): skyParameters.geoLatitude (+0x130 + 0xf4).
	float Lighting::getGeographicLatitude() const
	{
		return skyParameters.geoLatitude;
	}

	// 005e2670 (registry placeholder func_005e2670): compares and stores skyParameters.geoLatitude (+0x224), raises
	// prop_GeographicLatitude 0097a9f8, fires event_LightingChanged(false), then RunService::invalidateRunViews 00555350.
	void Lighting::setGeographicLatitude(float value)
	{
		if (value != skyParameters.geoLatitude)
		{
			skyParameters.geoLatitude = value;

			raisePropertyChanged(prop_GeographicLatitude);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::replaceSky(Sky* newSky)
	{
		while (Sky* currentSky = findFirstChildOfType<Sky>())
		{
			currentSky->setParent(NULL);
		}

		newSky->setParent(this);
	}

	void Lighting::onChildAdded(Instance* child)
	{
		Sky* newSky = dynamic_cast<Sky*>(child);

		if (newSky)
		{
			sky = shared_from(newSky);

			fireLightingChanged(true);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::onChildRemoving(Instance* child)
	{
		if (sky.get() == child)
		{
			sky.reset();

			fireLightingChanged(true);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	void Lighting::onChildChanged(Instance* instance, const PropertyChanged& event)
	{
		Instance::onChildChanged(instance, event);
		if (sky.get() == instance)
		{
			fireLightingChanged(true);

			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// create<Lighting> 004adb60 (ServiceProvider::create<Lighting> reaches it).
	template boost::shared_ptr<Lighting> Creatable<Instance>::create<Lighting>();
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::token_iterator<boost::char_separator<char,std::char_traits<char> >,std::_String_const_iterator<char,std::char_traits<char>,std::allocator<char> >,std::basic_string<char,std::char_traits<char>,std::allocator<char> > >;
template class std::_String_const_iterator<char,std::char_traits<char>,std::allocator<char> >;

// 004d6ff0: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "util/Name.h"

namespace RBX {

G3D::Color3 Lighting::getAmbient() const
{
	return ambient;
}

}

// 2008-06 native RBX::Lighting setters (inactive); evidence in native-headers/v8datamodel/Lighting2008.h.
// 005e22c0 and 005e2370 write the ColorShift_Top (+0x270) and ColorShift_Bottom (+0x27c) groups; 005e2490 writes
// Ambient (+0x28c). The descriptor objects are namespace-scope statics, as in Lighting2008.cpp (prop_Time).
// The comparison is G3D::Color3::operator!= with the argument on the left, as in setShadowColor 005e2030 (the
// per-component || form compiled to 158 of 172 bytes).
// 005e2420 (103 B, float by value, ret 4) is the Brightness setter: compares/stores brightness +0x288, raises desc
// 0097a980, fires event_LightingChanged(false) without the this-null test, then RunService::invalidateRunViews. It
// needs a 'void setBrightness(float)' declaration in Lighting2008.h (not owned by this unit), so it is not written here.

namespace RBX
{
	// INFERRED: descriptor names and the "Appearance" category follow the donor Lighting pattern; the binary's
	// initializer strings for ColorShift_Top / ColorShift_Bottom are not recorded in the evidence yet.
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftTop("ColorShift_Top", "Appearance", &Lighting::getColorShiftTop, &Lighting::setColorShiftTop, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftBottom("ColorShift_Bottom", "Appearance", &Lighting::getColorShiftBottom, &Lighting::setColorShiftBottom, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_Ambient("Ambient", "Appearance", &Lighting::getAmbient, &Lighting::setAmbient, Reflection::PropertyDescriptor::STANDARD);

	// 005e22c0: Color3 by value (ret 0xc); compares r, g, b with +0x270, stores, raises desc 0097a900, fires
	// event_LightingChanged(false), then ServiceProvider::find<RunService> and invalidateRunViews 00555350.
	void Lighting::setColorShiftTop(G3D::Color3 value)
	{
		if (value != colorShiftTop)
		{
			colorShiftTop = value;

			raisePropertyChanged(desc_ColorShiftTop);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// 005e2370: same shape as 005e22c0 for colorShiftBottom (+0x27c), raises desc 0097a99c.
	void Lighting::setColorShiftBottom(G3D::Color3 value)
	{
		if (value != colorShiftBottom)
		{
			colorShiftBottom = value;

			raisePropertyChanged(desc_ColorShiftBottom);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}

	// 005e2490: Color3 by value (ret 0xc); compares r, g, b with ambient +0x28c, stores, raises desc 0097aa74,
	// fires event_LightingChanged(false), then RunService::invalidateRunViews.
	void Lighting::setAmbient(G3D::Color3 value)
	{
		if (value != ambient)
		{
			ambient = value;

			raisePropertyChanged(desc_Ambient);
			fireLightingChanged(false);
			RunService* runService = ServiceProvider::find<RunService>(this);
			if (runService)
				runService->invalidateRunViews();
		}
	}
}

#include <boost/date_time/posix_time/time_formatters.hpp>

namespace RBX {
std::string Lighting::getTimeStr() const
	{
		return boost::posix_time::to_simple_string(timeOfDay);
	}
}

// 005e0150: clone of exact 00401030 (rebuild/2008-06/native-classes/CAboutRobloxDialog.cpp), same masked bytes; callDoDeclare (clone_propagate.py, byte-proved standalone)
#include "v8datamodel/Value.h"

template void RBX::Name::callDoDeclare<RBX::sFloatValue>();

// INFERRED: no headers were available, so the Lighting-like object is a local struct
// with padding to reproduce the member offsets used by the original code.

struct LightingLike {
    char pad0[0x14];
    char signalSource[0x130 - 0x14];    // this+0x14 (SignalSource)
    char lightingParams[0x268 - 0x130]; // this+0x130 (G3D::LightingParameters)
    long long timeMicro;                // this+0x268
};

// INFERRED: by-value one-dword structs are passed on the stack under __fastcall, which
// reproduces the thiscall callees (only ecx set, no edx) without a dummy edx argument.
struct StackPtr { void* p; };
struct StackInt { int v; };

extern char g_0097a91c[]; // property descriptor
extern char g_0097a88c[]; // signal descriptor

extern "C" void __fastcall fn_007b59b0(void* self, double t);                      // LightingParameters::setTime
extern "C" void __fastcall fn_0040db00(void* self, StackPtr desc);                 // Instance::raisePropertyChanged
extern "C" void* __fastcall fn_0056b620(void* self, StackPtr src);                 // SignalDescriptor::findSignalInstance
extern "C" void __fastcall fn_005e1f00(void* self, StackPtr arg, StackInt zero);   // signal1::operator()
extern "C" int fn_004651c0(int a1);
extern "C" void __fastcall fn_00555350(void* self);                                // RunService::invalidateRunViews


#include <stdlib.h>

// INFERRED: Creatable<Instance>::create-style helper returning a shared_ptr by hidden pointer (cdecl).
// 0x5e1a40: RBX::Lighting::Lighting()
extern "C" void* __fastcall fn_005e1a40(void* self, int unusedEdx);
// 0x4ad470: boost::shared_ptr<...>::shared_ptr(p, Creatable<Instance>::Deleter)
extern "C" void* __fastcall fn_004ad470(void* self, int unusedEdx, void* p, int deleter);

extern "C" void* fn_004adb60(void* ret)
{
    int deleter = 0; // INFERRED: one-byte Deleter flag, zero-initialised
    void* mem = malloc(0x2e0);
    void* obj = 0;
    if (mem)
        obj = fn_005e1a40(mem, 0);
    fn_004ad470(ret, 0, obj, deleter);
    return ret;
}
