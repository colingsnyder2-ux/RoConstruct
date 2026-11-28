// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: packet START FROM THIS analog shape (base ctor, inline vtable stores,
// Control member, temporary String passed by const reference to setName).
#include <new>

struct String;
extern void (__thiscall *stringConstruct)(String*, const char*);
extern void (__thiscall *stringDestroy)(String*);

struct String {
    char storage[28];
    String(const char*);
    ~String();
};

__forceinline String::String(const char* text) {
    stringConstruct(this, text);
}

__forceinline String::~String() {
    stringDestroy(this);
}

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

// INFERRED: base ctor takes only ecx; original never writes edx.
extern "C" void __fastcall fn_005c3960(void* self);
extern "C" void __fastcall fn_0055af90(void* self, const String& value);

struct Base {
    unsigned long storage[0x130 / 4];
    Base();
    ~Base();
};

__forceinline Base::Base() {
    fn_005c3960(this);
}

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

struct Control {
    void* pointer;
    Control();
    ~Control();
};

__forceinline Control::Control() {
    pointer = 0;
}

struct S : ObjectBase {
    Control control;
    static void* operator new(unsigned int, void* p) { return p; }
    void setValue(const String&);
    __forceinline S() { setValue(String("Value")); }
};

extern "C" S* __fastcall fn_005c3ab0(S* self) {
    return new (self) S;
}
