// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
void logf(unsigned char level, const char* fmt, ...);
extern unsigned char g_level;
struct Geometry {
    char pad[0x10c];
    void* owner;
    void f(void* p);
};
void Geometry::f(void* p)
{
    owner = p;
    if (g_level)
        logf(g_level, "Owner %p set on primitive %p", p, p, 0);
}
