// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <sstream>
#include "RenderLib/TextureProxy2008.h"

namespace RBX
{
	namespace RenderNew
	{
		std::string stringify(double x)
		{
			std::ostringstream o;
			if (!(o << x))
				throw BadConversion("stringify(double)");
			return o.str();
		}
	}
}
