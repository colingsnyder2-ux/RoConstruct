// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/type.h"
#include "util/MeshId.h"
#include "util/MeshIdType.h"
#include <boost/any.hpp>

namespace RBX { namespace Reflection {
template<class T> T Value::get() const
{
	if (isType<T>()) return boost::any_cast<const T&>(value);
	Value copy(*this);
	return copy.convert<T>();
}
}}

namespace RBX {
namespace Reflection {
template MeshId Value::get<MeshId>() const;
}
}
