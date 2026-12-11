// from server: 100% by lenkuti
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD
struct Target {
    void f(int argument);
};

struct Link {
    char padding[0x1c];
    Target* volatile target;
};

struct CRobloxModule {
    char padding[0x3c];
    Link* volatile link;
    void f(int argument);
};

void CRobloxModule::f(int argument)
{
    Link* lnk = link;
    lnk->target->f(argument);
}
