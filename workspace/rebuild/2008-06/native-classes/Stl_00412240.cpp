// explicit std instantiation (vector<shared_ptr<option_description>>::_Insert_n); byte-exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <vector>
#include <boost/shared_ptr.hpp>
namespace boost { namespace program_options { class option_description; } }
typedef boost::shared_ptr<boost::program_options::option_description> OD;
template void std::vector<OD>::_Insert_n(std::vector<OD>::const_iterator, size_t, const OD&);
