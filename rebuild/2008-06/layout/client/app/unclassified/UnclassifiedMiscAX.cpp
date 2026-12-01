extern "C" char g_0097a88c[];
extern "C" char g_0097a980[];
// INFERRED: no native class header available; file-local layout mirrors the verified analog.
struct Local_005e2420_Instance {
    char padding[0x288];
    float value;
};

extern "C" int fn_004651c0(int a1);
extern "C" void __fastcall fn_0040db00(Local_005e2420_Instance* self, int unusedEdx, void* descriptor);
extern "C" void* __fastcall fn_0056b620(void* self, int unusedEdx, void* source);
extern "C" void __fastcall fn_005e1f00(void* self, int unusedEdx, const float* value, int flags);
extern "C" void __fastcall fn_00555350(int self);

extern "C" void __fastcall fn_005e2420(Local_005e2420_Instance* self, int unusedEdx, float v)
{
    if (v != self->value) {
        self->value = v;
        fn_0040db00(self, 0, (void*)(unsigned)g_0097a980);
        void* entry = fn_0056b620((void*)(unsigned)g_0097a88c, 0, self->padding + 0x14);
        if (entry)
            fn_005e1f00((char*)entry + 0x10, 0, &v, 0);
        int provider = fn_004651c0((int)self);
        if (provider)
            fn_00555350(provider);
    }
}

extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)

// INFERRED: minimal local boost::shared_ptr layout; real headers not shown.
struct CountBase {
    virtual void dispose() = 0;
    virtual void destroy() = 0;
    long use_count_;
    long weak_count_;
    void weak_release() {
        if (_InterlockedDecrement(&weak_count_) == 0)
            destroy();
    }
    void release() {
        if (_InterlockedDecrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
};

struct SharedCount {
    CountBase* pi;
    SharedCount() : pi(0) {}
    ~SharedCount() {
        if (pi)
            pi->release();
    }
};

struct SharedPartPtr {
    void* px;
    SharedCount pn;
};

struct PartInstance;
struct PartHolder {
    char pad0[0x1a0];
    void* part;
    SharedCount partCount;
};
struct PartArg {
    char pad0[0x148];
    PartInstance* part;
};

// INFERRED: callees may throw, so the temp gets an EH frame (extern "C" is nothrow under /EHsc otherwise).
extern "C" SharedPartPtr* fn_00618a40(SharedPartPtr* ret, PartInstance* p) throw(...);
extern "C" SharedCount* __fastcall fn_004025b0(SharedCount* self, int unusedEdx, SharedCount* other) throw(...);

extern "C" void __fastcall fn_005fbff0(PartHolder* self, int unusedEdx, PartArg* arg)
{
    SharedPartPtr tmp;
    SharedPartPtr* r = fn_00618a40(&tmp, arg->part);
    self->part = r->px;
    fn_004025b0(&self->partCount, 0, &r->pn);
}

#include <stdio.h>
#include <time.h>
#include <string>

// INFERRED: object layout; only the FILE* at +4 is used by this function.
struct LogFile {
    int unknown0;
    FILE* file;
};

extern "C" int __fastcall fn_00509f30(void* self, int unusedEdx);

extern "C" int __fastcall fn_00509f30(void* self, int unusedEdx)
{
    LogFile* me = (LogFile*)self;
    __time64_t t;
    if (_time64(&t) == (__time64_t)-1) {
        std::string msg("[Error getting time]");
        if (me->file != 0) {
            // INFERRED: the disassembly calls the function's own address here.
            fn_00509f30(me, 0);
            // INFERRED: the format string at 0x827ab4 is assumed to be "%s".
            fprintf(me->file, "%s", msg.c_str());
        }
    }
    // INFERRED: return value is not used by the code; eax is left as is.
    return 0;
}
