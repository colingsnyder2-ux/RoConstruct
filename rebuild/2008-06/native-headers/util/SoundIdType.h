#pragma once
// The reflection Type of Soundscape::SoundId is the ContentId type: TypedPropertyDescriptor<SoundId> calls
// Type::singleton<ContentId> 0056cd80 directly, as TextureId and MeshId properties do.
#include "reflection/type.h"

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
