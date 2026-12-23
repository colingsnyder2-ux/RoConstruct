// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <boost/shared_ptr.hpp>
#include <boost/any.hpp>
#include "reflection/property.h"
#include "reflection/type.h"
#include "util/LDrawMapRoot.h"
#include <list>

template std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
    std::less<RBX::Reflection::PropertyDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >, 0> >::_Node*
std::_Tree<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
    std::less<RBX::Reflection::PropertyDescriptor const*>,
    std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >, 0> >::
    _Copy(std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
              std::less<RBX::Reflection::PropertyDescriptor const*>,
              std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >,
              0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<RBX::Reflection::PropertyDescriptor const*, RBX::Reflection::Value,
            std::less<RBX::Reflection::PropertyDescriptor const*>,
            std::allocator<std::pair<RBX::Reflection::PropertyDescriptor const* const, RBX::Reflection::Value> >,
            0> >::_Node*);

template std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
    std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*
std::_Tree<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
    std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::
    _Buynode(std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
                 std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
            std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::_Tree_nod<std::_Tmap_traits<std::string, RBX::LDraw2Lua::LDraw2RobloxPartMap*, std::less<std::string>,
            std::allocator<std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> >, 0> >::_Node*,
        std::pair<std::string const, RBX::LDraw2Lua::LDraw2RobloxPartMap*> const&, char);

namespace RBX
{
	struct HistoryRecord;
}

typedef std::map<unsigned short, unsigned char> M1;
typedef std::map<unsigned char, std::string> M2;

bool rbx_sg_less(int a, int b)
{
	return std::less<int>()(a, b);
}

M1::iterator rbx_sg_begin(M1& m)
{
	return m.begin();
}

void rbx_sg_inc(M2::const_iterator& i)
{
	++i;
}

bool rbx_sg_leq(
    const std::list<RBX::HistoryRecord*>::const_iterator& a, const std::list<RBX::HistoryRecord*>::const_iterator& b)
{
	return a != b;
}
