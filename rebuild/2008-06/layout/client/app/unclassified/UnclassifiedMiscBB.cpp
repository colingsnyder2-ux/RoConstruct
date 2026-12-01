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

// INFERRED: <locale> is not included, because its inline definition of
// codecvt_base::do_always_noconv would conflict with this out-of-line one.
// The class is declared minimally here (no locale::facet base) because the
// mangled name only needs the class name and the method signature.
// INFERRED: the original bytes have an unoptimized frame (push ebp / push ecx /
// store this), so optimization is turned off for this one function.
namespace std {

class codecvt_base
{
protected:
    virtual bool do_always_noconv() const throw();
};

#pragma optimize("", off)
bool codecvt_base::do_always_noconv() const throw()
{
    return true;
}
#pragma optimize("", on)

}

// Derived std::logic_error-style exception ctor: base ctor, then store derived vtable.
struct LogicErrorDerived;

// std::logic_error::logic_error(const std::string&), __thiscall, 1 stack arg
extern "C" LogicErrorDerived* __fastcall fn_00402420(LogicErrorDerived* self, int unusedEdx, const void* msg);

// INFERRED: vtable of the derived exception class (unknown global, address-named)
extern "C" char g_0080b128[];

extern "C" LogicErrorDerived* __fastcall fn_004024a0(LogicErrorDerived* self, int unusedEdx, const void* msg)
{
    fn_00402420(self, 0, msg);
    *(const void**)self = g_0080b128;
    return self;
}
