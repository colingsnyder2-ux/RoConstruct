// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}
// W2: boost::shared_ptr<std::map<std::string, unsigned short> >::shared_ptr(map*) 004ace20 (explicit instantiation).
#include <map>
#include <string>
#include <boost/shared_ptr.hpp>
typedef std::map<std::string, unsigned short> StringUShortMap;
template boost::shared_ptr<StringUShortMap>::shared_ptr(StringUShortMap*);
