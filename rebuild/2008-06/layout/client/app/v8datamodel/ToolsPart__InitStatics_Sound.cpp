// =============================================================================
// ToolsPart__InitStatics_Sound.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ToolsPart__InitStatics_Sound.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Sound.h"
namespace RBX
{
	namespace Soundscape
	{
		Reflection::BoundProp<float, 1> SoundService::prop_dopplerscale(
			"DopplerScale",
			"Data",
			&SoundService::dopplerscale,
			&SoundService::on3DSettingChanged,
			Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_distancefactor(
			"DistanceFactor",
			"Data",
			&SoundService::distancefactor,
			&SoundService::on3DSettingChanged,
			Reflection::PropertyDescriptor::STANDARD);
		Reflection::BoundProp<float, 1> SoundService::prop_rolloffscale(
			"RolloffScale",
			"Data",
			&SoundService::rolloffscale,
			&SoundService::on3DSettingChanged,
			Reflection::PropertyDescriptor::STANDARD);

		Reflection::BoundProp<bool, 1> SoundChannel::sound_desc_playOnRemove(
			"PlayOnRemove",
			"Behavior",
			&SoundChannel::playOnRemove,
			Reflection::PropertyDescriptor::STANDARD);
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_playFunction(
			&SoundChannel::play,
			"Play",
			Reflection::FunctionDescriptor::NeedTrustedCaller);
	}
	static Reflection::BoundFuncDesc<Soundscape::SoundChannel, void(void), 0> pauseFunction(
		&Soundscape::SoundChannel::pause,
		"Pause",
		Reflection::FunctionDescriptor::NeedTrustedCaller);
	namespace Soundscape
	{
		static Reflection::BoundFuncDesc<SoundChannel, void(void), 0> sound_stopFunction(
			&SoundChannel::stop,
			"Stop",
			Reflection::FunctionDescriptor::NeedTrustedCaller);
	}
}
