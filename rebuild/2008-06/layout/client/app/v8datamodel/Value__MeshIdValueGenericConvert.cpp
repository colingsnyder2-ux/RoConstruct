// =============================================================================
// Value__MeshIdValueGenericConvert.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Value__MeshIdValueGenericConvert.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "reflection/type.h"
#include "util/MeshId.h"
#include "util/Utilities.h"
#include "G3D/format.h"
#include "util/MeshIdType.h"
#include <stdexcept>

namespace RBX
{
	namespace Reflection
	{
		template<>
		MeshId& Value::genericConvert<MeshId>()
		{
			MeshId* id = boost::any_cast<MeshId>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				MeshId v;
				if (StringConverter<MeshId>::convertToValue(*boost::any_cast<std::string>(&value), v))
				{
					value = v;
					_type = &Type::singleton<MeshId>();
					return *boost::any_cast<MeshId>(&value);
				}
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(), Type::singleton<MeshId>().tag.name.c_str()));
		}
	}
}
