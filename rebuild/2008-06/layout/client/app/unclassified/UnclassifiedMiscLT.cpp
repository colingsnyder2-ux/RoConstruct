// =============================================================================
// AutoRecover_005708f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005708f0.cpp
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

#include "reflection/reflection.h"
#include "reflection/object.h"
#include <vector>
#include <algorithm>

// INFERRED: 0x0056b500 is the ClassDescriptor* ordering predicate used for derivedClasses (by name).
extern "C" bool fn_0056b500(const RBX::Reflection::ClassDescriptor* a, const RBX::Reflection::ClassDescriptor* b);
// INFERRED: 0x0056fef0 returns the global (call_once-guarded static) list of all class descriptors.
extern "C" std::vector<RBX::Reflection::ClassDescriptor*>& fn_0056fef0();

namespace RBX
{
	namespace Reflection
	{
		ClassDescriptor::ClassDescriptor(ClassDescriptor& base, const char* name)
			: Descriptor(name),
			  PropertyContainer(&base),
			  SignalContainer(&base),
			  FunctionContainer(&base),
			  derivedClasses(),
			  base(&base)
		{
			boost::recursive_mutex::scoped_lock lock(sync());

			// sorted insertion into base's derived class list
			{
				std::vector<ClassDescriptor*>::iterator it =
					std::lower_bound(base.derivedClasses.begin(), base.derivedClasses.end(), this, fn_0056b500);
				base.derivedClasses.insert(it, this);
			}

			// INFERRED: sorted insertion into the global list of all classes, ordered by name
			std::vector<ClassDescriptor*>::iterator iter = fn_0056fef0().begin();
			while (iter != fn_0056fef0().end())
			{
				if (Name::compare(const_cast<Name&>(this->name), const_cast<Name&>((*iter)->name)) < 0)
					break;
				++iter;
			}
			fn_0056fef0().insert(iter, this);
		}
	}
}
