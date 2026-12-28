// SoundIdType.h
// Shared declarations of SoundIdType.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <reflection/type.h>

namespace RBX
{
	namespace Soundscape
	{
		class SoundId;
	}

	namespace Reflection
	{
		template<>
		inline const Type& Type::singleton<Soundscape::SoundId>()
		{
			return Type::singleton<ContentId>();
		}
	}
}
