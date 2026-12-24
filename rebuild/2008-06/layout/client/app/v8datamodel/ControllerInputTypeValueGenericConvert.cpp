// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/ControllerInputTypeType.h"

namespace RBX
{
	namespace Reflection
	{
		template<>
		Controller::InputType& Value::genericConvert<Controller::InputType>()
		{
			Controller::InputType* id = boost::any_cast<Controller::InputType>(&value);
			if (id)
				return *id;
			if (isType<std::string>())
			{
				boost::any_cast<std::string>(&value);
			}
			throw std::runtime_error(G3D::format("Unable to cast %s to %s", _type->tag.name.c_str(),
			    Type::singleton<Controller::InputType>().tag.name.c_str()));
		}
	}
}
