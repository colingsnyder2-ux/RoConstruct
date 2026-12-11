// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
#include <math.h>
namespace G3D {
class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    float dot(const Vector3& rkVector) const { return x * rkVector.x + y * rkVector.y + z * rkVector.z; }
};
class Plane {
private:
    Vector3 _normal;
    float _distance;
public:
    Plane(const Vector3& point0, const Vector3& point1, const Vector3& point2);
    virtual ~Plane() {}
    void getEquation(Vector3& normal, double& d) const;
    void getEquation(Vector3& normal, float& d) const;
};
}
namespace RBX {
class Face
{
public:
    G3D::Vector3 c0, c1, c2, c3;
    const G3D::Vector3& operator[](int i) const { return (&c0)[i]; }
    Face projectOverlapOnMe(const Face& other) const;
    static bool overlapWithinPlanes(const Face& f0, const Face& f1, float tolerance);
};
bool Face::overlapWithinPlanes(const Face& f0, const Face& f1, float tolerance)
{
    for (int i = 0; i < 2; ++i)
    {
        const Face& face = i == 0 ? f0 : f1;
        const Face& otherFace = i == 0 ? f1 : f0;
        G3D::Plane p0(face.c0, face.c1, face.c3);
        G3D::Vector3 normal;
        float distance;
        p0.getEquation(normal, distance);
        Face overlapOn1 = otherFace.projectOverlapOnMe(face);
        for (int j = 0; j < 4; ++j)
        {
            if (fabs(overlapOn1[j].dot(normal) + distance) > tolerance)
                return false;
        }
    }
    return true;
}
}
