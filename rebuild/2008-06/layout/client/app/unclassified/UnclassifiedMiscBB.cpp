#include <set>

// INFERRED: the owning class is unknown. The disassembly only shows a std::set<int>
// at offset 0xc, whose _Tree destructor is called; the 12 bytes before it are padding.
struct Holder547020 {
    int pad[3];
    std::set<int> items;
};

extern "C" void __fastcall fn_00547020(Holder547020* self, int unusedEdx)
{
    typedef std::set<int> IntSet;
    self->items.~IntSet();
}

extern "C" int __fastcall fn_005444a0(void* self, int unusedEdx, int a1, int a2);

// INFERRED: __thiscall, ecx = this; passes (this->field10, this) to helper with ecx = arg1, returns arg1.
extern "C" int __fastcall fn_0054c1d0(void* self, int unusedEdx, int arg1)
{
    int field10 = *(int*)((char*)self + 0x10);
    fn_005444a0((void*)arg1, 0, field10, (int)self);
    return arg1;
}

// INFERRED: identity function, returns first stack arg
extern "C" int fn_0054c630(int arg)
{
    return arg;
}

#include <string>
#include <stdexcept>

// INFERRED: derived class of std::logic_error (vtable 0x80b11c); ctor takes a string ref.
struct DerivedLogicError : public std::logic_error {
    DerivedLogicError(const std::string& msg);
};

DerivedLogicError::DerivedLogicError(const std::string& msg) : std::logic_error(msg) {}

extern "C" DerivedLogicError* __fastcall fn_00402480(DerivedLogicError* self, int unusedEdx, const std::string& msg) {
    return new (self) DerivedLogicError(msg);
}

// INFERRED: returns arg + 4 (pointer to a sub-object at offset 4); target is unnamed so fixed fn_ name is used.
extern "C" char* fn_0054c640(char* self)
{
    return self + 4;
}

// INFERRED: unnamed class; callee takes 3 stack args per the convention note,
// but the target pushes only one (field at +0x18), so the others are unused here.
struct Fn54cec0Obj {
    char pad[0x18];
    int field18;
};

extern "C" char *fn_00541da0(char* self);

extern "C" int __fastcall fn_0054cec0(Fn54cec0Obj* self, int unusedEdx)
{
    // INFERRED: the callee is a plain cdecl-style call with one pushed arg and
    // caller-cleanup (add esp, 4), so it is declared separately here.
    return ((int (__cdecl*)(int))fn_00541da0)(self->field18);
}

// INFERRED: no class header was supplied, so this is a minimal local
// reconstruction of Wml::AxisAlignedBox2 with only what XMin needs.
namespace Wml {

template <class Real>
class AxisAlignedBox2 {
public:
    Real& XMin();
private:
    Real m_fXMin, m_fXMax, m_fYMin, m_fYMax;
};

template <class Real>
Real& AxisAlignedBox2<Real>::XMin()
{
    return m_fXMin;
}

// Force emission of the float instantiation of XMin.
template float& AxisAlignedBox2<float>::XMin();

}

namespace Wml {

// INFERRED: no class header was provided. The real layout is unknown, so this
// declares only what the function needs: an int member at offset 0x1c
// (likely the hull's quantity, m_iHQuantity), with padding before it.
template <class Real>
class ConvexHull2 {
public:
    int GetQuantity() const { return m_iHQuantity; }

private:
    char m_pad[0x1c];
    int m_iHQuantity;
};

template int ConvexHull2<float>::GetQuantity() const;

} // namespace Wml
