// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/MeshId.h"
#include "util/Utilities.h"

namespace RBX
{
    template<>
    bool StringConverter<MeshId>::convertToValue(const std::string& text, MeshId& value)
    {
        value = MeshId(text);
        return true;
    }

    template<>
    std::string StringConverter<MeshId>::convertToString(const MeshId& value)
    {
        return value.toString();
    }
}
