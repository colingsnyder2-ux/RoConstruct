// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>
#include <string>

// INFERRED: vtable globals referenced by ObjectBase ctor (real symbols unknown).
extern "C" char g_00838c04[];
extern "C" char g_00838bf8[];
extern "C" char g_00838bf0[];
extern "C" char g_00838be8[];
extern "C" char g_00838bd8[];
extern "C" char g_00838bc8[];
extern "C" char g_00838bb8[];
extern "C" char g_00838ba8[];
extern "C" char g_00838b98[];
extern "C" char g_00838b88[];

extern "C" void __fastcall fn_005c3960(void* self, int unusedEdx);
extern "C" void __fastcall fn_0055af90(void* self, int unusedEdx, const std::string& value);

struct Base {
    unsigned long storage[0x130 / 4];
    Base();
    ~Base();
};

__forceinline Base::Base() {
    fn_005c3960(this, 0);
}

__forceinline Base::~Base() {}

struct ObjectBase : Base {
    void* object;
    ObjectBase();
    ~ObjectBase();
};

__forceinline ObjectBase::ObjectBase() {
    storage[0x00 / 4] = (unsigned long)g_00838c04;
    storage[0x10 / 4] = (unsigned long)g_00838bf8;
    storage[0x14 / 4] = (unsigned long)g_00838bf0;
    storage[0x20 / 4] = (unsigned long)g_00838be8;
    storage[0x24 / 4] = (unsigned long)g_00838bd8;
    storage[0x44 / 4] = (unsigned long)g_00838bc8;
    storage[0x64 / 4] = (unsigned long)g_00838bb8;
    storage[0x84 / 4] = (unsigned long)g_00838ba8;
    storage[0xa4 / 4] = (unsigned long)g_00838b98;
    storage[0xc4 / 4] = (unsigned long)g_00838b88;
    object = 0;
}

__forceinline ObjectBase::~ObjectBase() {}

struct Control {
    void* pointer;
    Control();
    ~Control();
};

__forceinline Control::Control() {
    pointer = 0;
}

__forceinline Control::~Control() {}

struct S : ObjectBase {
    Control control;
    S();
    void setValue(const std::string& v) {
        fn_0055af90(this, 0, v);
    }
};

S::S() {
    setValue(std::string("Value"));
}

extern "C" S* __fastcall fn_005c3ab0(S* self, int unusedEdx) {
    return new (self) S;
}