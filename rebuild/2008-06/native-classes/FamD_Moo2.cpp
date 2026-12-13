// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00553910: function-local static boost::mutex accessor (guard bit 0x9739e0, object 0x9739d8, atexit dtor 0x7fc710).
#include <boost/thread/mutex.hpp>
boost::mutex& __cdecl moo2() {
    static boost::mutex m;
    return m;
}
