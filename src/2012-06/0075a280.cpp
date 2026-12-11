// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
#include <typeinfo>
#include <string>
#include <utility>
#include <functional>

namespace RBX { namespace Reflection { class Variant; } }
namespace boost {
    template<class T> class shared_ptr { T* px; void* pn; };
    template<class T> struct hash;
    template<class K, class T, class H, class P, class A> class unordered_map;
}
typedef boost::unordered_map<std::string, RBX::Reflection::Variant, boost::hash<std::string>, std::equal_to<std::string>, std::allocator<std::pair<const std::string, RBX::Reflection::Variant> > > ValueMap;

struct Descriptor {
    char pad[0x10]; const std::type_info* type;
    template<class T> bool isType() const {
        if (type == &typeid(T)) return true;
        return typeid(T) == *type;
    }
};
struct DescriptorRef {
    const Descriptor* desc;
    bool isMap() const;
};

bool DescriptorRef::isMap() const
{
    return desc->isType<boost::shared_ptr<const ValueMap> >();
}