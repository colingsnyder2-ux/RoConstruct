// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct V3 { float x, y, z; V3(){} V3(float a, float b, float c) : x(a), y(b), z(c) {} };
struct Ray {
    virtual ~Ray() {}
    V3 o, d;
    Ray(const V3& a, const V3& b) : o(a), d(b) {}
};
Ray __cdecl f(const V3& a, const V3& b)
{
    return Ray(a, V3(b.x - a.x, b.y - a.y, b.z - a.z));
}
