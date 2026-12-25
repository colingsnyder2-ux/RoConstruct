// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "CRenderSettings.h"
#include <GLG3D/DXCaps.h>
#include "Network/NetworkSettings.h"
#include "util/SurfaceType.h"
#include "RenderStatsItem2008/RenderStatsItem2008.h"

namespace RBX
{
	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing)
		{
			boost::shared_ptr<Class> item = Creatable<Instance>::create<Class>();
			item->setParent(GlobalSettings::singleton().get());
		}
		return *static_cast<Class*>(sing);
	}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

} // namespace RBX

using RBX::Reflection::EnumPropDescriptor;
using RBX::Reflection::PropDescriptor;
using RBX::Reflection::BoundProp;
using RBX::Reflection::PropertyDescriptor;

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
	if ((unsigned int)G3D::DXCaps::videoMemorySize() >= 16000000)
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
	aggregateSize = 1;
}

void CRenderSettings::setGraphicsMode(GraphicsMode value)
{
	if (value != graphicsMode)
	{
		graphicsMode = value;
		raisePropertyChanged(prop_graphicsMode);
	}
}

void CRenderSettings::setBevelMode(BevelMode value)
{
	if (value != bevelMode)
	{
		bevelMode = value;
		raisePropertyChanged(prop_bevels);
	}
}

void CRenderSettings::setAntialiasingMode(AntialiasingMode value)
{
	if (value != antialiasingMode)
	{
		antialiasingMode = value;
		raisePropertyChanged(prop_antialiasing);
	}
}

void CRenderSettings::setShadowMode(ShadowMode value)
{
	if (value != shadowMode)
	{
		shadowMode = value;
		raisePropertyChanged(prop_shadow);
	}
}

// INFERRED name; original 009317fc, a data-initialized pointer to "profiled5" (2007 analog:
static const char* currentProfileName = "profiled5";

// 2007 analog FUN_0044d1b0; prop_profileName.getset +0x18 is 0096d52c. INFERRED: the name (declared in CRenderSettings.h).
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

// INFERRED: the name. GUARDED: CRenderSettings.h (not owned here) needs the declaration

void CRenderSettings::setFrameRateManagerMode(FrameRateManagerMode value)
{
	if (value != frameRateManagerMode)
	{
		frameRateManagerMode = value;
		raisePropertyChanged(prop_frameRateManager);
	}
}

void CRenderSettings::setAASamples(AASamples value)
{
	if (value != aaSamples)
	{
		aaSamples = value;
		raisePropertyChanged(prop_aaSamples);
	}
}

void CRenderSettings::setFullscreenSize(G3D::Vector2int16 value)
{
	if (value != fullscreenSize)
	{
		fullscreenSize = value;
		raisePropertyChanged(prop_fullscreenSize);
	}
}

void CRenderSettings::setWindowSize(G3D::Vector2int16 value)
{
	if (value != windowSize)
	{
		windowSize = value;
		raisePropertyChanged(prop_windowSize);
	}
}

void CRenderSettings::setAggregateSize(int value)
{
	value = std::min(1000, std::max(1, value));
	if (value != aggregateSize)
	{
		aggregateSize = value;
		raisePropertyChanged(prop_aggregateSize);
	}
}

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

void CRenderSettings::setMinMeshDetail(float value)
{
	value = std::min(maxMeshDetail, std::max(0.0f, value));
	if (value != minMeshDetail)
	{
		minMeshDetail = value;
		raisePropertyChanged(prop_minMeshDetail);
	}
}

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

template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AASamples> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AntialiasingMode> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::BevelMode> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::FrameRateManagerMode> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::GraphicsMode> > >;
template class std::_Container_base_aux_alloc_real<
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::ShadowMode> > >;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AASamples, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AASamples> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AntialiasingMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AntialiasingMode> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::BevelMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::BevelMode> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::FrameRateManagerMode,
    std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::FrameRateManagerMode> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::GraphicsMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::GraphicsMode> >, 0>;
template class std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::ShadowMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::ShadowMode> >, 0>;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AASamples, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AASamples> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AntialiasingMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AntialiasingMode> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::BevelMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::BevelMode> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::FrameRateManagerMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::FrameRateManagerMode> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::GraphicsMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::GraphicsMode> >, 0> >;
template class std::_Tree<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::ShadowMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::ShadowMode> >, 0> >;
template class std::_Vector_val<RBX::Reflection::EnumDescriptor::Item const*,
    std::allocator<RBX::Reflection::EnumDescriptor::Item const*> >;
