// =============================================================================
// ToolsPart.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ToolsPart.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/ToolsPart.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ModelInstance.h"
#include "StandardVerbs.h"
#include "util/Sound.h"

namespace RBX {
char sFillTool[] = "Fill";
char sDropperTool[] = "Dropper";
char sModelSetPrimaryPartTool[] = "ModelSetPrimaryPart";
void recordCameraHistory(const char*, const Instance*);

const std::string FillTool::getCursorName() const { return "FillCursor"; }
MouseCommand* FillTool::isSticky() const { return new FillTool(workspace); }
const std::string DropperTool::getCursorName() const { return "DropperCursor"; }

MouseCommand* FillTool::onMouseDown(const UIEvent& input)
{
    if (PartInstance* part = getPart(input, NULL)) {
        part->setColor(color.get());
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(SPLAT_SOUND);
        recordCameraHistory(getName().c_str(), workspace);
        workspace->getDataState().setDirty(true);
    }
    return NULL;
}

void FillToolColor::set(const BrickColor& value)
{
    if (color != value) {
        color = value;
        raise(value);
    }
}

MouseCommand* DropperTool::onMouseDown(const UIEvent& input)
{
    if (PartInstance* part = getPart(input, NULL)) {
        FillTool::color.set(part->getColor());
        ServiceProvider::create<Soundscape::SoundService>(workspace)->playSound(CLICK_SOUND);
    }
    return NULL;
}

MouseCommand* ModelSetPrimaryPartTool::onMouseDown(const UIEvent& input)
{
    if (PartInstance* part = getPart(input, NULL))
        if (ModelInstance* model = dynamic_cast<ModelInstance*>(part->getTopLevelPVParent()))
            model->setPrimaryPart(part);
    return NULL;
}

template<> const Name& Named<PartTool, sFillTool>::getName() const { return NativeToolName<FillTool>::get(); }
template<> const Name& Named<PartTool, sDropperTool>::getName() const { return NativeToolName<DropperTool>::get(); }
template<> const Name& Named<PartTool, sModelSetPrimaryPartTool>::getName() const { return NativeToolName<ModelSetPrimaryPartTool>::get(); }
}

namespace RBX {
FillToolColor::FillToolColor() {}
FillToolColor FillTool::color;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Listener<RBX::FillToolColor,RBX::BrickColor> *> >;

// 2008-06 util/Sound.cpp reflection statics: dynamic initializers 007f5220, 007f5250, 007f5280 (SoundService),
// 007f5450, 007f5480, 007f54b0, 007f54e0 (SoundChannel).  Object names from the 2007 donor util/Sound.cpp; name
// strings, members, callbacks and flags read from the 2008 initializers (all three SoundService props push 5).
namespace RBX {
	namespace Soundscape {
		Reflection::BoundProp<float, 1> SoundService::prop_dopplerscale("DopplerScale", "Data", &SoundService::dopplerscale, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_distancefactor("DistanceFactor", "Data", &SoundService::distancefactor, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_rolloffscale("RolloffScale", "Data", &SoundService::rolloffscale, &SoundService::on3DSettingChanged, Reflection::PropertyDescriptor::STANDARD);

		Reflection::BoundProp<bool, 1> SoundChannel::sound_desc_playOnRemove("PlayOnRemove", "Behavior", &SoundChannel::playOnRemove, Reflection::PropertyDescriptor::STANDARD);
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_playFunction(&SoundChannel::play, "Play", Reflection::FunctionDescriptor::NeedTrustedCaller);
	}
	// 007f54b0: registry decorated name ??__EpauseFunction@RBX@@YAXXZ puts the 2008 Pause descriptor in namespace RBX
	// (the 2007 donor's Soundscape-scope sound_pauseFunction name does not occur in the 2008 image).
	static Reflection::BoundFuncDesc<Soundscape::SoundChannel, void(void), 0> pauseFunction(&Soundscape::SoundChannel::pause, "Pause", Reflection::FunctionDescriptor::NeedTrustedCaller);
	namespace Soundscape {
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_stopFunction(&SoundChannel::stop, "Stop", Reflection::FunctionDescriptor::NeedTrustedCaller);
	}
}
