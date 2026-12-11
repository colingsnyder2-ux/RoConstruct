// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
#include <string>
struct P0 { virtual ~P0(); };
struct P1 { virtual void p1(); };
struct Base : P0, P1 { Base(int); virtual ~Base(); };
extern unsigned char g_level;
void track(int, const char*, void*);
struct NewNullTool : Base {
    char pad[0x2c];
    std::string m;
    NewNullTool(int a);
    virtual ~NewNullTool();
    virtual void p1();
};
NewNullTool::NewNullTool(int a) : Base(a), m("ArrowCursor")
{
    if (g_level) track(g_level, "GrabTool created: %p", this);
}
