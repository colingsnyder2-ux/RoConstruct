// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <new>

namespace Wml {
template <class Real> class ConvexHull3 {
public:
    class Triangle;
};
// INFERRED: layout is not visible from this function; only the pointer is used.
template <class Real>
class ConvexHull3<Real>::Triangle {
public:
    int m_iDummy;
};
}

// INFERRED: the destructor body at 0x540440 is called with ecx = this and no
// stack arguments, so only the object pointer is passed (ecx under __fastcall).
extern "C" int __fastcall fn_00540440(void* self);

// INFERRED: the original was built without optimization (ebp frame, this spilled
// to a local), so optimization is switched off for this function.
#pragma optimize("", off)

// Scalar deleting destructor of Wml::ConvexHull3<float>::Triangle.
extern "C" void* __fastcall fn_00540410(Wml::ConvexHull3<float>::Triangle* self, int unusedEdx, unsigned int flags)
{
    fn_00540440(self);
    if (flags & 1)
        ::operator delete((void*)self);
    return self;
}

#pragma optimize("", on)
