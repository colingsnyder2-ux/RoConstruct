// RenderCoordFix2008: server-exact Feature::getRenderCoord (src/2008-06/0060a490.cpp, 100% masked).
// Stand-in callees bridged by target call-site identity (runtimeCast->__RTDynamicCast,
// localTransform->computeLocalCoordinateFrame, convert->getCoordinateFrame,
// get->CoordinateFrame::operator*, RTTI type descriptors). Body stripped from layout Feature.cpp (snapshot only).
// from server: 100% by king_originala
struct Matrix3 {
    float m[9];
};

struct Transform {
    Matrix3 rotation;
    float x, y, z;

    const Transform& get() const;
};

struct Part {
    Transform convert(const Transform& value);
};

extern char instanceType;
extern char partType;

extern "C" void* __cdecl runtimeCast(
    void* object, long displacement, void* sourceType,
    void* destinationType, int isReference);

struct Feature {
    char padding[0x104];
    void* object;

    Transform localTransform();
    };
namespace G3D { class CoordinateFrame; }
namespace RBX { class Feature {
protected:
    bool getRenderCoord(G3D::CoordinateFrame& out) const;
}; }

bool RBX::Feature::getRenderCoord(G3D::CoordinateFrame& out) const
{
    Transform& result = reinterpret_cast<Transform&>(out);
    ::Feature* self = (::Feature*)this;
    Part* part = static_cast<Part*>(
        runtimeCast(self->object, 0, &instanceType, &partType, 0));

    if (part) {
        Transform local = self->localTransform();
        const Transform& value = part->convert(local).get();

        result.rotation = value.rotation;
        result.x = value.x;
        result.y = value.y;
        result.z = value.z;
        return true;
    }

    return false;
}
