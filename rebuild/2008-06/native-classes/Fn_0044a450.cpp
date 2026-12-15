// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0044a450 std::operator<<(basic_ostream<char>&, const char*) as its own unit (hand-written: stock VC8 <ostream> instantiation) // PARKED: 40.82 at /Ob2 (54 at /Ob0); original uses imported char_traits/ios_base calls = different STL header set than ours
#include <ostream>

template std::basic_ostream<char, std::char_traits<char> >& std::operator<< <std::char_traits<char> >(std::basic_ostream<char, std::char_traits<char> >&, const char*);
