// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: template args from the exe's mangled instance() names ($0CA@ = 0x20, $0BA@ = 0x10).
#include <boost/pool/singleton_pool.hpp>
class LuaAllocator;
typedef boost::singleton_pool<LuaAllocator, 32, boost::default_user_allocator_new_delete,
    boost::details::pool::win32_mutex, 32>
    LuaPool32;
typedef boost::singleton_pool<LuaAllocator, 16, boost::default_user_allocator_new_delete,
    boost::details::pool::win32_mutex, 32>
    LuaPool16;
#pragma auto_inline(off)

void* touch_luapool32_007f5c30()
{
	return LuaPool32::malloc();
}

void* touch_luapool16_007f5c40()
{
	return LuaPool16::malloc();
}
