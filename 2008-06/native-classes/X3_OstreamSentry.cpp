// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/_scratch_X3
// STOPGAP X3: 0044a320 std::basic_ostream<char>::sentry::sentry(basic_ostream&). Scratch headers make rdbuf/good/tie/_Lock/flush
// noinline (msvcp90 imports, IAT 8023c4/b4/b8/c8/bc) so _Sentry_base inlines into the ctor.
#include <ostream>
#define S(n) __declspec(noinline) void x3_s##n(std::ostream& o) { std::ostream::sentry s(o); if (s) o.put('a'+n); }
S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9)
