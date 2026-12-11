// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Vt { void (*mgr)(char*, char*, int); };
struct Fn {
    Vt* vt;
    int pad;
    char buf[24];
    ~Fn()
    {
        if (vt) {
            char* b = buf;
            void (*fn)(char*, char*, int) = vt->mgr;
            if (fn) fn(b, b, 2);
            vt = 0;
        }
    }
};
struct Member { void set(Fn* f); };
struct C {
    char pad[0xd0];
    Member m;
    void f(Fn fn);
};
void C::f(Fn fn)
{
    m.set(&fn);
}
