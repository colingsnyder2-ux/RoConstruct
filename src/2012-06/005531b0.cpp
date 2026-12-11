// from server: 93% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
extern int propX;
struct Args { int* p; };
struct Reg { virtual void v0(); virtual void v1(); virtual bool v2(void* p); };
extern Reg* reg;
struct Flag { void set(bool b); };
struct Players {
    char pad[0x1ac]; char* cur; char pad2[0x24]; Flag flag;
    void f(void* changed, Args* a);
};
void Players::f(void* changed, Args* a)
{
    if (changed == cur && a->p == &propX) {
        if (cur) { flag.set(reg->v2(cur + 0x1c)); return; }
        flag.set(false);
    }
}


