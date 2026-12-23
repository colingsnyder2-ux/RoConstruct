// =============================================================================
// SoundValueGenericSoundId.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/SoundValueGenericSoundId.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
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
