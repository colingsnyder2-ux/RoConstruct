// explicit std instantiation (vector<boost::any>::_Ufill); byte-exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <vector>
#include <boost/any.hpp>
template boost::any* std::vector<boost::any>::_Ufill(boost::any*, size_t, const boost::any&);