template class std::_Vector_val<enum CRenderSettings::AASamples, std::allocator<enum CRenderSettings::AASamples> >;
template class std::_Vector_val<enum CRenderSettings::AntialiasingMode,
    std::allocator<enum CRenderSettings::AntialiasingMode> >;
template class std::_Vector_val<enum CRenderSettings::BevelMode, std::allocator<enum CRenderSettings::BevelMode> >;
template class std::_Vector_val<enum CRenderSettings::FrameRateManagerMode,
    std::allocator<enum CRenderSettings::FrameRateManagerMode> >;
template class std::_Vector_val<enum CRenderSettings::GraphicsMode,
    std::allocator<enum CRenderSettings::GraphicsMode> >;
template class std::_Vector_val<enum CRenderSettings::ShadowMode, std::allocator<enum CRenderSettings::ShadowMode> >;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AASamples, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AASamples> >, 0> >::_Node*>;
template class std::allocator<std::_Tree_nod<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::AntialiasingMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AntialiasingMode> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::BevelMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::BevelMode> >, 0> >::_Node*>;
template class std::allocator<std::_Tree_nod<
    std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::FrameRateManagerMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::FrameRateManagerMode> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::GraphicsMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::GraphicsMode> >, 0> >::_Node*>;
template class std::allocator<
    std::_Tree_nod<std::_Tmap_traits<RBX::Name const*, enum CRenderSettings::ShadowMode, std::less<RBX::Name const*>,
        std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::ShadowMode> >, 0> >::_Node*>;
template class std::map<RBX::Name const*, enum CRenderSettings::AASamples, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AASamples> > >;
template class std::map<RBX::Name const*, enum CRenderSettings::AntialiasingMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::AntialiasingMode> > >;
template class std::map<RBX::Name const*, enum CRenderSettings::BevelMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::BevelMode> > >;
template class std::map<RBX::Name const*, enum CRenderSettings::FrameRateManagerMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::FrameRateManagerMode> > >;
template class std::map<RBX::Name const*, enum CRenderSettings::GraphicsMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::GraphicsMode> > >;
template class std::map<RBX::Name const*, enum CRenderSettings::ShadowMode, std::less<RBX::Name const*>,
    std::allocator<std::pair<RBX::Name const* const, enum CRenderSettings::ShadowMode> > >;
template class std::vector<enum CRenderSettings::AntialiasingMode,
    std::allocator<enum CRenderSettings::AntialiasingMode> >;
template class std::vector<enum CRenderSettings::FrameRateManagerMode,
    std::allocator<enum CRenderSettings::FrameRateManagerMode> >;
template class std::vector<enum CRenderSettings::GraphicsMode, std::allocator<enum CRenderSettings::GraphicsMode> >;
template class std::vector<enum CRenderSettings::ShadowMode, std::allocator<enum CRenderSettings::ShadowMode> >;

template CRenderSettings& RBX::GlobalSettingsItem<CRenderSettings, sRenderSettings>::singleton();
template class RBX::Reflection::EnumDesc<enum CRenderSettings::AASamples>;
template class RBX::Reflection::EnumDesc<enum CRenderSettings::AntialiasingMode>;
template class RBX::Reflection::EnumDesc<enum CRenderSettings::BevelMode>;
template class RBX::Reflection::EnumDesc<enum CRenderSettings::FrameRateManagerMode>;
template class RBX::Reflection::EnumDesc<enum CRenderSettings::GraphicsMode>;
template class RBX::Reflection::EnumDesc<enum CRenderSettings::ShadowMode>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::AASamples>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::AntialiasingMode>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::BevelMode>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::FrameRateManagerMode>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::GraphicsMode>;
template class RBX::Reflection::TypedPropertyDescriptor<enum CRenderSettings::ShadowMode>;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::AASamples> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::AntialiasingMode> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::BevelMode> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::FrameRateManagerMode> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::GraphicsMode> >;
template class std::_Container_base_aux_alloc_real<std::allocator<enum CRenderSettings::ShadowMode> >;
template class std::_Vector_val<RBX::Name const*, std::allocator<RBX::Name const*> >;
template class std::_Vector_val<std::string, std::allocator<std::string> >;
template class std::_Vector_val<unsigned int, std::allocator<unsigned int> >;
template class std::vector<enum CRenderSettings::AASamples, std::allocator<enum CRenderSettings::AASamples> >;
template class std::vector<enum CRenderSettings::BevelMode, std::allocator<enum CRenderSettings::BevelMode> >;

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AASamples const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AASamples>;

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AntialiasingMode>;

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::BevelMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::BevelMode>;

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::FrameRateManagerMode>;

