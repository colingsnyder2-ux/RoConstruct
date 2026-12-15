// INFERRED from recovered Tuple layout and call sites: own/copy vector<Value> member.
#include "reflection/reflection.h"

namespace RBX
{
	namespace Reflection
	{
		Tuple::Tuple(size_t count)
			: values(count)
		{
		}

		Tuple::Tuple(const Tuple& other)
			: values(other.values)
		{
		}

		Tuple::~Tuple()
		{
		}
	}
}
