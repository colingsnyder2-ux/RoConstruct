// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// INFERRED: no Ogre header is visible, so the types are declared opaquely here.
namespace Ogre {
    class Radian;
    class Vector3;
    class Quaternion;
}

// INFERRED: the callee is Ogre::Quaternion::Quaternion(const Radian&, const Vector3&),
// a __thiscall constructor that returns nothing the target uses. It is declared with the
// fn_<addr> C-linkage convention.
extern "C" void __fastcall fn_005426f0(Ogre::Quaternion* self, int unusedEdx,
                                       const Ogre::Radian& angle, const Ogre::Vector3& axis);

// INFERRED: the layout of the object is a guess. The Radian is taken as the object itself
// (its address is passed). A pointer to a Vector3 sits at offset 0x10, and the code pushes
// that pointer value as the reference argument.
struct AxisAngleHolder {
    char pad[0x10];
    const Ogre::Vector3* axis;
};

extern "C" Ogre::Quaternion* __fastcall fn_00540660(AxisAngleHolder* self, int unusedEdx,
                                                    Ogre::Quaternion* out)
{
    fn_005426f0(out, 0,
                *reinterpret_cast<const Ogre::Radian*>(self),
                *self->axis);
    return out;
}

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

}

namespace Wml {
template class ConvexHull2<float>::SortedVertex;
}