// ---- merged from CRenderSettings_GraphicsMode.cpp ----
// INFERRED: field names are guesses. The 0x144/0x148 offsets come from the disassembly.
// The descriptor at 0x0096d448 is an unknown global, so it is declared as an extern.
extern "C" char g_0096d448[];

extern "C" void __fastcall fn_00448f40(CRenderSettings* self, int unusedEdx, float value)
{
	float* quality = (float*)((char*)self + 0x144);
	float* maxQuality = (float*)((char*)self + 0x148);

	if (value > *maxQuality)
		self->setMaxShadingQuality(value);

	float v = std::min(*maxQuality, value);
	v = std::max(0.0f, v);

	if (*quality != v)
	{
		*quality = v;
		((RBX::Instance*)self)->raisePropertyChanged(*(RBX::Reflection::PropertyDescriptor*)g_0096d448);
	}
}

// 00448220: explicit instantiation of the class the body at 00448220 stores the vftable of (RTTI identity)

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::GraphicsMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::ShadowMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::ShadowMode>;

G3D::Vector2int16 CRenderSettings::getFullscreenSize() const
{
	return fullscreenSize;
}

CRenderSettings::AASamples CRenderSettings::aaSamples = CRenderSettings::NONE;
G3D::Vector2int16 CRenderSettings::defaultWindowSize(800, 600);
int CRenderSettings::aggregateSize = 40;

namespace RBX
{
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D()
	{
	}

	template FactoryProduct<CRenderSettings, GlobalSettings::Item, sRenderSettings>::FactoryProduct();
	template NetworkSettings& GlobalSettingsItem<NetworkSettings, sNetworkSettings>::singleton();
}

DEVMODEA* findDisplayMode(DEVMODEA* volatile result, const char* deviceName, int pixels)
{
	DEVMODEA* const pbest = result;
	DEVMODEA mode;
	memset(&mode, 0, sizeof(mode));
	mode.dmSize = sizeof(DEVMODEA);
	if (!EnumDisplaySettingsExA(deviceName, ((DWORD)-1), &mode, 0))
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_ERROR, "EnumDisplaySettings failed. GetLastError() == %d", GetLastError());
	double aspect = (double)mode.dmPelsWidth / (double)mode.dmPelsHeight;
	(*pbest) = mode;
	DWORD i = 0;
	while (EnumDisplaySettingsExA(deviceName, i, &mode, 0))
	{
		++i;
		if (fabs(aspect - (double)mode.dmPelsWidth / (double)mode.dmPelsHeight) * (1.0 / aspect) <= 0.1 &&
		    (*pbest).dmBitsPerPel == mode.dmBitsPerPel && (*pbest).dmDisplayFrequency == mode.dmDisplayFrequency &&
		    abs(pixels - (int)(mode.dmPelsWidth * mode.dmPelsHeight)) <
		        abs(pixels - (int)((*pbest).dmPelsWidth * (*pbest).dmPelsHeight)))
			(*pbest) = mode;
	}
	(*pbest).dmFields = 0x00080000L | 0x00100000L;
	return pbest;
}

// ---- merged from CRenderSettingsSingletonState.cpp ----
namespace RBX
{
	template<>
	GlobalSettingsItem<CRenderSettings, sRenderSettings>* GlobalSettingsItem<CRenderSettings, sRenderSettings>::sing =
	    NULL;
}

// ---- merged from EnumDescriptorsCRenderSettings.cpp ----
namespace RBX
{
	namespace Reflection
	{
		// 00447060
		template<>
		EnumDesc<CRenderSettings::AASamples>::EnumDesc()
		    : EnumDescriptor("AASamples", typeid(CRenderSettings::AASamples))
		{
			addPair(CRenderSettings::NONE, "None");
			addPair(CRenderSettings::AA4, "4");
			addPair(CRenderSettings::AA8, "8");
		}

		// 004471e0
		template<>
		EnumDesc<CRenderSettings::GraphicsMode>::EnumDesc()
		    : EnumDescriptor("GraphicsMode", typeid(CRenderSettings::GraphicsMode))
		{
			addPair(CRenderSettings::AutoGraphicsMode, "Automatic");
			addPair(CRenderSettings::Direct3D11, "OpenGL stable");
			addPair(CRenderSettings::Direct3D9, "Direct3D experimental");
			addPair(CRenderSettings::OpenGL, "OpenGL experimental");
			addPair(CRenderSettings::NoGraphics, "No Graphics");
		}

