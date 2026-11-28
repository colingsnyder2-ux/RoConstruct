// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Adapted source byte match unverified.
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

struct _ThrowInfo;
extern "C" __declspec(noreturn) void __stdcall _CxxThrowException(void*, _ThrowInfo*);

extern "C" char g_009291fc;
extern "C" char g_0092e8a0;
extern "C" _ThrowInfo g_008d362c;
extern "C" const char g_0080ba34[];

namespace std {
    // INFERRED: Exception storage follows the verified analog.
    struct bad_cast {
        char storage[12];
        bad_cast(const char*);
    };
}

extern "C" void (__thiscall *g_00802864)(std::bad_cast*, const char*);

__forceinline std::bad_cast::bad_cast(const char* message) {
    g_00802864(this, message);
}

namespace {
    // INFERRED: Types model the observed field offsets and virtual slots.
    struct Value {
        virtual ~Value();
        virtual void unused();
        virtual Value* clone();
    };

    __forceinline Value* cloneValue(Value* value) {
        if (value)
            return value->clone();
        return 0;
    }

    struct Argument {
        void* value;
        Value* owner;

        Argument(void*, Value*);
        ~Argument();
    };

    __forceinline Argument::Argument(void* p, Value* q) : value(p) {
        owner = cloneValue(q);
    }

    __forceinline Argument::~Argument() {
        if (owner)
            delete owner;
    }

    struct Input {
        virtual void unused();
        virtual void get(int, Argument*);
    };

    struct S {
        char padding[64];
        void* value;
        Value* owner;
    };
}

extern "C" int __fastcall fn_00579040(void* self, int unusedEdx, int a1, int a2, int a3);

extern "C" void __fastcall fn_00579100(S* self, int unusedEdx, void* object, Input* input) {
    Argument argument(self->value, self->owner);
    input->get(1, &argument);

    void* result = __RTDynamicCast(object, 0, &g_009291fc, &g_0092e8a0, 0);

    if (!result) {
        std::bad_cast error(g_0080ba34);
        _CxxThrowException(&error, &g_008d362c);
    }

    fn_00579040(self, reinterpret_cast<int>(&argument),
                reinterpret_cast<int>(result),
                reinterpret_cast<int>(reinterpret_cast<char*>(input) + 4),
                reinterpret_cast<int>(&argument));
}
