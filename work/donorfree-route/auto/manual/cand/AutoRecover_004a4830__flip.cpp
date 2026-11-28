// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <typeinfo>

// INFERRED: minimal local stand-ins for the reflection types (no headers were provided).
struct ValueHolder {
    virtual ~ValueHolder() {}
    virtual void unused1() {}
    virtual ValueHolder* clone() const = 0;
};

struct ReflValue {
    void* type;
    ValueHolder* holder;
    ReflValue(const ReflValue& o)
        : type(o.type)
    {
        ValueHolder* h = o.holder;
        holder = h ? h->clone() : 0;
    }
    ~ReflValue() { if (holder) delete holder; }
};

struct ArgSource {
    virtual void unusedSlot0() {}
    virtual void get(int index, ReflValue* out) = 0;
};

struct InstanceBase {
    virtual ~InstanceBase() {}
};

struct TargetClass : InstanceBase {};

// RBX::Reflection::Value::convert<int>
extern "C" int& __fastcall fn_0056ea60(ReflValue* self, int unusedEdx);

struct SetterDesc {
    char pad[0x38];
    void (__thiscall *fn)(void*, int);   // +0x38
    int adj;                             // +0x3c
    ReflValue defVal;                    // +0x40 (type), +0x44 (holder)
};

extern "C" void __fastcall fn_004a4830(SetterDesc* self, int unusedEdx, InstanceBase* instance, ArgSource* args)
{
    ReflValue v(self->defVal);

    args->get(1, &v);

    TargetClass* t = dynamic_cast<TargetClass*>(instance);
    if (!t)
        throw std::bad_cast("bad cast");

    int& i = fn_0056ea60(&v, 0);
    self->fn((char*)t + self->adj, i);
}
