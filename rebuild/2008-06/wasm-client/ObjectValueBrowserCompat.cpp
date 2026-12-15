// Browser-only: the recovered source set declares ObjectValue::askSetParent (v8datamodel/Value.h, the class's first
// non-inline virtual, so its vtable is emitted with it) but no unit defines it. Without a definer the ObjectValue
// vtable links as address 0 and the first dynamic_cast of a created ObjectValue traps with "null function"
// (any place with an ObjectValue, e.g. Thrillville, failed to load).
// The 2008 body is 00565ff0 (`mov al, 1; ret 4`, ICF-shared with the Value<T> and Instance variants): every parent is fine.
#include "v8datamodel/Value.h"

namespace RBX
{
	bool ObjectValue::askSetParent(const Instance*) const
	{
		return true;
	}
}
