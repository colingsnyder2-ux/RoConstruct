#include <new>

// INFERRED: no class header was available, so Level is declared minimally here.
// INFERRED: fn_005489b0 is entered with the object in ecx and no stack argument, so
// it is declared __fastcall (object first, dummy edx) instead of cdecl; it is the dtor body.
// INFERRED: the deleting destructor is compiler-generated; an out-of-line constructor
// forces emission of the vtable (and thus the deleting destructor) without adding
// global initializer / atexit code.

namespace RBX {
namespace RenderBase {

struct Mesh {
    struct Level;
};

}
}

extern "C" void __fastcall fn_005489b0(RBX::RenderBase::Mesh::Level* self);

namespace RBX {
namespace RenderBase {

struct Mesh::Level {
    Level();
    virtual ~Level()
    {
        fn_005489b0(this);
    }
};

// INFERRED: constructor defined here only to force vtable / deleting dtor emission.
Mesh::Level::Level() {}

}
}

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

// INFERRED: callees are only known from disassembly names; types are guesses.
extern "C" int fn_005514a0(int a1);
extern "C" void __fastcall fn_004f0810(void* self, int unusedEdx);
extern "C" void* __fastcall fn_004f0820(void* self, int unusedEdx, void* src);
extern "C" int __fastcall fn_0054bf70(void* self, int unusedEdx);
extern "C" int __fastcall fn_00540e80(void* self, int unusedEdx);
extern "C" void __fastcall fn_00489490(void* self, int unusedEdx, int a, int b, void* c, int d, int e);
extern "C" void __fastcall fn_00502a70(void* self, int unusedEdx);

extern "C" void* __fastcall fn_00551400(void* self, int unusedEdx, void* arg1, void* arg2)
{
    fn_004f0810(self, 0);
    int size = fn_005514a0(8);
    char tmp[4];
    fn_004f0820(tmp, 0, arg2);
    int type = fn_0054bf70(arg1, 0);
    int qty = fn_00540e80(arg1, 0);
    fn_00489490(self, 0, qty, type, *(void**)tmp, size, 0);
    fn_00502a70(&arg2, 0);
    return self;
}

// INFERRED: The jump target accepts the adjusted object pointer in ECX.
extern "C" void __fastcall fn_00422c60(void* self);

// INFERRED: A cdecl argument supplies the object pointer.
// This cannot reproduce the original ECX-based entry without assembly.
extern "C" void __fastcall fn_00555090(char* self)
{
    fn_00422c60(self + 8);
}

// INFERRED: Virtual method signatures and return type are unknown.
struct Local_00557630 {
    virtual void first();
    virtual void second();
};

extern "C" void __fastcall fn_00557630(Local_00557630* self, int unusedEdx)
{
    self->second();
}

#include <string>

// The original is a one-instruction import thunk that jumps to MSVCP90's
// std::operator==<char, char_traits<char>, allocator<char>>(const string&, const string&).
// INFERRED: both arguments are const std::string& (from the mangled name), cdecl, returns bool.
extern "C" bool fn_0055bd70(const std::string& lhs, const std::string& rhs)
{
    return std::operator==(lhs, rhs);
}
