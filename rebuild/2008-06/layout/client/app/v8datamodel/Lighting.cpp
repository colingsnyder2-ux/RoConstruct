// Lighting.cpp
// The Lighting service: ambient colours, time of day, shadows and the Sky child.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8datamodel/Lighting2008.h"
#include "v8datamodel/Sky.h"
#include "util/RunStateOwner.h"
#include "v8tree/ServiceFind.h"

namespace RBX
{
	char sLighting[] = "Lighting"; // 0095442c (doDeclare 004ab0f0, classDescriptor 005e1100)

	Reflection::SignalDesc<Lighting, void(bool)> Lighting::event_LightingChanged("LightingChanged", "skyboxChanged");

	Reflection::PropDescriptor<Lighting, std::string> prop_Time(
	    "TimeOfDay", "Data", &Lighting::getTimeStr, &Lighting::setTimeStr, Reflection::PropertyDescriptor::STANDARD);

	// Reflected functions.
	static Reflection::BoundFuncDesc<Lighting, float(), 0> func_GetMoonPhase(
	    &Lighting::getMoonPhase, "GetMoonPhase", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetMoonDirection(
	    &Lighting::getMoonPosition, "GetMoonDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, G3D::Vector3(), 0> func_GetSunDirection(
	    &Lighting::getSunPosition, "GetSunDirection", Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, double(), 0> func_GetMinutesAfterMidnight(
	    &Lighting::getMinutesAfterMidnight, "GetMinutesAfterMidnight",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);
	static Reflection::BoundFuncDesc<Lighting, void(double), 1> func_SetMinutesAfterMidnight(
	    &Lighting::setMinutesAfterMidnight, "SetMinutesAfterMidnight", "minutes",
	    Reflection::FunctionDescriptor::NeedTrustedCaller);

	float Lighting::getMoonPhase()
	{
		return skyParameters.moonPhase;
	}

	double Lighting::getMinutesAfterMidnight()
	{
		return timeOfDay.total_milliseconds() / 60000.0;
	}

	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ShadowColor("ShadowColor", "Appearance",
	    &Lighting::getShadowColor3, &Lighting::setClearColor3, Reflection::PropertyDescriptor::STANDARD);

	// Sets default lighting colours and sky parameters.
	Lighting::Lighting()
	    : ambientTop(209 / 255.0f, 208 / 255.0f, 217 / 255.0f),
	      ambientBottom(122 / 255.0f, 134 / 255.0f, 120 / 255.0f),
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
		skyParameters.lightColor = G3D::Color3(152 / 255.0f, 137 / 255.0f, 102 / 255.0f);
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

	// Sets the shadow colour, then notifies listeners and redraws the views.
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

	Reflection::PropDescriptor<Lighting, float> desc_Brightness("Brightness", "Appearance", &Lighting::getBrightness,
	    &Lighting::setBrightness, Reflection::PropertyDescriptor::STANDARD);

	// Sets the brightness, then notifies listeners and redraws the views.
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

	void Lighting::setTimeStr(const std::string& value)
	{
		setTime(boost::posix_time::duration_from_string(value));
	}

	void Lighting::setClearColor3(G3D::Color3 value)
	{
		setShadowColor(G3D::Color4(value, 1.0f));
	}

	void Lighting::setMinutesAfterMidnight(double value)
	{
		setTime(boost::posix_time::seconds(value * 60.0));
	}

	Reflection::PropDescriptor<Lighting, float> prop_GeographicLatitude("GeographicLatitude", "Data",
	    &Lighting::getGeographicLatitude, &Lighting::setGeographicLatitude, Reflection::PropertyDescriptor::STANDARD);

	// skyParameters.geoLatitude (+0x130 + 0xf4).
	float Lighting::getGeographicLatitude() const
	{
		return skyParameters.geoLatitude;
	}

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

	// Removes existing Sky children and adds the new one.
	void Lighting::replaceSky(Sky* newSky)
	{
		while (Sky* currentSky = findFirstChildOfType<Sky>())
		{
			currentSky->setParent(NULL);
		}

		newSky->setParent(this);
	}

	// Adopts an added Sky and refreshes the views.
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

	// Forgets a removed Sky and refreshes the views.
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

	// Refreshes lighting when the current Sky changes.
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

	G3D::Color3 Lighting::getAmbient() const
	{
		return ambient;
	}

	// initializer strings for ColorShift_Top / ColorShift_Bottom are not recorded in the evidence yet.
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftTop("ColorShift_Top", "Appearance",
	    &Lighting::getColorShiftTop, &Lighting::setColorShiftTop, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_ColorShiftBottom("ColorShift_Bottom", "Appearance",
	    &Lighting::getColorShiftBottom, &Lighting::setColorShiftBottom, Reflection::PropertyDescriptor::STANDARD);
	Reflection::PropDescriptor<Lighting, G3D::Color3> desc_Ambient("Ambient", "Appearance", &Lighting::getAmbient,
	    &Lighting::setAmbient, Reflection::PropertyDescriptor::STANDARD);

	// Sets the top colour shift, then notifies listeners and redraws the views.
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

	// Sets the ambient colour, then notifies listeners and redraws the views.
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

	std::string Lighting::getTimeStr() const
	{
		return boost::posix_time::to_simple_string(timeOfDay);
	}
}
