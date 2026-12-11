// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R3 std::map library COMDATs: _Tree::find<string,uchar> 00696f30, pair<iterator,bool> ctor<ushort,uchar> 00550b20.
#include <map>
#include <string>
#include <utility>
typedef std::map<std::string, unsigned char> M1;
typedef std::map<unsigned short, unsigned char> M2;
template class std::map<std::string, unsigned char>;
template struct std::pair<M2::iterator, bool>;
M1::iterator r3Find(M1& m, const std::string& s) { return m.find(s); }
