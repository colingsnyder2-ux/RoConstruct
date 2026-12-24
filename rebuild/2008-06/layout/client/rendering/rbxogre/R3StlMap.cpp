// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <map>
#include <string>
#include <utility>
typedef std::map<std::string, unsigned char> M1;
typedef std::map<unsigned short, unsigned char> M2;

M1::iterator r3Find(M1& m, const std::string& s)
{
	return m.find(s);
}

template class std::map<std::string, unsigned char>;
template struct std::pair<M2::iterator, bool>;
