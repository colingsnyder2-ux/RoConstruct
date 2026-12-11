// from server: 83% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) Str { ~Str(); char d[0x1c]; };
struct Vt { void* a; void (__cdecl *destroy)(char*); };
struct Link { Link* next; };
struct Elem {
    Str s;
    int x;
    Vt* vt;
    char buf[0x3c];
    Link link;
    ~Elem() { if (vt) vt->destroy(buf); }
};
struct L {
    void f(Link* p);
};
void L::f(Link* p)
{
    while (p) {
        Link* cur = p;
        p = p->next;
        Elem* e = (Elem*)((char*)cur - 0x60);
        e->~Elem();
        operator delete(e);
    }
}

