// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

namespace G3D {
class Vector3;

template<class T>
class Array {
public:
    void resize(int, bool);
};
}

// INFERRED: Array pointer is passed as a cdecl argument.
extern "C" void __cdecl fn_00502f40(G3D::Array<G3D::Vector3>* self)
{
    self->resize(0, false);
}
