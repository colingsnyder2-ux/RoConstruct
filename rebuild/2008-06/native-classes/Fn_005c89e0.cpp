// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005c89e0 boost::pool<new_delete>::malloc_need_resize as its own unit (hand-written)
#include <boost/pool/singleton_pool.hpp>

template void * boost::pool<boost::default_user_allocator_new_delete>::malloc_need_resize(void);
