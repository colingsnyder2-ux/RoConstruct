// native-flags: /O2 /Oi- /Ob2 /Ot /Oy /GF /GS- /EHsc /MD /D_AFXDLL /D_DLL
// 0044a450 (487 B) and 0044a640 (486 B): std::operator<<(basic_ostream<char>&, const char*) and (…, char), the VC2008
// <ostream> padding/formatting instantiations emitted for the 2008 client. The target calls strlen through the msvcr90
// import (char_traits<char>::length not expanded as an intrinsic), so /Oi is absent in this unit.
// The addresses are taken so both templates are instantiated out of line.
#include <ostream>

std::ostream& (*volatile const keepCstr)(std::ostream&, const char*) = &std::operator<< <std::char_traits<char> >;
std::ostream& (*volatile const keepChar)(std::ostream&, char) = &std::operator<< <std::char_traits<char> >;
