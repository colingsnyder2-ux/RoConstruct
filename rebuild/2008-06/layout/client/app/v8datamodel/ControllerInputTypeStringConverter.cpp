// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/Controller.h"
#include "util/Utilities.h"
#include "reflection/enumconverter.h"

namespace RBX
{
    template<>
    bool StringConverter<Controller::InputType>::convertToValue(const std::string& text, Controller::InputType& value)
    {
        return Reflection::EnumDesc<Controller::InputType>::singleton().convertToValue(text, value);
    }

    template<>
    std::string StringConverter<Controller::InputType>::convertToString(const Controller::InputType& value)
    {
        return Reflection::EnumDesc<Controller::InputType>::singleton().convertToString(value);
    }
}
