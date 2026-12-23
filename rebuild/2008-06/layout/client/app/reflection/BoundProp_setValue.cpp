// =============================================================================
// BoundProp_setValue.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/reflection/BoundProp_setValue.cpp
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

#include "LuaBridge2008/LuaArguments2008.h"
#include "LuaBridge2008/LuaEnumBridge2008.h"
#include "LuaBridge2008/LuaInstanceBridge2008.h"
#include "script/LuaAtomicClasses.h"
#include "v8datamodel/JointInstance.h"
#include "v8datamodel/Value.h"
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include "v8xml/XmlElement.h"
#include "util/ContentId.h"
#include "util/Name.h"
#include <boost/weak_ptr.hpp>
#include <cstring>
#include "reflection/reflection.h"
#include <G3D/Vector3.h>
#include <G3D/CoordinateFrame.h>
#include <G3D/Color3.h>
#include <G3D/ReferenceCount.h>

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void RBX::Reflection::BoundProp<double,1>::BoundPropGetSet<RBX::Value<double,
    RBX::sDoubleValue> >::setValue(RBX::Reflection::DescribedBase *,double const &)const;
