// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast
// hand-written 005be950 RBX::StringConverter<G3D::Vector2int16>::convertToValue (explicit specialization; util/Utilities.h declares it without a body)
#include <limits>
#include "util/Utilities.h"
#include "G3D/Vector2int16.h"
#include <stdlib.h>
#include <stdio.h>

namespace RBX
{
	// "x,y" or "x;y": split at the first separator (data 00838460 is ",;").
	template<>
	bool StringConverter<G3D::Vector2int16>::convertToValue(const std::string& text, G3D::Vector2int16& value)
	{
		int separator = text.find_first_of(",;", 0, 2);
		if (separator < 0)
			return false;
		value.x = atoi(text.substr(0, separator).c_str());
		int next = separator + 1;
		if ((int)text.size() < next)
			return false;
		value.y = atoi(text.substr(next, text.size() - next).c_str());
		return true;
	}
}
