// INFERRED: the callee is called with four pushed stack args and the caller pops (add esp,0x10),
// so it is declared __cdecl here even though it was listed as a thiscall-style helper.
extern "C" int __cdecl fn_004ca360(int a1, int a2, int a3, int a4);

// INFERRED: unknown global (likely a vtable or static table) whose address is stored into *b.
extern "C" char g_0093cd10[];

// INFERRED: the target name is unknown, so it uses the fn_<address> convention.
extern "C" void __cdecl fn_004cb170(int a, int b, int c)
{
    if (c != 3)
    {
        char zero = 0;
        fn_004ca360(a, b, c, *(int*)&zero);
        return;
    }
    *(int*)b = (int)g_0093cd10;
}

#include <map>
#include <string>

namespace RBX { class Name; }

struct Mutex;

// INFERRED: callee signatures from the disassembly; lookup key is a std::string passed by reference.
extern "C" void fn_00557330(void (*once)(), long& flag);
extern "C" void fn_00553970();
extern "C" void fn_00554160();
extern "C" std::map<std::string, const RBX::Name*>& fn_00553f20();
extern "C" Mutex& fn_00553910();
extern "C" void __fastcall fn_00594ce0(Mutex* m, int unusedEdx);
extern "C" void __fastcall fn_00594d00(Mutex* m, int unusedEdx);

extern long g_00973a2c;
extern long g_009739d4;
extern const RBX::Name* g_009739d0;

// INFERRED: scoped lock over the boost::mutex returned by moo2()
struct ScopedLock {
    Mutex* m;
    ScopedLock(Mutex& mm) : m(&mm) { fn_00594ce0(m, 0); }
    ~ScopedLock() { fn_00594d00(m, 0); }
};

extern "C" const RBX::Name* fn_00554180(const std::string& key)
{
    fn_00557330(fn_00553970, g_009739d4);
    ScopedLock lock(fn_00553910());

    typedef std::map<std::string, const RBX::Name*> Map;
    Map::iterator it = fn_00553f20().find(key);
    if (it == fn_00553f20().end()) {
        fn_00557330(fn_00554160, g_00973a2c);
        return g_009739d0;
    }
    return it->second;
}

#include <typeinfo>

// INFERRED: no native headers were provided, so every type here is a local
// stand-in that follows the disassembly offsets. The members have non-trivial
// destructors so that the compiler emits the same EH state numbers
// (0, 1, 2, 4, 6, 8, 0xa, 0xc) as the original constructor.

namespace RBX {
namespace Reflection {
class EnumDescriptor {
protected:
    EnumDescriptor(const char* name, const type_info& ti);   // 0x56c590
    virtual ~EnumDescriptor();
    char base[0x2c];
};
}
}

extern "C" int fn_006a0920(int a1);
extern "C" void __fastcall fn_00446110(void* self, int unusedEdx, char* a, char* b);
extern "C" void __fastcall fn_0064d530(void* self, int unusedEdx, int value, const char* name);

extern "C" const type_info g_0093a8e0;   // INFERRED: type_info of the enum type

struct MapMember {                       // 0x20 bytes
    char data[0x20];
    __forceinline MapMember()
    {
        char a, b;
        fn_00446110(this, 0, &a, &b);
    }
    ~MapMember() { *(volatile int*)this = 0; }
};

struct ListBase {
    ~ListBase() { *(volatile int*)this = 0; }
};

struct ListMember : ListBase {           // 0x18 bytes
    ListMember** node;                   // +0x00
    int pad[2];
    int a;                               // +0x0c
    int b;                               // +0x10
    int c;                               // +0x14
    __forceinline ListMember()
    {
        ListMember** p = (ListMember**)fn_006a0920(4);
        if (p) {
            *p = this;
        } else {
            p = 0;
        }
        node = p;
        a = 0;
        b = 0;
        c = 0;
    }
    ~ListMember() { *(volatile int*)this = 0; }
};

#pragma warning(disable: 4291)
struct PhysicsSendMethodDesc : RBX::Reflection::EnumDescriptor {
    MapMember map1;     // +0x30
    MapMember map2;     // +0x50
    ListMember l0;      // +0x70
    ListMember l1;      // +0x88
    ListMember l2;      // +0xa0
    ListMember l3;      // +0xb8
    ListMember l4;      // +0xd0

    // INFERRED: non-throw placement new so no null check is emitted
    static __forceinline void* operator new(unsigned int, void* p) { return p; }

    __forceinline PhysicsSendMethodDesc()
        : EnumDescriptor("PhysicsSendMethod", g_0093a8e0)
    {
        fn_0064d530(this, 0, 0, "ErrorComputation");
        fn_0064d530(this, 0, 1, "RoundRobin");
    }
    ~PhysicsSendMethodDesc() {}
};

extern "C" PhysicsSendMethodDesc* __fastcall fn_004aa150(PhysicsSendMethodDesc* self, int unusedEdx)
{
    return new (self) PhysicsSendMethodDesc();
}
