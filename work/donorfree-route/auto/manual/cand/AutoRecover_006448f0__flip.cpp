// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: no class headers were available, so all types below are file-local stand-ins whose layouts follow the disassembly.
#include <intrin.h>

extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: boost sp_counted_base layout (vtable slot +4 dispose, +8 destroy)
struct sp_counted_base {
    virtual void slot0();
    virtual void dispose();
    virtual void destroy();
    long use_count_;   // +4
    long weak_count_;  // +8

    void weak_release()
    {
        if (_InterlockedDecrement(&weak_count_) == 0)
            destroy();
    }
    void release()
    {
        if (_InterlockedDecrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
};

struct shared_count {
    sp_counted_base* pi_;
    ~shared_count()
    {
        if (pi_ != 0)
            pi_->release();
    }
};

struct InstanceStub;

struct SharedInstance {
    InstanceStub* px;
    shared_count pn;
};

struct Entry {
    InstanceStub* px;
    shared_count pn;
};

struct ServiceProviderStub {
    char pad[0x19c];
    Entry* begin_;   // +0x19c
    Entry* end_;     // +0x1a0
};

// INFERRED: the original callees are __thiscall; fastcall stand-ins with the edx slot filled
// by a value that is already in edx (or unused) so no extra edx setup is emitted.
extern "C" int __fastcall fn_006447b0(ServiceProviderStub* self);
extern "C" int fn_006434f0(void);
extern "C" void fn_005c1790(SharedInstance* out);                 // Creatable<Instance>::create<GeometryService>
extern "C" void fn_00557330(void (*f)(), long* flag);            // boost::call_once
extern "C" void fn_00643d00(void);
extern long g_0097d5e8;
extern "C" shared_count* __fastcall fn_004025b0(shared_count* self, const shared_count* edxDummy, const shared_count* other);
extern "C" void __fastcall fn_0055a8f0(InstanceStub* self, const shared_count* edxDummy, ServiceProviderStub* parent); // Instance::setParent

extern "C" InstanceStub* __fastcall fn_006448f0(ServiceProviderStub* self, int unusedEdx)
{
    InstanceStub* result = (InstanceStub*)fn_006447b0(self);
    if (!result) {
        SharedInstance sp;
        fn_005c1790(&sp);
        result = sp.px;
        fn_00557330(fn_00643d00, &g_0097d5e8);
        unsigned idx = (unsigned)fn_006434f0();
        if (idx >= (unsigned)(self->end_ - self->begin_))
            _invalid_parameter_noinfo();
        Entry* e = &self->begin_[idx];
        e->px = sp.px;
        fn_004025b0(&e->pn, &sp.pn, &sp.pn);
        fn_0055a8f0(result, &sp.pn, self);
    }
    return result;
}
