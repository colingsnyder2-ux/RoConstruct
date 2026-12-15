// STOPGAP: odr-uses of std::less<int>::operator() (005424e0), map<ushort,uchar>::begin (0054f140), map<uchar,string>::const_iterator::_Inc (0068d1a0), list const_iterator!= (004969c0); not exact
// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <map>
#include <string>
#include <list>
namespace RBX { struct HistoryRecord; }
typedef std::map<unsigned short, unsigned char> M1;
typedef std::map<unsigned char, std::string> M2;
bool rbx_sg_less(int a, int b) { return std::less<int>()(a, b); }
M1::iterator rbx_sg_begin(M1& m) { return m.begin(); }
void rbx_sg_inc(M2::const_iterator& i) { ++i; }
bool rbx_sg_leq(const std::list<RBX::HistoryRecord*>::const_iterator& a, const std::list<RBX::HistoryRecord*>::const_iterator& b) { return a != b; }
