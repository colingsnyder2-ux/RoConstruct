// INFERRED: fn_006a0920 is operator new(size_t); the disassembly pushes only the size.
// INFERRED: fn_0062a360 is the out-of-line holder(const ValueType&) constructor (thiscall).
// The constructor is declared as a real thiscall member and aliased to fn_0062a360 at link
// time so no edx dummy load is emitted (original only sets ecx).
#include <new>

extern "C" void* fn_006a0920(unsigned size);
extern "C" int __fastcall fn_0062a360(void* self, int unusedEdx, int a1);

struct FuncHolder
{
    // INFERRED: opaque layout; vptr at 0, boost::function (0x20 bytes) at 8, total 0x28
    char raw[0x28];

    static void* operator new(unsigned size) { return fn_006a0920(size); }
    static void operator delete(void* p) { ::operator delete(p); }

    FuncHolder(const void* value); // INFERRED: == fn_0062a360 (thiscall, 1 stack arg)
};

#pragma comment(linker, "/alternatename:??0FuncHolder@@QAE@PBX@Z=@fn_0062a360@12")

extern "C" FuncHolder* __fastcall fn_0062a3d0(FuncHolder* self, int unusedEdx)
{
    return new FuncHolder(self->raw + 8);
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

// 2008-06 007fa03c (18 B): dynamic initializer of a one-byte global in the MFC library range: the result of the
// 007bca0b code-page helper (HttpRecovery_007bca0b.cpp) called with (0, 0x900). Names INFERRED from the body.
int __stdcall Fn007bca0bSetCodePage(int enabled, int codePage);   // 007bca0b
unsigned char g_mfcCodePageResult = (unsigned char)Fn007bca0bSetCodePage(0, 0x900);   // 0097f6f0

// Tail-call thunk: jmp 0x45b2b0
// INFERRED: callee signature unknown; cdecl, no args touched by this thunk.
extern "C" void fn_0045b2b0();

extern "C" void fn_0045b820()
{
    fn_0045b2b0();
}

// 0056ab60: forwarding thunk generated from its proven jump target (thunk_lane.py, no model)
#include "../../../../native-classes/Boostnamed_slot_map.cpp"

// INFERRED: 0056ab60 is a 5-byte jump to std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>::~_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0>: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0056ab60 : std::_Tmap_traits<class boost::signals::detail::stored_group,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> >,class boost::function2<bool,class boost::signals::detail::stored_group,class boost::signals::detail::stored_group,class std::allocator<class boost::function_base> >,class std::allocator<struct std::pair<class boost::signals::detail::stored_group const ,class std::list<struct boost::signals::detail::connection_slot_pair,class std::allocator<struct boost::signals::detail::connection_slot_pair> > > >,0> { ~Thunk_0056ab60(); };
Thunk_0056ab60::~Thunk_0056ab60() {}
