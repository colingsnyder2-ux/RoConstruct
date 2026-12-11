// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct B { char pad[0x94]; int state; };
struct A { B* get(); };
bool chk(A* a, int b);
int f(A* a) {
    B* b = a->get();
    if (!chk(a, 1) && b->state != 1) return 1;
    return 0;
}