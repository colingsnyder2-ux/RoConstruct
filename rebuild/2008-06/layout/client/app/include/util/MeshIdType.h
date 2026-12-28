// MeshIdType.h
// Declares RBX, Reflection.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once

#include "reflection/type.h"
#include "util/MeshId.h"

namespace RBX
{
    namespace Reflection
    {
        template<>
        inline const Type& Type::singleton<MeshId>()
        {
            return Type::singleton<ContentId>();
        }
    }
}
