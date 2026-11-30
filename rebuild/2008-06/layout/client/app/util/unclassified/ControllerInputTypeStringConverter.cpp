// =============================================================================
// ControllerInputTypeStringConverter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/ControllerInputTypeStringConverter.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
