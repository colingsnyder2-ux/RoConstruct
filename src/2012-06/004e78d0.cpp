// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O1 /Ob2 /Oy /GS- /EHsc /MD
struct Cmp { bool eq(const void *); };
struct Slot { char pad[0xc]; Cmp *c; };
const void *tid();
char *f(Slot *p)
{
    if (p) {
        Cmp *c = p->c;
        if (c->eq(tid()))
            return (char *)p - 0x1c;
    }
    return 0;
}
