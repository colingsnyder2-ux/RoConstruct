// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP Z2: server-exact mined unit src/2008-06/0042d0f0.cpp for 0042d0f0 (unit-local names)
#define Deleter Deleter_42d0f0
#define Control Control_42d0f0
#define S S_42d0f0
#define controlVtable controlVtable_42d0f0
// from server: 100% by king_originala
#pragma optimize("y", off)

void* __cdecl operator new(unsigned int);
extern void* controlVtable[];

struct Deleter {
    void operator()(void*) const;
};



struct Control {
    void** vtable;
    int strong;
    int weak;
    void* object;
    Deleter deleter;

    Control(void*, const Deleter&);
};

inline Control::Control(void* p, const Deleter& d)
    : strong(1), weak(1), deleter(d)
{
    vtable = controlVtable;
    object = p;
}

struct S {
    Control* control;
    S(void*, Deleter);
};

S::S(void* p, Deleter d) : control(0)
{
    try {
        control = new Control(p, d);
    }
    catch (...) {
        d(p);
        throw;
    }
}
