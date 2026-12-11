// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
namespace G3D { class Vector3 { public: float x, y, z; }; }
namespace RBX {
class Face
{
public:
    G3D::Vector3 c0, c1, c2, c3;
    G3D::Vector3 getAxis(int i) const;
    void minMax(const G3D::Vector3& point, const G3D::Vector3& normal, float& min, float& max) const;
    static bool hasOverlap(const Face& f0, const Face& f1, float byAtLeast);
};
bool Face::hasOverlap(const Face& f0, const Face& f1, float byAtLeast)
{
    for (int i = 0; i < 2; ++i)
    {
        G3D::Vector3 axis = f0.getAxis(i);
        float f0min, f0max;
        f0.minMax(f0.c0, axis, f0min, f0max);
        float f1min, f1max;
        f1.minMax(f0.c0, axis, f1min, f1max);
        if (f0min > (f1max - byAtLeast) || (f1min + byAtLeast) > f0max)
            return false;
    }
    return true;
}
}