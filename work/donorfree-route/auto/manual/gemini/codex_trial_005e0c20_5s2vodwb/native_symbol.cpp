// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include <boost/date_time/posix_time/posix_time_types.hpp>
#include <boost/date_time/posix_time/time_parsers.hpp>
namespace boost { namespace date_time { template posix_time::time_duration str_from_delimited_time_duration<posix_time::time_duration, char>(const std::string&); } }
