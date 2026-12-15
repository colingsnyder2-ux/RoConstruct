// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 004e5b40 G3D::_WeakPtr deleting destructor as its own unit (hand-written: compiler-generated ??_G; vtable forced by an instantiated factory) // PARKED: extra COMDAT make<> forcing vtable fails thr5
// roc-sym: ??_G_WeakPtr@G3D@@UAEPAXI@Z
namespace G3D {
// INFERRED: _WeakPtr is an empty polymorphic base (vptr only) with an inline virtual destructor (see AutoRecover_004e5b40.cpp).
class _WeakPtr {
public:
    virtual ~_WeakPtr() {}
};
}

template<class T> T* make() { return new T; }
template G3D::_WeakPtr* make<G3D::_WeakPtr>();
