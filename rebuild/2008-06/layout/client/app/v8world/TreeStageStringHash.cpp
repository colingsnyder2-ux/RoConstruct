// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <string>

namespace RBX
{
	void rsHash(unsigned int* hash, const unsigned char* data, unsigned int length);

	unsigned int stringHash(const std::string& s)
	{
		unsigned int length = s.size();
		const unsigned char* data = reinterpret_cast<const unsigned char*>(s.c_str());
		unsigned int hash = 0;
		rsHash(&hash, data, length);
		return hash;
	}
}
