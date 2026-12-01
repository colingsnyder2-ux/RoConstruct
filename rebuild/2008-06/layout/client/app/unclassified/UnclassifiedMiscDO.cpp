#include <boost/shared_ptr.hpp>

namespace RBX {
class Instance;
namespace Reflection {
template<class C, class Sig> class SignalDesc;
template<>
class SignalDesc<Instance, void(boost::shared_ptr<Instance>)> {
public:
    SignalDesc(const char* name, const char* arg0);
    ~SignalDesc();
    char storage[0x40];
};
}
class Instance {
public:
    static Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> event_childRemoved;
};

// INFERRED: constructor and destructor are defined elsewhere

Reflection::SignalDesc<Instance, void(boost::shared_ptr<Instance>)> Instance::event_childRemoved("ChildRemoved", "child");
}

#include <stdlib.h>

namespace RBX {
class RunService;
namespace Reflection {
template<class C, class Sig> class SignalDesc {
public:
    SignalDesc(const char* name, const char* arg);
    char data[0x40];
};
}
}

typedef RBX::Reflection::SignalDesc<RBX::RunService, void(float)> DescendantAddedDesc;

// INFERRED: global signal descriptor at 0x973e40, constructed by static initializer
extern DescendantAddedDesc g_00973e40;

extern "C" void fn_007fca80();

// INFERRED: the original is the static-initializer for a global with a constructor
// and an atexit-registered destructor; the callee is declared as a plain function.
extern "C" void fn_007f2b50()
{
    // INFERRED: call the constructor directly on the global, no EH frame needed
    DescendantAddedDesc* p = &g_00973e40;
    p->DescendantAddedDesc::SignalDesc("DescendantAdded", "descendant");
    atexit(fn_007fca80);
}

struct FakeBoundProp {
    void* vtable;       // 0x973d54
    char pad[0x14];
    void* heapMember;   // 0x973d6c
};

// INFERRED: layout of the static BoundProp<TextureId,1> object
extern FakeBoundProp g_00973d54;
// INFERRED: base vtable address 0x80b730
extern char g_0080b730[];

extern "C" void fn_007fc8e0(void)
{
    if (g_00973d54.heapMember)
        ::operator delete(g_00973d54.heapMember);
    g_00973d54.vtable = g_0080b730;
}

// 0056ab60: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/Boostnamed_slot_map.cpp"

// INFERRED: 0056ab60 is a 5-byte jump to std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>::~_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0056ab60 : std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0> { ~Thunk_0056ab60(); };
Thunk_0056ab60::~Thunk_0056ab60() {}

// INFERRED: no native headers shown; minimal local declarations below.
namespace RBX {
class Instance;
extern const char* const sInstance;
namespace Reflection {
class DescribedBase;
class ClassDescriptor {
public:
    ClassDescriptor(ClassDescriptor& base, const char* name);
    virtual ~ClassDescriptor(); // exe ??1ClassDescriptor@Reflection@RBX@@UAE@XZ is virtual; INFERRED: atexit dtor stub at 0x7fba80
    char data[1];       // INFERRED: real size unknown
};
template <class T, const char* const* Name, class B>
struct Described {
    static ClassDescriptor& classDescriptor();
};
} // namespace Reflection
} // namespace RBX

// INFERRED: 0x40ad80 is the parent Described<> classDescriptor (base class descriptor)
extern "C" RBX::Reflection::ClassDescriptor& fn_0040ad80();

namespace RBX {
namespace Reflection {
template <>
ClassDescriptor& Described<Instance, &sInstance, DescribedBase>::classDescriptor()
{
    static ClassDescriptor descriptor(fn_0040ad80(), "ServiceProvider");
    return descriptor;
}
} // namespace Reflection
} // namespace RBX