		// 00447380
		template<>
		EnumDesc<CRenderSettings::FrameRateManagerMode>::EnumDesc()
		    : EnumDescriptor("Framerate Manager", typeid(CRenderSettings::FrameRateManagerMode))
		{
			addPair(CRenderSettings::FrameRateManagerAuto, "Automatic");
			addPair(CRenderSettings::FrameRateManagerOn, "On");
			addPair(CRenderSettings::FrameRateManagerOff, "Off");
		}

		// 00447500: Off is added before On.
		template<>
		EnumDesc<CRenderSettings::AntialiasingMode>::EnumDesc()
		    : EnumDescriptor("Antialiasing", typeid(CRenderSettings::AntialiasingMode))
		{
			addPair(CRenderSettings::AntialiasingAuto, "Automatic");
			addPair(CRenderSettings::AntialiasingOff, "Off");
			addPair(CRenderSettings::AntialiasingOn, "On");
		}

		// 00447680
		template<>
		EnumDesc<CRenderSettings::BevelMode>::EnumDesc() : EnumDescriptor("Bevels", typeid(CRenderSettings::BevelMode))
		{
			addPair(CRenderSettings::BevelModeAuto, "Automatic");
			addPair(CRenderSettings::BevelModeOn, "On");
			addPair(CRenderSettings::BevelModeOff, "Off");
		}

		// 00447800
		template<>
		EnumDesc<CRenderSettings::ShadowMode>::EnumDesc()
		    : EnumDescriptor("Shadow", typeid(CRenderSettings::ShadowMode))
		{
			addPair(CRenderSettings::ShadowModeAuto, "Automatic");
			addPair(CRenderSettings::ShadowModeOn, "On");
			addPair(CRenderSettings::ShadowModeOff, "Off");
		}

		// 0064d750
		template<>
		EnumDesc<SurfaceType>::EnumDesc() : EnumDescriptor("SurfaceType", typeid(SurfaceType))
		{
			addPair(NO_SURFACE, "Smooth");
			addPair(GLUE, "Glue");
			addPair(WELD, "Weld");
			addPair(STUDS, "Studs");
			addPair(INLET, "Inlet");
			addPair(SPAWN_deprecated, "Spawn");
			addPair(ROTATE, "Hinge");
			addPair(ROTATE_V, "Motor");
			addPair(ROTATE_P, "SteppingMotor");
			addLegacyName("Bumps", GLUE);
		}

	}
}

// Without the RenderStatsItem constructor (it needs CRobloxWnd::RenderStatsItem in CRobloxView.h) the bound-item
// instances it uses are requested explicitly; in the pending build they are implicit instances of the constructor's
// createBoundChildItem<G3D::Stopwatch> / <int> calls.
namespace RBX
{
	namespace Stats
	{
		template class TypedStatsItem<G3D::Stopwatch>; // vtable 0081a08c, ctor 0045ecc0, update 0045ee30
		template class TypedStatsItem<int>;            // vtable 0081a154, ctor 0045eef0, update 0045eff0
		template Item* Item::createBoundChildItem<G3D::Stopwatch>(const char*, const G3D::Stopwatch&); // 0045f120
		template Item* Item::createBoundChildItem<int>(const char*, const int&);                       // 0045f230
	}

	template boost::shared_ptr<Stats::TypedStatsItem<G3D::Stopwatch> > Creatable<Instance>::create<
	    Stats::TypedStatsItem<G3D::Stopwatch>, const G3D::Stopwatch*>(const G3D::Stopwatch*); // 0045f020
	template boost::shared_ptr<Stats::TypedStatsItem<int> > Creatable<Instance>::create<Stats::TypedStatsItem<int>,
	    const int*>(const int*); // 0045f0a0
}

template class boost::_bi::list1<boost::_bi::value<G3D::Stopwatch const*> >;
template class boost::_bi::list1<boost::_bi::value<int const*> >;
template class boost::_bi::value<G3D::Stopwatch const*>;
template class boost::_bi::value<int const*>;
template class boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >;
template class boost::function0<int, std::allocator<boost::function_base> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >;
template class boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >;

