// =============================================================================
// enumproperty__Inferred_0056f8c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/enumproperty__Inferred_0056f8c0.cpp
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
#include "util/Name.h"

namespace RBX { namespace Reflection {

template<>
boost::shared_ptr<Instance>& Value::convert<boost::shared_ptr<Instance> >()
{
	if (isType<void>())
	{
		value = boost::shared_ptr<Instance>();
		_type = &Type::singleton<boost::shared_ptr<Instance> >();
	}
	if (isType<boost::shared_ptr<DescribedBase> >())
	{
		boost::shared_ptr<DescribedBase>* base = boost::any_cast<boost::shared_ptr<DescribedBase> >(&value);
		if (base)
		{
			Instance* instance = dynamic_cast<Instance*>(base->get());
			if (!instance)
				throw std::runtime_error("Unable to cast value to Object");

			value = shared_from(instance);
		}
		else
		{
			value = boost::shared_ptr<Instance>();
		}

		_type = &Type::singleton<boost::shared_ptr<Instance> >();
	}

	boost::shared_ptr<Instance>* val = boost::any_cast<boost::shared_ptr<Instance> >(&value);
	if (!val)
		throw std::runtime_error("Unable to cast value to Object");

	return *val;
}

}}
