// native-flags: /O2 /Ob0 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// NOT BYTE-EXACT 131 vs 176 (candidate inlines less of _Sentry_base: ostream tie/flush hookup differs).
// STOPGAP X2: 0044a320 std::basic_ostream<char>::sentry::sentry(basic_ostream&) (MSVC8 <ostream> inline, forced out of line by /Ob0).
#include <ostream>
void x2_sentry(std::ostream& o) { std::ostream::sentry s(o); }
void x2_sentry2(std::ostream& o) { std::ostream::sentry s(o); if (s) o.put('x'); }
void x2_sentry3(std::ostream& o) { std::ostream::sentry s(o); if (s) o.put('y'); }
