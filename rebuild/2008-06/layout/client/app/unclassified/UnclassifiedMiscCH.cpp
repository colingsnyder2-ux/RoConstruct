#include <intrin.h>
#include <stdlib.h>

// INFERRED: the CRT header does not declare this here, so declare it locally as an imported function.
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: minimal local stand-ins for the types used, since no header excerpt was provided.
namespace RBX {
    class Instance {
    public:
        void setParent(Instance* parent);
    };
}

namespace boost {
    void call_once(void (*f)(), long& flag);
}

extern "C" int __fastcall fn_00457b60(void* self, int unusedEdx);
extern "C" int fn_00458590(void* outPtr);
extern "C" int fn_00455ea0(void);
extern "C" void fn_00456400(void);

namespace {

struct CountBase {
    virtual void dispose() = 0;   // slot 0
    virtual void destroy() = 0;   // slot 1
    long use_count_;
    long weak_count_;
};

// boost::detail::shared_count
struct SharedCount {
    CountBase* pi_;
    SharedCount& assign(const SharedCount& o);
    ~SharedCount()
    {
        if (pi_) {
            if (_InterlockedDecrement(&pi_->use_count_) == 0) {
                pi_->dispose();
                if (_InterlockedDecrement(&pi_->weak_count_) == 0)
                    pi_->destroy();
            }
        }
    }
};

struct SharedHolder {
    RBX::Instance* px;
    SharedCount pn;
};

struct Elem {
    RBX::Instance* px;
    SharedCount pn;
};

long g_onceFlag;

}

// boost::detail::shared_count::operator=
extern "C" SharedCount* __fastcall fn_004025b0(SharedCount* self, int unusedEdx, const SharedCount* o);

extern "C" RBX::Instance* __fastcall fn_00458610(char* self, int unusedEdx)
{
    int r = fn_00457b60(self, 0);
    if (r != 0)
        return (RBX::Instance*)r;

    SharedHolder h;
    h.pn.pi_ = 0;
    fn_00458590(&h);
    RBX::Instance* inst = h.px;

    boost::call_once(fn_00456400, g_onceFlag);

    unsigned idx = (unsigned)fn_00455ea0();
    Elem* begin = *(Elem**)(self + 0x19c);
    Elem* end   = *(Elem**)(self + 0x1a0);
    if (idx >= (unsigned)(end - begin))
        _invalid_parameter_noinfo();

    Elem* e = *(Elem**)(self + 0x19c) + idx;
    e->px = h.px;
    fn_004025b0(&e->pn, 0, &h.pn);

    inst->setParent((RBX::Instance*)self);
    return inst;
}

#include <stdio.h>

// INFERRED: 0x082450c is the FilePacketLogger vftable stored by the original
// deleting destructor; the byte check masks relocation operands.
extern "C" char g_082450c[];

// INFERRED: base destructor func_004baa40, thiscall with no stack arguments.
extern "C" void __fastcall fn_004baa40(void* self);

// INFERRED: compiler-generated vector deleting destructor, written out by hand
// so its body/flags match the original.
extern "C" void* __fastcall fn_004ab7f0(void* self, int unusedEdx, unsigned int flags)
{
    void* stream = *reinterpret_cast<void**>(reinterpret_cast<char*>(self) + 0x20c);
    *reinterpret_cast<void**>(self) = g_082450c;
    if (stream)
        fclose((FILE*)stream);
    fn_004baa40(self);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

#include <ostream>
#include <new>

// INFERRED: this is the out-of-line copy of std::basic_ostream<char>::sentry::sentry(ostream&).
// Layout: [0] = _Myostr reference, [4] = _Ok.
extern "C" std::ostream::sentry* __fastcall fn_0044a320(std::ostream::sentry* self, int unusedEdx, std::ostream* os)
{
    return new (self) std::ostream::sentry(*os);
}

// INFERRED: standalone instance of std::basic_ostream<char>::sentry::~sentry (MSVC 2008 STL).
extern "C" void __fastcall fn_0044a3d0(std::ostream::sentry* self, int unusedEdx)
{
    self->~sentry();
}

// INFERRED: shared_count ctor from (pointer, deleter), as boost sp_counted_impl_pd; the catch calls deleter(p) and rethrows.
struct Instance;
struct Deleter {
    void operator()(Instance* p) const;
};

struct sp_counted_base {
    virtual ~sp_counted_base() {}
    virtual void dispose() = 0;
    int use_count;
    int weak_count;
};

// INFERRED: vtable comes from this real class instead of a hardcoded address.
struct sp_counted_impl : sp_counted_base {
    Instance* ptr;
    sp_counted_impl(Instance* p) : ptr(p) { use_count = 1; weak_count = 1; }
    virtual void dispose() { Deleter()(ptr); }
};

extern "C" void* fn_006a0920(int size);

struct shared_count {
    sp_counted_base* pi;
};

extern "C" shared_count* __fastcall fn_00456410(shared_count* self, int unusedEdx, Instance* p, Deleter d)
{
    self->pi = 0;
    try {
        void* mem = fn_006a0920(0x14);
        sp_counted_base* b = 0;
        if (mem)
            b = new (mem) sp_counted_impl(p);
        self->pi = b;
    } catch (...) {
        d(p);
        throw;
    }
    return self;
}
