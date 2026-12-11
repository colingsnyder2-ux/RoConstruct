// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
#include <math.h>
namespace G3D {
inline float square(float x) { return x * x; }
class Vector3 { public: float x, y, z; };
class Matrix3 {
public:
    float elt[3][3];
    Matrix3() {}
    static Matrix3 fromAxisAngleFast(const Vector3& _normalizedAxis, float fRadians);
};
Matrix3 Matrix3::fromAxisAngleFast(const Vector3& _normalizedAxis, float fRadians) {
    Matrix3 m;
    float fCos  = cos(fRadians);
    float fSin  = sin(fRadians);
    float fOneMinusCos = 1.0 - fCos;
    float fX2   = square(_normalizedAxis.x);
    float fY2   = square(_normalizedAxis.y);
    float fZ2   = square(_normalizedAxis.z);
    float fXYM  = _normalizedAxis.x * _normalizedAxis.y * fOneMinusCos;
    float fXZM  = _normalizedAxis.x * _normalizedAxis.z * fOneMinusCos;
    float fYZM  = _normalizedAxis.y * _normalizedAxis.z * fOneMinusCos;
    float fXSin = _normalizedAxis.x * fSin;
    float fYSin = _normalizedAxis.y * fSin;
    float fZSin = _normalizedAxis.z * fSin;
    m.elt[0][0] = fX2 * fOneMinusCos + fCos;
    m.elt[0][1] = fXYM - fZSin;
    m.elt[0][2] = fXZM + fYSin;
    m.elt[1][0] = fXYM + fZSin;
    m.elt[1][1] = fY2 * fOneMinusCos + fCos;
    m.elt[1][2] = fYZM - fXSin;
    m.elt[2][0] = fXZM - fYSin;
    m.elt[2][1] = fYZM + fXSin;
    m.elt[2][2] = fZ2 * fOneMinusCos + fCos;
    return m;
}
}