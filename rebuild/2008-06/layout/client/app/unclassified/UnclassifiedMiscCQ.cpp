// INFERRED: this is std::vector<pod8>::_Ufill(E* dest, size_t count, const E& val),
// which returns dest + count. The class name is not known, so self is a void*.
// INFERRED: the disassembly pushes only 6 args (add esp,0x18), so this
// declaration has 6 params. The convention and name are unchanged.
// INFERRED: the 5th argument is a pointer-sized struct passed by value, and the
// 6th is an empty tag struct passed by value.

struct E { int v[2]; };
struct Tag { };
struct PtrWrap { const E* p; };

extern "C" int fn_0067ca20(E* dest, unsigned int count, const E* val, void* alloc, PtrWrap val2, Tag tag);

extern "C" E* __fastcall fn_0065ac20(void* self, int unusedEdx, E* dest, unsigned int count, const E& val)
{
    PtrWrap w;
    w.p = &val;
    fn_0067ca20(dest, count, &val, (char*)self + 8, w, Tag());
    return dest + count;
}

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: checked-iterator vector<8-byte element>::erase(first, last); layout from disassembly.
struct Elem { unsigned a, b; };
struct Iter { void* cont; Elem* ptr; };
struct Vec8 {
    void* proxy;
    unsigned pad[2];
    Elem* first;
    Elem* last;
};

extern "C" Iter* __fastcall fn_0065aee0(Vec8* self, int unusedEdx, Iter* out,
                                        void* firstCont, Elem* firstPtr,
                                        void* lastCont, Elem* lastPtr)
{
    out->cont = 0;
    if (!self || firstPtr < self->first || firstPtr > self->last)
        _invalid_parameter_noinfo();
    out->cont = self->proxy;
    out->ptr = firstPtr;
    if (self->first > lastPtr || lastPtr > self->last)
        _invalid_parameter_noinfo();
    if (!out->cont || out->cont != self->proxy)
        _invalid_parameter_noinfo();
    if (out->ptr != lastPtr) {
        Elem* end = self->last;
        Elem* newEnd = out->ptr + (end - lastPtr);
        for (Elem* p = lastPtr; p != end; ++p)
            p[out->ptr - lastPtr] = *p;
        self->last = newEnd;
    }
    return out;
}

// INFERRED: PropDescriptor constructor (12-byte MFPs, auto_ptr<GetSet> return from getset);
// no real header is included to avoid inlining TypedPropertyDescriptor<T> ctor.
void __cdecl operator delete(void*) throw();
extern "C" char g_0083bd70[];
extern "C" void* __cdecl fn_005d2760(void);

struct Local_005d2990_Mfp {
    int a, b, c;
};

struct Local_005d2990_Ref {
    int* _Ref;
    explicit Local_005d2990_Ref(int* p) : _Ref(p) {}
};

struct Local_005d2990_AutoPtr {
    int* _Myptr;
    explicit Local_005d2990_AutoPtr(int* p = 0) throw() : _Myptr(p) {}
    Local_005d2990_AutoPtr(Local_005d2990_AutoPtr& r) throw() : _Myptr(r._Myptr) { r._Myptr = 0; }
    Local_005d2990_AutoPtr(Local_005d2990_Ref r) throw() : _Myptr(r._Ref) {}
    operator Local_005d2990_Ref() throw() {
        int* p = _Myptr;
        _Myptr = 0;
        return Local_005d2990_Ref(p);
    }
    ~Local_005d2990_AutoPtr() {
        if (_Myptr != 0)
            delete _Myptr;
    }
};

// INFERRED: non-POD return prevents extern "C" in MSVC (C2526); C++ __cdecl matches hidden-ret ABI.
Local_005d2990_AutoPtr __cdecl fn_005d2280(Local_005d2990_Mfp getter, Local_005d2990_Mfp setter);

struct Local_005d2990_Base {
    void init(void* cd, const char* name, const char* category,
        Local_005d2990_AutoPtr gs, int flags);
};

extern "C" void* __fastcall fn_005d2990(
    Local_005d2990_Base* self, int unusedEdx,
    const char* name, const char* category,
    Local_005d2990_Mfp getter, Local_005d2990_Mfp setter,
    int flags)
{
    self->init(fn_005d2760(), name, category, fn_005d2280(getter, setter), flags);
    *(void**)self = g_0083bd70;
    return self;
}

// StatsService constructor 00458520. The base DescribedNonCreatable ctor (00458480) is called with "Stats"
// (pushed 00818c5c); the remaining stores are the vtable pointers of the StatsService/Instance/Service bases.
#include "stats/Stats.h"

namespace RBX
{
	namespace Stats
	{
		StatsService::StatsService() // 00458520
		{
		}
	}
}

// INFERRED: shared-count style control block (vptr, use=1, weak=1, ptr); the real type name is unknown.
extern "C" void* fn_006a0920(unsigned size);

struct CountedBlock2008 {
    virtual ~CountedBlock2008() {}
    int use;
    int weak;
    int ptr;
};

struct Holder2008 {
    CountedBlock2008* block;
};

extern "C" Holder2008* __fastcall fn_005c91b0(Holder2008* self, int unusedEdx, int arg1, int arg2)
{
    self->block = 0;
    CountedBlock2008* b = (CountedBlock2008*)fn_006a0920(0x14);
    if (b) {
        b->use = 1;
        b->weak = 1;
        b->ptr = arg1;
        // vptr set by compiler-emitted store (0x839bec)
    }
    self->block = b;
    return self;
}
