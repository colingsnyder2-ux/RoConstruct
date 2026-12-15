// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0055bd10 public: static bool __cdecl RBX::ContentProvider::isUrl(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &) hand-written unit
#include "util/NativeContentProvider.h"

// 0055bd10: find("http://") == 0 then find("https://") == 0 (std::string::find(const char*, off, count) import, returns eax == 0).
bool RBX::ContentProvider::isUrl(const std::string& value)
{
	if (value.find("http://") == 0)
		return true;
	bool https = value.find("https://") == 0;
	return https;
}
