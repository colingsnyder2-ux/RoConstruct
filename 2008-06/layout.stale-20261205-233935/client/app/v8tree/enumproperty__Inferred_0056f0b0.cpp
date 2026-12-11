// =============================================================================
// enumproperty__Inferred_0056f0b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__Inferred_0056f0b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "util/Utilities.h"
#include "G3D/Vector3.h"
#include "reflection/type.h"
#include "reflection/member.h"
#include "util/Name.h"
#include "G3D/Color3.h"
#include "G3D/Vector2int16.h"
#include "v8datamodel/BrickColor.h"

namespace boost { template<> G3D::Vector3 any_cast<G3D::Vector3>(const any&); }

namespace RBX { namespace Reflection {

template<> std::string& Value::convert<std::string>() {
	if (isType<bool>()) {
		value = StringConverter<bool>::convertToString(cast<bool>());
		_type = &Type::singleton<bool>();
	}
	if (isType<int>()) {
		value = StringConverter<int>::convertToString(cast<int>());
		_type = &Type::singleton<int>();
	}
	if (isType<float>()) {
		value = StringConverter<float>::convertToString(cast<float>());
		_type = &Type::singleton<float>();
	}
	if (isType<double>()) {
		value = StringConverter<double>::convertToString(cast<double>());
		_type = &Type::singleton<double>();
	}
	if (isType<G3D::Vector3>()) {
		value = StringConverter<G3D::Vector3>::convertToString(boost::any_cast<G3D::Vector3>(static_cast<const boost::any&>(value)));
		_type = &Type::singleton<G3D::Vector3>();
	}
	std::string* result = boost::any_cast<std::string>(&value);
	if (!result) throw std::runtime_error("Unable to cast value to std::string");
	return *result;
}

template<class T> T Value::get() const
{
	if (isType<T>())
		return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template G3D::Vector3 Value::get<G3D::Vector3>() const;
template double Value::get<double>() const;
template G3D::Vector2int16 Value::get<G3D::Vector2int16>() const;
template BrickColor Value::get<BrickColor>() const;
template boost::shared_ptr<DescribedBase> Value::get<boost::shared_ptr<DescribedBase> >() const;   // 004917f0 (typeid 00937010, any_cast 00491690), byte-proved

} }
