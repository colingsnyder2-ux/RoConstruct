// from server: 100% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /arch:SSE /fp:fast
struct V3 { float x, y, z; V3(float a, float b, float c) : x(a), y(b), z(c) {} };
struct P;
V3 g(P* p, const V3& v);
V3 f(P* p, float s)
{
    return g(p, V3(s, s, s));
}
