// Lighting.cpp
// Lighting service, Sky skybox builder, and Sparkles effect.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase.h"
#include "script/ScriptContext.h"
#include "util/Sound.h"
#include "AppDraw/DrawAdorn.h"
#include "RenderLib/TextureProxy.h"
#include "v8tree/ServiceFind.h"
#include "v8datamodel/SpecialShape.h"
#include "v8datamodel/Lighting.h"
#include "v8datamodel/Sky.h"
#include "v8datamodel/Sparkles.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/DebrisService.h"
#include "humanoid/Humanoid.h"
#include "Network/Players.h"
#include "v8datamodel/SpawnLocation.h"
#include "v8datamodel/SpawnerService.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/Seat.h"
#include "v8world/Assembly.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Feature.h"
#include "AppDraw/Draw.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "v8datamodel/GameSettings.h"
#include "reflection/Metadata.h"
#include "v8datamodel/Mouse.h"
#include "v8datamodel/Backpack.h"
#include "tool/DragUtilities.h"
#include "v8datamodel/ScriptMouseCommand.h"
#include "StandardVerbs.h"
#include "tool/DecalTool.h"
#include "v8datamodel/LocalBackpack.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	namespace Soundscape { class SoundId; }
	namespace Reflection
	{
		template<> inline const Type& Type::singleton<TextureId>() { return Type::singleton<ContentId>(); }
		template<> inline const Type& Type::singleton<Soundscape::SoundId>() { return Type::singleton<ContentId>(); }
	}

	char sLighting[] = "Lighting";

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

	namespace LDraw2Lua
	{
		std::string originalAssetFolder(); // 0055c4c0
	}
	// INFERRED: testImage body from the three size-compare throws in 005eaef0 (width, height, channels vs the
	// first image).

	// Loads an image and checks it matches the first face's size and channels.
	static std::string testImage(const std::string& fileName, const G3D::GImage& first)
	{
		G3D::GImage image;
		image.load(fileName);
		if (image.width != first.width)
			throw std::runtime_error("skybox images have different widths");
		if (image.height != first.height)
			throw std::runtime_error("skybox images have different heights");
		if (image.channels != first.channels)
			throw std::runtime_error("skybox images have different numbers of channels");
		return fileName;
	}

	// Builds the G3D sky from the six face images, or a default if that fails.
	G3D::ReferenceCountedPointer<G3D::Sky> Sky::getG3DSky(Sky* sky)
	{
		if (sky)
		{
			try
			{
				std::vector<std::string> storage(6);
				std::string* filenames = &storage[0];
				{
					filenames[0] = ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyFt);
					G3D::GImage image;
					image.load(filenames[0]);
					filenames[1] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyBk), image);
					filenames[2] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyUp), image);
					filenames[3] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyDn), image);
					filenames[4] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyRt), image);
					filenames[5] = testImage(ServiceProvider::create<ContentProvider>(sky)->getFile(sky->skyLf), image);
				}
				std::string directory = LDraw2Lua::originalAssetFolder() + "Sky\\";
				G3D::ReferenceCountedPointer<G3D::Sky> g3d =
				    G3D::Sky::fromFile(NULL, directory, filenames, sky->drawCelestialBodies, 1.0, 1);
				if (g3d.notNull())
					g3d->setNumStars(sky->numStars);
				return g3d;
			}
			catch (const G3D::GImage::Error& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e.reason.c_str());
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_WARNING, e);
			}
		}
		return G3D::Sky::fromFile(
		    NULL, LDraw2Lua::originalAssetFolder() + "Sky\\", "null_plainsky512_*.jpg", true, 1.0, 1);
	}

	char sSky[] = "Sky";

	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyUp(
	    "SkyboxUp", "Appearance", &Sky::skyUp, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyLf(
	    "SkyboxLf", "Appearance", &Sky::skyLf, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyRt(
	    "SkyboxRt", "Appearance", &Sky::skyRt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyBk(
	    "SkyboxBk", "Appearance", &Sky::skyBk, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyFt(
	    "SkyboxFt", "Appearance", &Sky::skyFt, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<TextureId, 1> Sky::prop_SkyDn(
	    "SkyboxDn", "Appearance", &Sky::skyDn, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<int, 1> Sky::prop_StarCount(
	    "StarCount", "Appearance", &Sky::numStars, Reflection::PropertyDescriptor::STANDARD);
	Reflection::BoundProp<bool, 1> Sky::prop_CelestialBodiesShown(
	    "CelestialBodiesShown", "Appearance", &Sky::drawCelestialBodies, Reflection::PropertyDescriptor::STANDARD);

	// Sets default skybox textures, stars and celestial bodies.
	Sky::Sky() : drawCelestialBodies(true), numStars(3000)
	{
		setName("Sky");

		skyUp = ContentId::fromAssets("Sky\\null_plainsky512_up.jpg");
		skyLf = ContentId::fromAssets("Sky\\null_plainsky512_lf.jpg");
		skyRt = ContentId::fromAssets("Sky\\null_plainsky512_rt.jpg");
		skyBk = ContentId::fromAssets("Sky\\null_plainsky512_bk.jpg");
		skyFt = ContentId::fromAssets("Sky\\null_plainsky512_ft.jpg");
		skyDn = ContentId::fromAssets("Sky\\null_plainsky512_dn.jpg");
	}

	char sSparkles[] = "Sparkles";

	Reflection::BoundProp<bool, 1> Sparkles::prop_Enabled(
	    "Enabled", "Data", &Sparkles::enabled, Reflection::PropertyDescriptor::STANDARD);

	Sparkles::Sparkles() : enabled(true)
	{
		setName("Sparkles");
	}

	Sparkles::~Sparkles() {}

	bool Sparkles::askSetParent(const Instance* instance) const
	{
		return dynamic_cast<const PartInstance*>(instance) != 0;
	}

	// Draws sparkles at the parent part's position when enabled.
	void Sparkles::render3dAdorn(Adorn* adorn)
	{
		PartInstance* part = dynamic_cast<PartInstance*>(getParent());
		if (part && enabled)
		{
			adorn->setObjectToWorldMatrix(G3D::CoordinateFrame(part->getCoordinateFrame().translation));
			adorn->sparkle();
		}
	}
}
