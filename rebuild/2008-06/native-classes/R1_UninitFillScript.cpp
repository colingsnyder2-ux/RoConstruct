// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// R1 native: 00412100 std::_Uninit_fill_n<shared_ptr<Script>*, unsigned, shared_ptr<Script>, allocator> (59 B).
#include "util/NativeContentProvider.h"
#include "script/Script.h"
#include <vector>
#include <memory>
typedef boost::shared_ptr<RBX::Script> SP;
template void std::_Uninit_fill_n<SP*, unsigned int, SP, std::allocator<SP> >(SP*, unsigned int, const SP&, std::allocator<SP>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
