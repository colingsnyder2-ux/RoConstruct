#include <new>

// INFERRED: no push before the call and no stack cleanup after it, so ecx (this) goes straight through: __thiscall, not the cdecl the hint suggested.
extern "C" void __fastcall fn_004e85f0(void* self, int unusedEdx);

// INFERRED: scalar deleting destructor shape (dtor body, then delete if flags & 1).
extern "C" void* __fastcall fn_004e9000(void* self, int unusedEdx, unsigned int flags)
{
    fn_004e85f0(self, 0);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

// INFERRED: compiler-generated scalar/vector deleting destructor; defined via a virtual dtor and operator delete.
namespace RBX {
namespace Render {
class RenderScene {
public:
    virtual ~RenderScene();
};
RenderScene::~RenderScene() {}
}
}

// INFERRED: RakNet-style DataStructures::List layout (array pointer first, then sizes);
// INFERRED: RegisteredCommand is 12 bytes (three dwords) from the *12 index scaling.
struct RegisteredCommand
{
    void*        parser;
    const char*  command;
    unsigned int extra;
};

namespace DataStructures
{
    template <class list_type>
    class List
    {
    public:
        list_type& operator[](unsigned int position) const;

    private:
        list_type*   listArray;
        unsigned int list_size;
        unsigned int allocation_size;
    };

    template <class list_type>
    list_type& List<list_type>::operator[](unsigned int position) const
    {
        return listArray[position];
    }

    template RegisteredCommand& List<RegisteredCommand>::operator[](unsigned int position) const;
}

// INFERRED: the target address is the middle of a larger stdcall routine (3 dwords, ret 12).
// The real function's prologue and loop head are not in the disassembly, so they are guessed here.
// INFERRED: no project headers are included because Material2008.h needs OgreMaterial.h, which is not on the include path.

extern "C" int  __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" int  __fastcall fn_00545e30(void* self, int unusedEdx, int a1);
extern "C" int  __fastcall fn_005404d0(void* self, int unusedEdx);

// INFERRED: callees without header names.
extern "C" int  __fastcall fn_00540e80(void* self, int unusedEdx);            // UnorderedSet::GetQuantity-like
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);            // ReferenceCountedPointer::zeroPointer
extern "C" void __fastcall fn_004d7db0(void* self, int unusedEdx, void* ref); // SimpleSceneManager::addModel
extern "C" void __fastcall fn_004d8320(void* self, int unusedEdx, void* ref); // SceneManager::removeFromScene
extern "C" void __fastcall fn_00552270(void* self, int unusedEdx);            // AggregateChunk::makeMesh

// INFERRED: RAII wrapper whose destructor calls zeroPointer.
struct RcPtr
{
    void* p;
    RcPtr() : p(0) {}
    ~RcPtr() { fn_00502a70(this, 0); }
};

// INFERRED: object at [ebp-0x44] whose destructor is fn_005404d0.
struct LocalObj
{
    int d[4];
    LocalObj() { d[0] = d[1] = d[2] = d[3] = 0; }
    ~LocalObj() { fn_005404d0(this, 0); }
};

extern "C" void __stdcall fn_00540058(void* self, int a1, int a2)
{
    LocalObj obj;

    // INFERRED: the head of the loop (before 0x53ff10) is unknown; the condition is a guess.
    for (int i = 0; i < a2; ++i)
    {
        RcPtr cur;
        fn_004d8320(self, 0, &cur);
        {
            RcPtr tmp;
        }
        if ((unsigned char)fn_00402410(&cur, 0))
        {
            int q = fn_00540e80(&cur, 0);
            fn_00552270((void*)q, 0);
            RcPtr model;
            fn_00545e30(&model, 0, (int)&cur);
            fn_004d7db0(self, 0, &model);
        }
    }
    (void)a1;
}

#include <string>

// The original is a one-instruction import thunk that jumps to MSVCP90's
// std::operator==<char, char_traits<char>, allocator<char>>(const string&, const string&).
// INFERRED: both arguments are const std::string& (from the mangled name), cdecl, returns bool.
extern "C" bool fn_0055bd70(const std::string& lhs, const std::string& rhs)
{
    return std::operator==(lhs, rhs);
}

// INFERRED: the target is a compiler-generated adjustor thunk for
// DescribedCreatable<DebugSettings, GlobalSettings::Item, &sDebugSettings>::
// `vector deleting destructor' with adjustor{20}. The original code is
// "sub ecx,0x14; jmp 0x565590".
// INFERRED: the thunk never reads or pops its stack argument (the deleting flags).
// It leaves the flags on the stack for the real destructor, so the analysis
// reports it as plain-ret __cdecl.
// INFERRED: C++ source cannot write to ecx directly. The thunk is therefore
// modelled as a parameterless __cdecl tail call, which compiles to a single "jmp".
// The real this-pointer adjustment (ecx -= 0x14) is done by the compiler when the
// thunk is emitted for the class.

extern "C" void* __cdecl fn_00565590();

extern "C" void* __cdecl fn_00563bd0()
{
    // adjustor{20}: forward to the vector deleting destructor of the full object.
    return fn_00565590();
}
