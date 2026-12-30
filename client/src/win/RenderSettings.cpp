// RenderSettings.cpp
// CRenderSettings and AuthoringSettings graphics/quality configuration.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CMainFrame.h"
#include "RobloxResource.h"
#include "util/DxUserInput.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "v8tree/ServiceFind.h"
#include "CRenderSettings.h"
#include "RenderLib/SceneManager.h"
#include <GLG3D/DXCaps.h>
#include "Network/NetworkSettings.h"
#include "util/SurfaceType.h"
#include "AuthoringSettings.h"

extern const char sRenderSettings[] = "RenderSettings";

using RBX::Reflection::EnumPropDescriptor;
using RBX::Reflection::PropDescriptor;
using RBX::Reflection::BoundProp;
using RBX::Reflection::PropertyDescriptor;
using RBX::RenderBase::AggregatingSceneManager;

inline int CRenderSettings::getAggregateSize() const
{
	return AggregatingSceneManager::aggregationSize;
}

static EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode> prop_graphicsMode("graphicsMode", "General",
    &CRenderSettings::getGraphicsMode, &CRenderSettings::setGraphicsMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode> prop_frameRateManager(
    "frameRateManager", "General", &CRenderSettings::getFrameRateManagerMode, &CRenderSettings::setFrameRateManagerMode,
    PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode> prop_bevels(
    "Bevels", "General", &CRenderSettings::getBevelMode, &CRenderSettings::setBevelMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode> prop_shadow("Shadow", "General",
    &CRenderSettings::getShadowMode, &CRenderSettings::setShadowMode, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode> prop_antialiasing("Antialiasing",
    "General", &CRenderSettings::getAntialiasingMode, &CRenderSettings::setAntialiasingMode,
    PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_windowSize("WindowSize", "Screen",
    &CRenderSettings::getWindowSize, &CRenderSettings::setWindowSize, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_fullscreenSize("FullscreenSize", "Screen",
    &CRenderSettings::getFullscreenSize, &CRenderSettings::setFullscreenSize, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minShadingQuality("minShadingQuality", "Qaulity",
    &CRenderSettings::getMinShadingQuality, &CRenderSettings::setMinShadingQuality, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxShadingQuality("maxShadingQuality", "Qaulity",
    &CRenderSettings::getMaxShadingQuality, &CRenderSettings::setMaxShadingQuality, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minMeshDetail("minMeshDetail", "Qaulity",
    &CRenderSettings::getMinMeshDetail, &CRenderSettings::setMinMeshDetail, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxMeshDetail("maxMeshDetail", "Qaulity",
    &CRenderSettings::getMaxMeshDetail, &CRenderSettings::setMaxMeshDetail, PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_aggregateSize("_AggregateSize", "Performance",
    &CRenderSettings::getAggregateSize, &CRenderSettings::setAggregateSize, PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples> prop_aaSamples("AASamples", "Qaulity",
    &CRenderSettings::getAASamples, &CRenderSettings::setAASamples, PropertyDescriptor::STANDARD);
BoundProp<bool, 1> prop_delaySwapBuffer(
    "delaySwapBuffer", "Performance", &CRenderSettings::delaySwapBuffer, PropertyDescriptor::STANDARD);
static BoundProp<std::string, 1> prop_profileName(
    "profileName", "Qaulity", &CRenderSettings::profileName, PropertyDescriptor::STREAMING);

// Default full-screen size by video memory, constructed in place in the constructor below.
static G3D::Vector2int16 defaultFullscreenSize()
{
	if (static_cast<unsigned int>(G3D::DXCaps::videoMemorySize()) >= 16000000)
		return G3D::Vector2int16(1024, 768);
	else
		return G3D::Vector2int16(800, 600);
}

CRenderSettings::CRenderSettings()
    : graphicsMode(AutoGraphicsMode),
      bevelMode(BevelModeAuto),
      antialiasingMode(AntialiasingOff),
      shadowMode(ShadowModeAuto),
      frameRateManagerMode(FrameRateManagerAuto),
      minShadingQuality(defaultShadingQuality),
      maxShadingQuality(defaultShadingQuality),
      minMeshDetail(defaultMeshDetail),
      maxMeshDetail(defaultMeshDetail),
      delaySwapBuffer(true),
      fullscreenSize(defaultFullscreenSize()),
      windowSize(defaultWindowSize)
{
	setName("Rendering");
	AggregatingSceneManager::aggregationSize = 1;
}

// Sets the graphics mode and notifies.
void CRenderSettings::setGraphicsMode(GraphicsMode value)
{
	if (value != graphicsMode)
	{
		graphicsMode = value;
		raisePropertyChanged(prop_graphicsMode);
	}
}

// Sets the bevel mode and notifies.
void CRenderSettings::setBevelMode(BevelMode value)
{
	if (value != bevelMode)
	{
		bevelMode = value;
		raisePropertyChanged(prop_bevels);
	}
}

// Sets the antialiasing mode and notifies.
void CRenderSettings::setAntialiasingMode(AntialiasingMode value)
{
	if (value != antialiasingMode)
	{
		antialiasingMode = value;
		raisePropertyChanged(prop_antialiasing);
	}
}

// Sets the shadow mode and notifies.
void CRenderSettings::setShadowMode(ShadowMode value)
{
	if (value != shadowMode)
	{
		shadowMode = value;
		raisePropertyChanged(prop_shadow);
	}
}

// INFERRED name.
static const char* currentProfileName = "profiled5";

// INFERRED: the name (declared in CRenderSettings.h).
void CRenderSettings::checkProfile(bool force)
{
	if (force || profileName != currentProfileName)
	{
		setMaxMeshDetail(100.0f);
		setMinMeshDetail(100.0f);
		setMaxMeshDetail(100.0f);
		setMaxShadingQuality(100.0f);
		setMinShadingQuality(100.0f);
		setMaxShadingQuality(100.0f);
		prop_profileName.setValue(this, currentProfileName);
	}
}

// Sets the frame rate manager mode and notifies.
void CRenderSettings::setFrameRateManagerMode(FrameRateManagerMode value)
{
	if (value != frameRateManagerMode)
	{
		frameRateManagerMode = value;
		raisePropertyChanged(prop_frameRateManager);
	}
}

// Sets the antialiasing sample count and notifies.
void CRenderSettings::setAASamples(AASamples value)
{
	if (value != aaSamples)
	{
		aaSamples = value;
		raisePropertyChanged(prop_aaSamples);
	}
}

// Sets the fullscreen resolution and notifies.
void CRenderSettings::setFullscreenSize(G3D::Vector2int16 value)
{
	if (value != fullscreenSize)
	{
		fullscreenSize = value;
		raisePropertyChanged(prop_fullscreenSize);
	}
}

// Sets the window size and notifies.
void CRenderSettings::setWindowSize(G3D::Vector2int16 value)
{
	if (value != windowSize)
	{
		windowSize = value;
		raisePropertyChanged(prop_windowSize);
	}
}

// Sets chunk aggregate size, clamped to 1..1000.
void CRenderSettings::setAggregateSize(int value)
{
	value = std::min(1000, std::max(1, value));
	if (value != AggregatingSceneManager::aggregationSize)
	{
		AggregatingSceneManager::aggregationSize = value;
		raisePropertyChanged(prop_aggregateSize);
	}
}

// Sets minimum shading quality, raising the maximum if needed.
void CRenderSettings::setMinShadingQuality(float value)
{
	if (value > maxShadingQuality)
		setMaxShadingQuality(value);
	value = std::min(maxShadingQuality, value);
	value = std::max(0.0f, value);
	if (value != minShadingQuality)
	{
		minShadingQuality = value;
		raisePropertyChanged(prop_minShadingQuality);
	}
}

// Sets maximum shading quality, lowering the minimum if needed.
void CRenderSettings::setMaxShadingQuality(float value)
{
	if (value < minShadingQuality)
		setMinShadingQuality(value);
	value = std::max(minShadingQuality, value);
	value = std::min(100.0f, value);
	if (value != maxShadingQuality)
	{
		maxShadingQuality = value;
		raisePropertyChanged(prop_maxShadingQuality);
	}
}

// Sets minimum mesh detail, not above the maximum.
void CRenderSettings::setMinMeshDetail(float value)
{
	value = std::min(maxMeshDetail, std::max(0.0f, value));
	if (value != minMeshDetail)
	{
		minMeshDetail = value;
		raisePropertyChanged(prop_minMeshDetail);
	}
}

// Sets maximum mesh detail, between the minimum and 100.
void CRenderSettings::setMaxMeshDetail(float value)
{
	value = std::min(100.0f, std::max(minMeshDetail, value));
	if (value != maxMeshDetail)
	{
		maxMeshDetail = value;
		raisePropertyChanged(prop_maxMeshDetail);
	}
}

const float CRenderSettings::defaultShadingQuality = 20.0f;
const float CRenderSettings::defaultMeshDetail = 50.0f;

// INFERRED: field names are guesses.
// The descriptor is an unknown global, so it is declared as an extern.

G3D::Vector2int16 CRenderSettings::getFullscreenSize() const
{
	return fullscreenSize;
}

CRenderSettings::AASamples CRenderSettings::aaSamples = CRenderSettings::NONE;
G3D::Vector2int16 CRenderSettings::defaultWindowSize(800, 600);
CRenderSettings::GraphicsMode CRenderSettings::latchedGraphicsMode;

namespace RBX
{
	namespace Reflection
	{
		// Registers the names of the antialiasing sample count enum.
		template<>
		EnumDesc<CRenderSettings::AASamples>::EnumDesc()
		    : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
		{
			addPair(CRenderSettings::NONE, "None");
			addPair(CRenderSettings::AA4, "4");
			addPair(CRenderSettings::AA8, "8");
		}

		// Registers the names of the graphics mode enum.
		template<>
		EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc()
		    : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
		{
			addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
			addPair(CRenderSettings::OpenGLStable, "OpenGL stable");
			addPair(CRenderSettings::Direct3DExperimental, "Direct3D experimental");
			addPair(CRenderSettings::OpenGLExperimental, "OpenGL experimental");
			addPair(CRenderSettings::NoGraphics, "No Graphics");
		}

		// Registers the names of the frame rate manager mode enum.
		template<>
		EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc()
		    : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
		{
			addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
			addPair(CRenderSettings::FrameRateManagerOn, "On");
			addPair(CRenderSettings::FrameRateManagerOff, "Off");
		}

		// Off is added before On.
		template<>
		EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc()
		    : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
		{
			addPair(CRenderSettings::AntialiasingAuto, "Automatic");
			addPair(CRenderSettings::AntialiasingOff, "Off");
			addPair(CRenderSettings::AntialiasingOn, "On");
		}

		// Registers the names of the bevel mode enum.
		template<>
		EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
		{
			addPair(CRenderSettings::BevelModeAuto, "Automatic");
			addPair(CRenderSettings::BevelModeOn, "On");
			addPair(CRenderSettings::BevelModeOff, "Off");
		}

		// Registers the names of the shadow mode enum.
		template<>
		EnumDesc<CRenderSettings::ShadowMode>::EnumDesc()
		    : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
		{
			addPair(CRenderSettings::ShadowModeAuto, "Automatic");
			addPair(CRenderSettings::ShadowModeOn, "On");
			addPair(CRenderSettings::ShadowModeOff, "Off");
		}

		// Registers the names of the surface type enum.
		template<>
		EnumDesc<SurfaceType>::EnumDesc() : EnumDescriptor("SurfaceType", typeid(SurfaceType))
		{
			addPair(NO_SURFACE, "Smooth");
			addPair(GLUE, "Glue");
			addPair(WELD, "Weld");
			addPair(STUDS, "Studs");
			addPair(INLET, "Inlet");
			addLegacyName("Spawn", NO_SURFACE);
			addPair(ROTATE, "Hinge");
			addPair(ROTATE_V, "Motor");
			addPair(ROTATE_P, "SteppingMotor");
			addLegacyName("Bumps", GLUE);
		}
	}

	namespace Stats
	{
		template class TypedStatsItem<int>;
	}

	namespace Reflection
	{
		// INFERRED: the enum is looked up through enumDescPtr with Name::lookup(const char*).

		// Loads an antialiasing sample enum from XML as a name or number.
		template<>
		void EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples>::readValue(
		    DescribedBase* instance, const XmlElement* element, IReferenceBinder& binder) const
		{
			CRenderSettings::AASamples val;
			if (!element->isXsiNil())
			{
				if (element->isValueType<std::string>())
				{
					std::string text;
					if (element->getValue(text))
					{
						if (static_cast<const EnumDesc<CRenderSettings::AASamples>*>(enumDescPtr)
						        ->convertToValue(Name::lookup(text.c_str()), val))
						{
							setValue(instance, val);
							return;
						}

						if (text.size() == 0)
						{
							if (setIndexValue(instance, 0))
								return;
						}
					}
				}

				int value;
				if (element->getValue(value))
					setValue(instance, (CRenderSettings::AASamples)value);
			}
		}
	}
}

extern const char sAuthoringSettings[] = "Authoring";

namespace RBX
{
	namespace Reflection
	{
		template<>
		inline bool TypedPropertyDescriptor<bool>::equalValues(const DescribedBase* a, const DescribedBase* b) const
		{
			return getValue(a) == getValue(b);
		}
	}
} // namespace RBX

AuthoringSettings::AuthoringSettings() : showDepricatedObjects(false), showPreliminaryObjects(true) {}

static RBX::Reflection::BoundProp<bool, 1> prop_ShowDepricatedObjects("ShowDepricatedObjects", "Browsing",
    &AuthoringSettings::showDepricatedObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

// INFERRED: object name (not in the binary).
static RBX::Reflection::BoundProp<bool, 1> prop_ShowPreliminaryObjects("ShowPreliminaryObjects", "Browsing",
    &AuthoringSettings::showPreliminaryObjects, RBX::Reflection::PropertyDescriptor::STANDARD);

template<>
inline RBX::Reflection::MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator& RBX::Reflection::
    MemberDescriptorContainer<RBX::Reflection::PropertyDescriptor>::Iterator::operator++()
{
	++iter;
	return *this;
}
