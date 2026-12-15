// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: no class header was provided, so this minimal ConvexHull2 template
// is declared locally to produce the right mangled name. The members of
// SortedVertex are guesses, and the body forwards to fn_00544500 and returns
// its result as a bool.

namespace std {
class _Iterator_base_aux { // INFERRED: exe name ?_Same_container@_Iterator_base_aux@std@@QBE_NABV12@@Z (class)
public:
    bool _Same_container(const _Iterator_base_aux&) const;
};
}
extern "C" __declspec(dllimport) void __cdecl _invalid_parameter_noinfo(void);
extern "C" char __fastcall fn_00402410(void* self, int unusedEdx);

// INFERRED: checked vector iterator operator- (body AutoRecover_00544500.cpp).
extern "C" int __fastcall fn_00544500(void* self, int unusedEdx, void* other)
{
    struct VecIter { int proxy; int* ptr; };
    VecIter* a = (VecIter*)self;
    VecIter* b = (VecIter*)other;
    if (!fn_00402410(self, 0) ||
        !reinterpret_cast<std::_Iterator_base_aux*>(self)->_Same_container(
            *reinterpret_cast<std::_Iterator_base_aux*>(other))) {
        _invalid_parameter_noinfo();
    }
    return (int)(a->ptr - b->ptr);
}

namespace Wml {

template <class Real>
class ConvexHull2 {
public:
    class SortedVertex {
    public:
        // INFERRED: layout of the members is a guess (a 2D point plus an index)
        Real x, y;
        int  index;

        bool operator==(const SortedVertex& rkV) const;
    };
};

template <>
bool ConvexHull2<float>::SortedVertex::operator==(const SortedVertex& rkV) const
{
    return fn_00544500(const_cast<SortedVertex*>(this), 0, (void*)&rkV);
}

} // namespace Wml
