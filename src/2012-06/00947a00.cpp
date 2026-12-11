// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct P0 { virtual ~P0(); };
struct P1 { virtual void p1(); };
struct Base : P0, P1 { Base(int); virtual ~Base(); };
struct Sp { void* px; Sp():px(0){} ~Sp(); };
extern unsigned char g_level;
void track(int, const char*, void*);
struct CloneTool : Base {
    char pad[0x2c];
    void* a;
    Sp m;
    CloneTool(int a);
    virtual ~CloneTool();
    virtual void p1();
};
CloneTool::CloneTool(int a) : Base(a), a(0)
{
    if (g_level) track(g_level, "CloneTool created: %p", this);
}
