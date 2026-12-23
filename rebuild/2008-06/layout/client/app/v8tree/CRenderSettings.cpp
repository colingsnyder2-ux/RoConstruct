// =============================================================================
// CRenderSettings.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/CRenderSettings.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.

#include "CRenderSettings.h"
#include "reflection/enumconverter.h"
#include <GLG3D/DXCaps.h>
#include <boost/thread/recursive_mutex.hpp>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include <algorithm>

namespace RBX
{

	template<typename Class, const char* ClassName>
	Class& GlobalSettingsItem<Class, ClassName>::singleton()
	{
		boost::recursive_mutex::scoped_lock lock(GlobalSettings::mutex);
		if (!sing) {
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

static EnumPropDescriptor<CRenderSettings, CRenderSettings::GraphicsMode> prop_graphicsMode(
	"graphicsMode",
	"General",
	&CRenderSettings::getGraphicsMode,
	&CRenderSettings::setGraphicsMode,
	PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::FrameRateManagerMode> prop_frameRateManager(
	"frameRateManager",
	"General",
	&CRenderSettings::getFrameRateManagerMode,
	&CRenderSettings::setFrameRateManagerMode,
	PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::BevelMode> prop_bevels(
	"Bevels",
	"General",
	&CRenderSettings::getBevelMode,
	&CRenderSettings::setBevelMode,
	PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::ShadowMode> prop_shadow(
	"Shadow",
	"General",
	&CRenderSettings::getShadowMode,
	&CRenderSettings::setShadowMode,
	PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AntialiasingMode> prop_antialiasing(
	"Antialiasing",
	"General",
	&CRenderSettings::getAntialiasingMode,
	&CRenderSettings::setAntialiasingMode,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_windowSize(
	"WindowSize",
	"Screen",
	&CRenderSettings::getWindowSize,
	&CRenderSettings::setWindowSize,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, G3D::Vector2int16> prop_fullscreenSize(
	"FullscreenSize",
	"Screen",
	&CRenderSettings::getFullscreenSize,
	&CRenderSettings::setFullscreenSize,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minShadingQuality(
	"minShadingQuality",
	"Qaulity",
	&CRenderSettings::getMinShadingQuality,
	&CRenderSettings::setMinShadingQuality,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxShadingQuality(
	"maxShadingQuality",
	"Qaulity",
	&CRenderSettings::getMaxShadingQuality,
	&CRenderSettings::setMaxShadingQuality,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_minMeshDetail(
	"minMeshDetail",
	"Qaulity",
	&CRenderSettings::getMinMeshDetail,
	&CRenderSettings::setMinMeshDetail,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_maxMeshDetail(
	"maxMeshDetail",
	"Qaulity",
	&CRenderSettings::getMaxMeshDetail,
	&CRenderSettings::setMaxMeshDetail,
	PropertyDescriptor::STANDARD);
static PropDescriptor<CRenderSettings, float> prop_aggregateSize(
	"_AggregateSize",
	"Performance",
	&CRenderSettings::getAggregateSize,
	&CRenderSettings::setAggregateSize,
	PropertyDescriptor::STANDARD);
static EnumPropDescriptor<CRenderSettings, CRenderSettings::AASamples> prop_aaSamples(
	"AASamples",
	"Qaulity",
	&CRenderSettings::getAASamples,
	&CRenderSettings::setAASamples,
	PropertyDescriptor::STANDARD);
BoundProp<bool, 1> prop_delaySwapBuffer("delaySwapBuffer", "Performance", &CRenderSettings::delaySwapBuffer, PropertyDescriptor::STANDARD);
static BoundProp<std::string, 1> prop_profileName("profileName", "Qaulity", &CRenderSettings::profileName, PropertyDescriptor::STREAMING);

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
	if (value != graphicsMode) {
		graphicsMode = value;
		raisePropertyChanged(prop_graphicsMode);
	}
}

void CRenderSettings::setBevelMode(BevelMode value)
{
	if (value != bevelMode) {
		bevelMode = value;
		raisePropertyChanged(prop_bevels);
	}
}

void CRenderSettings::setAntialiasingMode(AntialiasingMode value)
{
	if (value != antialiasingMode) {
		antialiasingMode = value;
		raisePropertyChanged(prop_antialiasing);
	}
}

void CRenderSettings::setShadowMode(ShadowMode value)
{
	if (value != shadowMode) {
		shadowMode = value;
		raisePropertyChanged(prop_shadow);
	}
}

// INFERRED name; original 009317fc, a data-initialized pointer to "profiled5" (2007 analog:
static const char* currentProfileName = "profiled5";

// 2007 analog FUN_0044d1b0; prop_profileName.getset +0x18 is 0096d52c. INFERRED: the name (declared in CRenderSettings.h).
void CRenderSettings::checkProfile(bool force)
{
	if (force || profileName != currentProfileName) {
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
#ifdef CRENDERSETTINGS_HEADER_DECLARES_LATCHED_GRAPHICS_MODE
extern int nativeStartupMode;   // 0096d358
CRenderSettings::GraphicsMode CRenderSettings::getLatchedGraphicsMode()
{
	if (!nativeStartupMode)
		nativeStartupMode = graphicsMode;
	return (GraphicsMode)nativeStartupMode;
}
#endif

void CRenderSettings::setFrameRateManagerMode(FrameRateManagerMode value)
{
	if (value != frameRateManagerMode) {
		frameRateManagerMode = value;
		raisePropertyChanged(prop_frameRateManager);
	}
}

void CRenderSettings::setAASamples(AASamples value)
{
	if (value != aaSamples) {
		aaSamples = value;
		raisePropertyChanged(prop_aaSamples);
	}
}

void CRenderSettings::setFullscreenSize(G3D::Vector2int16 value)
{
	if (value != fullscreenSize) {
		fullscreenSize = value;
		raisePropertyChanged(prop_fullscreenSize);
	}
}

void CRenderSettings::setWindowSize(G3D::Vector2int16 value)
{
	if (value != windowSize) {
		windowSize = value;
		raisePropertyChanged(prop_windowSize);
	}
}

void CRenderSettings::setAggregateSize(int value)
{
	value = std::min(1000, std::max(1, value));
	if (value != aggregateSize) {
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
	if (value != minShadingQuality) {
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
	if (value != maxShadingQuality) {
		maxShadingQuality = value;
		raisePropertyChanged(prop_maxShadingQuality);
	}
}

void CRenderSettings::setMinMeshDetail(float value)
{
	value = std::min(maxMeshDetail, std::max(0.0f, value));
	if (value != minMeshDetail) {
		minMeshDetail = value;
		raisePropertyChanged(prop_minMeshDetail);
	}
}

void CRenderSettings::setMaxMeshDetail(float value)
{
	value = std::min(100.0f, std::max(minMeshDetail, value));
	if (value != maxMeshDetail) {
		maxMeshDetail = value;
		raisePropertyChanged(prop_maxMeshDetail);
	}
}

const float CRenderSettings::defaultShadingQuality = 20.0f;
const float CRenderSettings::defaultMeshDetail = 50.0f;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AASamples> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AntialiasingMode> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::BevelMode> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::FrameRateManagerMode> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::GraphicsMode> > >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::ShadowMode> > >;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::AASamples,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AASamples> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::AntialiasingMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AntialiasingMode> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::BevelMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::BevelMode> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::FrameRateManagerMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::FrameRateManagerMode> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::GraphicsMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::GraphicsMode> >,0>;
template class std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::ShadowMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::ShadowMode> >,0>;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::AASamples,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AASamples> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::AntialiasingMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::AntialiasingMode> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::BevelMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::BevelMode> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::FrameRateManagerMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::FrameRateManagerMode> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::GraphicsMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::GraphicsMode> >,0> >;
template class std::_Tree<std::_Tmap_traits<RBX::Name const *,enum CRenderSettings::ShadowMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::ShadowMode> >,0> >;
template class std::_Vector_val<RBX::Reflection::EnumDescriptor::Item const *,
    std::allocator<RBX::Reflection::EnumDescriptor::Item const *> >;
template class std::_Vector_val<enum CRenderSettings::AASamples,
    std::allocator<enum CRenderSettings::AASamples> >;
template class std::_Vector_val<enum CRenderSettings::AntialiasingMode,
    std::allocator<enum CRenderSettings::AntialiasingMode> >;
template class std::_Vector_val<enum CRenderSettings::BevelMode,
    std::allocator<enum CRenderSettings::BevelMode> >;
template class std::_Vector_val<enum CRenderSettings::FrameRateManagerMode,
    std::allocator<enum CRenderSettings::FrameRateManagerMode> >;
template class std::_Vector_val<enum CRenderSettings::GraphicsMode,
    std::allocator<enum CRenderSettings::GraphicsMode> >;
template class std::_Vector_val<enum CRenderSettings::ShadowMode,
    std::allocator<enum CRenderSettings::ShadowMode> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::AASamples,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::AASamples> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::AntialiasingMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::AntialiasingMode> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::BevelMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::BevelMode> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::FrameRateManagerMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::FrameRateManagerMode> >,
    0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::GraphicsMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::GraphicsMode> >,0> >::_Node *>;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<RBX::Name const *,
    enum CRenderSettings::ShadowMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::ShadowMode> >,0> >::_Node *>;
template class std::map<RBX::Name const *,enum CRenderSettings::AASamples,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::AASamples> > >;
template class std::map<RBX::Name const *,enum CRenderSettings::AntialiasingMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::AntialiasingMode> > >;
template class std::map<RBX::Name const *,enum CRenderSettings::BevelMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::BevelMode> > >;
template class std::map<RBX::Name const *,enum CRenderSettings::FrameRateManagerMode,
    std::less<RBX::Name const *>,std::allocator<std::pair<RBX::Name const * const,
    enum CRenderSettings::FrameRateManagerMode> > >;
template class std::map<RBX::Name const *,enum CRenderSettings::GraphicsMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::GraphicsMode> > >;
template class std::map<RBX::Name const *,enum CRenderSettings::ShadowMode,std::less<RBX::Name const *>,
    std::allocator<std::pair<RBX::Name const * const,enum CRenderSettings::ShadowMode> > >;
template class std::vector<enum CRenderSettings::AntialiasingMode,
    std::allocator<enum CRenderSettings::AntialiasingMode> >;
template class std::vector<enum CRenderSettings::FrameRateManagerMode,
    std::allocator<enum CRenderSettings::FrameRateManagerMode> >;
template class std::vector<enum CRenderSettings::GraphicsMode,
    std::allocator<enum CRenderSettings::GraphicsMode> >;
template class std::vector<enum CRenderSettings::ShadowMode,
    std::allocator<enum CRenderSettings::ShadowMode> >;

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
template class std::_Vector_val<RBX::Name const *,std::allocator<RBX::Name const *> >;
template class std::_Vector_val<std::string,std::allocator<std::string > >;
template class std::_Vector_val<unsigned int,std::allocator<unsigned int> >;
template class std::vector<enum CRenderSettings::AASamples,std::allocator<enum CRenderSettings::AASamples> >;
template class std::vector<enum CRenderSettings::BevelMode,std::allocator<enum CRenderSettings::BevelMode> >;

// ---- merged from CRenderSettings_AASamples.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AASamples (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AASamples const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AASamples),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AASamples (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AASamples const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AASamples>;

// ---- merged from CRenderSettings_AntialiasingMode.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::AntialiasingMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::AntialiasingMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::AntialiasingMode>;

// ---- merged from CRenderSettings_BevelMode.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::BevelMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::BevelMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::BevelMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::BevelMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::BevelMode>;

// ---- merged from CRenderSettings_FrameRateManagerMode.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::FrameRateManagerMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::FrameRateManagerMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::FrameRateManagerMode>;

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

    if (*quality != v) {
        *quality = v;
        ((RBX::Instance*)self)->raisePropertyChanged(
            *(RBX::Reflection::PropertyDescriptor*)g_0096d448);
    }
}

// 00448220: explicit instantiation of the class the body at 00448220 stores the vftable of (RTTI identity)

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>;
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)() const, void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode), RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::GraphicsMode>::EnumPropDescriptor(char const*, char const*, CRenderSettings::GraphicsMode (CRenderSettings::*)(), void (CRenderSettings::*)(CRenderSettings::GraphicsMode const&), RBX::Reflection::PropertyDescriptor::Functionality);

// ---- merged from CRenderSettings_ShadowMode.cpp ----
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)() const,
    void (CRenderSettings::*)(CRenderSettings::ShadowMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::ShadowMode),
    RBX::Reflection::PropertyDescriptor::Functionality);
template RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>::EnumPropDescriptor(
    char const*,
    char const*,
    CRenderSettings::ShadowMode (CRenderSettings::*)(),
    void (CRenderSettings::*)(CRenderSettings::ShadowMode const&),
    RBX::Reflection::PropertyDescriptor::Functionality);

template class RBX::Reflection::EnumPropDescriptor<class CRenderSettings,enum CRenderSettings::ShadowMode>;

// ---- merged from CRenderSettings_getFullscreenSize.cpp ----
G3D::Vector2int16 CRenderSettings::getFullscreenSize() const
{
    return fullscreenSize;
}
