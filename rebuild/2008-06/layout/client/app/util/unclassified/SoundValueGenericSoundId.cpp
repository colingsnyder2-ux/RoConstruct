// =============================================================================
// SoundValueGenericSoundId.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/util/unclassified/SoundValueGenericSoundId.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Sound.h"
#include "reflection/type.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "G3D/Vector3.h"
#include "G3D/Color3.h"
#include "G3D/CoordinateFrame.h"
#include "v8datamodel/BrickColor.h"
#include <stdexcept>
namespace RBX { namespace Reflection {
template<> Soundscape::SoundId& Value::genericConvert<Soundscape::SoundId>() {
    Soundscape::SoundId* id = boost::any_cast<Soundscape::SoundId>(&value);
    if (id) return *id;
    if (isType<std::string>()) {
        Soundscape::SoundId v;
        if (StringConverter<Soundscape::SoundId>::convertToValue(*boost::any_cast<std::string>(&value),v)) {
            value = v;
            _type = &Type::singleton<Soundscape::SoundId>();
            return *boost::any_cast<Soundscape::SoundId>(&value);
        }
    }
    const Type& dst = Type::singleton<Soundscape::SoundId>(); throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.c_str(), dst.tag.c_str()));
}

}}
