// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00669f60 RBX::stringHash as its own unit (hand-written: needs the sub_00669f10 declaration; body from 00669f60_stringhash.cpp)
#include <string>

namespace RBX
{
	void sub_00669f10(unsigned int* hash, const unsigned char* data, unsigned int length);

	unsigned int stringHash(const std::string& s)
	{
		unsigned int length = s.size();
		const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());
		unsigned int hash = 0;
		sub_00669f10(&hash, data, length);
		return hash;
	}
}
