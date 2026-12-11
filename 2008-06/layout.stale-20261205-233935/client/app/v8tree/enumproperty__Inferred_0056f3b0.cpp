// =============================================================================
// enumproperty__Inferred_0056f3b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__Inferred_0056f3b0.cpp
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

#include "reflection/type.h"
#include "v8tree/Instance.h"

namespace RBX
{
class Instance;
namespace Reflection
{
class DescribedBase;
}
}

namespace RBX
{
namespace Reflection
{

template<>
boost::shared_ptr<DescribedBase>& Value::convert<boost::shared_ptr<DescribedBase> >()
{
	typedef boost::shared_ptr<DescribedBase> Shared;
	typedef boost::shared_ptr<Instance> SourceShared;
	if (isType<void>()) {
		value = Shared();
		_type = &Type::singleton<Shared>();
	}
	if (isType<SourceShared>()) {
		SourceShared* source = boost::any_cast<SourceShared>(&value);
		if (source)
			value = boost::static_pointer_cast<DescribedBase>(*source);
		else
			value = Shared();
		_type = &Type::singleton<Shared>();
	}
	Shared* result = boost::any_cast<Shared>(&value);
	if (!result)
		throw std::runtime_error("Unable to cast value to Object");
	return *result;
}

}
}
