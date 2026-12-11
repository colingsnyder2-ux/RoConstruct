// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005bebb0 StringConverter<Vector3>::convertToValue as its own unit (hand-written; "x, y, z" parser, separators ",;" at 00838460)
// PARKED: 89.64; only register allocation differs (text in ebx/b in edi vs edi/ebx in original); tried a++/b++ reuse, hoisted decls
#include <string>
#include <stdlib.h>
#include "G3D/Vector3.h"
#include "util/Utilities.h"

namespace RBX
{
	template<>
	bool StringConverter<G3D::Vector3>::convertToValue(const std::string& text, G3D::Vector3& value)
	{
		// INFERRED: field order and signed index types from 005bebb0
		int a, b;
		a = (int)text.find_first_of(",;", 0, 2);
		if (a < 0)
			return false;
		value.x = (float)atof(text.substr(0, a).c_str());
		a++;
		b = (int)text.find_first_of(",;", a, 2);
		if (b < a)
			return false;
		value.y = (float)atof(text.substr(a, b - a).c_str());
		if ((int)text.size() < b + 1)
			return false;
		value.z = (float)atof(text.substr(b + 1, text.size() - (b + 1)).c_str());
		return true;
	}
}
