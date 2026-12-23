// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "SoundChannel/SoundChannel.h"
#include "util/Name.h"

namespace RBX
{
namespace Soundscape
{
void __thiscall SoundService::setAmbientReverb(const ReverbType& value)
{
	if (value != ambientReverb)
	{
		ambientReverb = value;
		raisePropertyChanged(prop_AmbientReverb);
		updateAmbientReverb();
	}
}

}
}
