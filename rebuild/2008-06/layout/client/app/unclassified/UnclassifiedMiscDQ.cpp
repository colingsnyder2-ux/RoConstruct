// INFERRED: no Name header was shown, so I declare a minimal RBX::Name locally for the call.
namespace RBX {
class Name {
public:
    static const Name& declare(const char* name, int index);
};
}

// INFERRED: the global at 0x96ee40 holds the returned reference, so it is a reference to Name.
// Its initializer is the dynamic initializer this file defines.
const RBX::Name& tag_ldraw_filename = RBX::Name::declare("ldraw_filename", -1);

// INFERRED: the callee at 0x5428f0 carries the same mangled name as the target, so
// it cannot be declared as a second SortedVertex constructor. It is declared here
// as a C-linkage __fastcall helper, as the fixed naming convention requires.
extern "C" void __fastcall fn_005428f0(void* self, int unusedEdx);

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    // INFERRED: member layout is unknown, so only a placeholder is declared.
    class SortedVertex {
    public:
        SortedVertex();
        Real mData[3];
    };
};

template <class Real>
ConvexHull2<Real>::SortedVertex::SortedVertex()
{
    fn_005428f0(this, 0);
}

template class ConvexHull2<float>::SortedVertex;

}

#include <stdlib.h>

// INFERRED: the CRT header did not declare this, so declare it as a dllimport (the call goes through an IAT slot).
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);

// INFERRED: this is a checked-iterator operator++ (element size 0x28).
// Layout: [0] = container pointer, [4] = current element pointer.
struct FnCont_00542930 {
    int pad[4];
    char* endPtr; // +0x10
};

struct FnIter_00542930 {
    void* cont;
    char* ptr;
};

// INFERRED: the call-site pushes no stack args, so the declared stack params are dropped.
extern "C" unsigned char __fastcall fn_00402410(void* self, int unusedEdx);
extern "C" FnCont_00542930* __fastcall fn_00402400(void* self, int unusedEdx);

extern "C" FnIter_00542930* __fastcall fn_00542930(FnIter_00542930* self, int unusedEdx)
{
    if (!fn_00402410(self, 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(self->ptr < fn_00402400(self, 0)->endPtr)) {
        _invalid_parameter_noinfo();
    }
    self->ptr += 0x28;
    return self;
}

// INFERRED: ATL CRegParser::SkipAssignment (thiscall member, ecx = this, ret 4).
// INFERRED: fn_00402060 is CRegParser::NextToken; it is called with ecx = this
// after the first call, so it is declared __fastcall with the object first.
// INFERRED: fn_00402000 is CRegParser::SkipWhiteSpace.
extern "C" int __fastcall fn_00402060(void* self, int unusedEdx, char* token);
extern "C" int __fastcall fn_00402000(void* self, int unusedEdx);

#define FAILED(hr) (((long)(hr)) < 0)

extern "C" long __fastcall fn_00402220(void* self, int unusedEdx, char* szToken)
{
    char szValue[4096];
    long hr;

    if (*szToken == '=')
    {
        if (FAILED(hr = fn_00402060(self, 0, szToken)))
            return hr;
        fn_00402000(self, 0);
        if (FAILED(hr = fn_00402060(self, 0, szValue)))
            return hr;
        if (FAILED(hr = fn_00402060(self, 0, szToken)))
            return hr;
    }
    return 0;
}

// INFERRED: the disassembly pushes only one argument to fn_00543640, so it is declared
// with one parameter here instead of the two in the supplied declaration.
extern "C" int fn_00543640(int a1);
extern "C" int fn_0054c630(int a1);

extern "C" int fn_0054c610(int a1)
{
    return fn_0054c630(fn_00543640(a1));
}
