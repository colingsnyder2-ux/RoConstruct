// native-flags: /O2 /Oi- /Ob2 /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL
// PARKED: 44.42 at /Ob2 /Oi- (orig calls ios_base/char_traits members of the dllimport classes through MSVCP90 imports, ours inlines width/flags; /Ob0 reshapes sentry too); same blocker as 0044a450
// 0044a640 std::operator<<(basic_ostream<char>&, char) as its own unit (hand-written; /Oi- as WinRecovery2008Ostream.cpp)
// roc-sym: ??$?6U?$char_traits@D@std@@@std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@D@Z
#include <ostream>

template std::basic_ostream<char, std::char_traits<char> >& std::operator<< <std::char_traits<char> >(std::basic_ostream<char, std::char_traits<char> >&, char);
