// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005bf0a0 StringConverter<BrickColor>::convertToValue as its own unit (hand-written)
#include <string>
#include "v8datamodel/BrickColor.h"
#include "util/Utilities.h"

namespace RBX
{
	template<>
	bool StringConverter<BrickColor>::convertToValue(const std::string& text, BrickColor& value)
	{
		value = BrickColor::parse(text.c_str());
		return true;
	}
}
