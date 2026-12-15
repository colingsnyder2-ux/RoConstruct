// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /fp:fast
// 005be680 StringConverter<double>::convertToValue hand-written unit (body from StringConverterTemplates2008.cpp)
#include <limits>
#include <boost/lexical_cast.hpp>
#include "util/Utilities.h"
#include "v8datamodel/BrickColor.h"
#include "G3D/Vector2int16.h"
#include "G3D/Color3.h"
#include "G3D/Vector3.h"
#include <stdlib.h>
#include <stdio.h>

namespace RBX
{
	template<>
	bool StringConverter<double>::convertToValue(const std::string& text, double& value)
	{
		unsigned length = text.size();
		if (!length)
			return false;
		if (text == "INF")
		{
			value = std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "-INF")
		{
			value = -std::numeric_limits<double>::infinity();
			return true;
		}
		if (text == "NAN")
		{
			value = std::numeric_limits<double>::quiet_NaN();
			return true;
		}
		try
		{
			value = boost::lexical_cast<double>(text);
			return true;
		}
		catch (...)
		{
			return false;
		}
	}
}
