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

// INFERRED: stand-in for SignalDesc<RunService, void(float)> constructor (thiscall, 2 args)
struct DescDummy {
    void ctor(const char* name, const char* argName);
};

// INFERRED: global object at 0x973ca0
extern DescDummy g_00973ca0;

extern "C" void fn_007fcac0();

extern "C" void fn_007f2b70()
{
    g_00973ca0.ctor("DescendantRemoving", "descendant");
    atexit((int (__cdecl*)(void))0 == 0 ? (void(__cdecl*)(void))fn_007fcac0 : 0);
}

#include <vector>
#include <boost/shared_ptr.hpp>

namespace RBX { class Instance; }

// INFERRED: the target is the stock VC9 std::vector::resize(size_type, _Ty) instantiation.
// The by-value shared_ptr parameter and the _invalid_parameter_noinfo calls (checked iterators)
// come from the STL header, so an explicit instantiation reproduces it.
template void std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > >::resize(size_t, boost::shared_ptr<RBX::Instance>);

// INFERRED: no class header available; globals modeled as raw externs.
extern "C" void* g_00973d50;
extern "C" const void* g_00973d34;
extern "C" const char g_0080b730[];

// INFERRED: dynamic atexit destructor for Instance::propParent
extern "C" void __cdecl fn_007fc8a0(void)
{
    if (g_00973d50)
        operator delete(g_00973d50);
    g_00973d34 = g_0080b730;
}

// 2008-06 007fa03c (18 B): dynamic initializer of a one-byte global in the MFC library range: the result of the
// 007bca0b code-page helper (HttpRecovery_007bca0b.cpp) called with (0, 0x900). Names INFERRED from the body.
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage);   // 007bca0b
unsigned char g_mfcCodePageResult = (unsigned char)Fn007bca0bSetCodePage(0, 0x900);   // 0097f6f0

// 0056ab60: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/Boostnamed_slot_map.cpp"

// INFERRED: 0056ab60 is a 5-byte jump to std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>::~_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0056ab60 : std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0> { ~Thunk_0056ab60(); };
Thunk_0056ab60::~Thunk_0056ab60() {}
