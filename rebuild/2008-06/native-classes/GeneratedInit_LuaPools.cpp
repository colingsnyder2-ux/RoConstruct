// STOPGAP: dynamic initializers 007f5c30 / 007f5c40 = boost::details::pool::singleton_default<pool_type>::create_object (its body is `jmp instance()`)
// for the two singleton_pool<LuaAllocator,...> pool types (RequestedSize 16 and 32, NextSize 32, win32_mutex). Explicitly instantiating the
// static data member makes the compiler emit the ??__E initializer (.CRT$XCU slot) the original has; an alias cannot add a table slot.
// INFERRED: template args from the exe's mangled instance() names ($0CA@ = 0x20, $0BA@ = 0x10).
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <boost/pool/singleton_pool.hpp>
class LuaAllocator;
typedef boost::singleton_pool<LuaAllocator, 32, boost::default_user_allocator_new_delete, boost::details::pool::win32_mutex, 32> LuaPool32;
typedef boost::singleton_pool<LuaAllocator, 16, boost::default_user_allocator_new_delete, boost::details::pool::win32_mutex, 32> LuaPool16;
// 007f5c30 -> instance() 0050e3b0 ($0CA@ variant), 007f5c40 -> instance() 0050e410 ($0BA@ variant)
// pool_type and object_creator are private, so neither can be named. singleton_pool::malloc() is public and goes through
// singleton_default<pool_type>::instance(), which odr-uses create_object and so instantiates the member and its dynamic initializer.
#pragma auto_inline(off)
void* touch_luapool32_007f5c30() { return LuaPool32::malloc(); }
void* touch_luapool16_007f5c40() { return LuaPool16::malloc(); }
