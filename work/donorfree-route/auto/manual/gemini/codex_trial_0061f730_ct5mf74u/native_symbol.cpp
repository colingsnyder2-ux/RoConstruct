// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <boost/any.hpp>
#include <boost/shared_ptr.hpp>
namespace RBX { class Instance; }
namespace boost { template shared_ptr<RBX::Instance> any_cast<shared_ptr<RBX::Instance> >(const any&); }
