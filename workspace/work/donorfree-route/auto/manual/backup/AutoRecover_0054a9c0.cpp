// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Scalar deleting destructor of Wml::ConvexHull3<float>::Triangle
// (??_GTriangle@?$ConvexHull3@M@Wml@@UAEPAXI@Z).

#include <new>

// INFERRED: fn_00548a90 is Triangle::~Triangle (the destructor body). The
// original call pushes no stack arguments and only sets ecx = this.
extern "C" int __fastcall fn_00548a90(void* self, int unusedEdx);

// INFERRED: vendor code compiled without optimization (frame pointer, 'this'
// spilled to a local), so optimization is disabled for this function.
#pragma optimize("", off)

extern "C" void* __fastcall fn_0054a9c0(void* self, int unusedEdx, unsigned int flags)
{
    fn_00548a90(self, 0);
    if (flags & 1)
        ::operator delete(self);
    return self;
}

#pragma optimize("", on)
