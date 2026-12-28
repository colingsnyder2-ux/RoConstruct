// TextureIdType.h
// Shared declarations of TextureIdType.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#pragma once
#include <reflection/type.h>
#include "util/TextureId.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		inline const Type& Type::singleton<TextureId>()
		{
			return Type::singleton<ContentId>();
		}
	}
}
