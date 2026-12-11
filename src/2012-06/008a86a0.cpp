// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE
struct Vector2 { float x, y; Vector2() : x(0), y(0) {} Vector2(float x_, float y_) : x(x_), y(y_) {} };
struct Vector3 { float x, y, z; };
enum NormalId { N0, N1, N2, N3, N4, N5 };
struct Block {
    Vector2 project(const Vector3& v, NormalId id);
};

Vector2 Block::project(const Vector3& v, NormalId id)
{
    Vector2 r;
    switch (id) {
    case N0: r.x = v.y; r.y = v.z; break;
    case N1: r.x = v.z; r.y = v.x; break;
    case N2: r.x = v.x; r.y = v.y; break;
    case N3: r.x = v.z; r.y = v.y; break;
    case N4: r.x = v.x; r.y = v.z; break;
    case N5: r.x = v.y; r.y = v.x; break;
    }
    return r;
}