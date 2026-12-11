// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 2008-06 native ServiceProvider::doGetClassIndex<Network::Players>() 00411490 (91 B): function-local static
// index = newIndex() (00572690) with the init guard 0096cbe0 bit 0.
#include "v8tree/Service.h"
#include "Network/Players.h"

namespace RBX
{
	template<class Class> size_t ServiceProvider::doGetClassIndex() { static size_t index = newIndex(); return index; }
	template size_t ServiceProvider::doGetClassIndex<Network::Players>();
}
