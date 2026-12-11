// Browser provider for recovered 2008 MeshId type alias.
#include "reflection/type.h"
#include "util/MeshId.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		const Type& Type::singleton<MeshId>()
		{
			return Type::singleton<ContentId>();
		}
	}
}
