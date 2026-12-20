// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/scintilla-mfc-1.20 /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// 0055c910 public: __thiscall std::auto_ptr<class std::basic_istream<char,struct std::char_traits<char> > >::~auto_ptr<class std::basic_istream<char,struct std::char_traits<char> > >(void) as its own unit (template mode, extract_fn.py; includes from CScriptEditor.cpp), no afx prelude.
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>

template std::auto_ptr<std::basic_istream<char,std::char_traits<char> > >::~auto_ptr<std::basic_istream<char,std::char_traits<char> > >(void);
