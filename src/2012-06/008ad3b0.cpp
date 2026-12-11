// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Addr {
    unsigned char b[11];
    Addr() { b[0] = 0; b[1] = 0; b[2] = 0; b[3] = 0; b[4] = 0; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0; b[9] = 0; b[10] = 0; }
    bool isNull() const;
};
struct Inner { void get(Addr* out); };
struct A { char pad[0x84]; Inner* inner; };
struct D { char pad[0x220]; bool flag; };
struct C;
A* findA(void*);
C* findC(void*);
D* findD(C*);
void fire(void*, void*);
struct S {
    char pad0[0x1c];
    void* field1c;
    char pad20[0x2c];
    bool field4c;
    char pad4d[3];
    char field50;
    void method(void* arg);
};
void S::method(void* arg)
{
    if (!field4c) return;
    A* a = findA(field1c);
    if (!a) return;
    Inner* b = a->inner;
    if (!b) return;
    Addr addr;
    b->get(&addr);
    C* c = findC(field1c);
    if (!c) return;
    D* d = findD(c);
    if (!d) return;
    if (addr.isNull()) return;
    if (!d->flag) return;
    fire(arg, &field50);
}