// ---- merged from EnumPropDescriptorCRenderSettingsMethods.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::GraphicsMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::BevelMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::BevelMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::BevelMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::ShadowMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::ShadowMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::ShadowMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AASamples const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,
    enum CRenderSettings::AASamples>::EnumPropDescriptor(char const*, char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::AASamples const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

// INFERRED: MSVCR90 import (called via indirect [0x802890]); not declared by the headers used here.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is std::vector<T*>::resize(n, val) with MSVC 2008 checked iterators.
// Layout: +0 proxy/container, +0xc _Myfirst, +0x10 _Mylast.
struct VecIter
{
	void* proxy;
	int* ptr;
};

struct PtrVector
{
	void* proxy; // +0
	int pad[2];  // +4, +8
	int* first;  // +0xc
	int* last;   // +0x10
};

extern "C" int __fastcall fn_004c7a90(void* self, int unusedEdx, int a1, int a2, int a3, int a4);
// INFERRED: iterator operator+(ptrdiff_t)
extern "C" VecIter* __fastcall fn_0064a900(VecIter* self, int unusedEdx, VecIter* ret, int n);
// INFERRED: vector::erase(first, last)
extern "C" void __fastcall fn_00445dc0(PtrVector* self, int unusedEdx, VecIter* ret, VecIter f, VecIter l);

extern "C" void __fastcall fn_004c7d20(PtrVector* self, int unusedEdx, unsigned int newSize, int val)
{
	int* first = self->first;
	int* last = self->last;
	unsigned int size = (unsigned int)(last - first);

	if (newSize > size)
	{
		if (first > last)
			_invalid_parameter_noinfo();
		fn_004c7a90(
		    self, 0, (int)self->proxy, (int)last, (int)(newSize - (unsigned int)(self->last - self->first)), (int)&val);
		return;
	}
	if (newSize < size)
	{
		if (first > last)
			_invalid_parameter_noinfo();
		void* proxy = self->proxy;
		int* b = self->first;
		if (b > self->last)
			_invalid_parameter_noinfo();
		VecIter it;
		it.proxy = self->proxy;
		it.ptr = b;
		VecIter tmp;
		VecIter* r = fn_0064a900(&it, 0, &tmp, (int)newSize);
		VecIter lastIt;
		lastIt.proxy = proxy;
		lastIt.ptr = last;
		VecIter out;
		fn_00445dc0(self, 0, &out, *r, lastIt);
	}
}

// INFERRED: boost::multi_index::detail::ordered_index_node_impl::restore (+ inlined link).
struct Local_004c9930_Node;

struct Local_004c9930_ParentRef
{
	unsigned int* r;

	operator Local_004c9930_Node*() const { return (Local_004c9930_Node*)(*r & ~1u); }

	Local_004c9930_ParentRef& operator=(Local_004c9930_Node* p)
	{
		*r = (unsigned int)p | (*r & 1u);
		return *this;
	}
};

struct Local_004c9930_Node
{
	unsigned int parentcolor_;
	Local_004c9930_Node* left_;
	Local_004c9930_Node* right_;

	Local_004c9930_ParentRef parent()
	{
		Local_004c9930_ParentRef p;
		p.r = &parentcolor_;
		return p;
	}

	Local_004c9930_Node*& left() { return left_; }

	Local_004c9930_Node*& right() { return right_; }
};

extern "C" void fn_004c6710(Local_004c9930_Node*& x);
extern "C" void fn_004c6870(Local_004c9930_Node* x, Local_004c9930_ParentRef root);

static inline void link_node(
    Local_004c9930_Node* x, bool to_right, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
	if (!to_right)
	{
		position->left() = x;
		if (position == header)
		{
			header->parent() = x;
			header->right() = x;
		}
		else if (position == header->left())
		{
			header->left() = x;
		}
	}
	else
	{
		position->right() = x;
		if (position == header->right())
		{
			header->right() = x;
		}
	}
	x->parent() = position;
	x->left() = 0;
	x->right() = 0;
	fn_004c6870(x, header->parent());
}

extern "C" void fn_004c9930(Local_004c9930_Node* x, Local_004c9930_Node* position, Local_004c9930_Node* header)
{
	if (position->left() == 0 || position->left() == header)
	{
		link_node(x, false, position, header);
	}
	else
	{
		fn_004c6710(position);
		link_node(x, true, position, header);
	}
}

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::FrameRateManagerMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AntialiasingMode>;

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::GraphicsMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::BevelMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::ShadowMode>;
template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings, enum CRenderSettings::AASamples>;

namespace RBX
{
	template<typename Class, typename DerivedClass, const char* ClassName>
	DescribedCreatable<Class, DerivedClass, ClassName>::DescribedCreatable()
	{
	}

	template DescribedCreatable<CRenderSettings, GlobalSettings::Item, sRenderSettings>::DescribedCreatable();
}
