// native-flags: /Od /Ob0 /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R3 pair<iterator,bool> ctor<ushort,uchar> 00550b20 (WildMagic unit built /Od, per roc-flags).
#include <map>
#include <utility>
typedef std::map<unsigned short, unsigned char> M2;
template struct std::pair<M2::iterator, bool>;
