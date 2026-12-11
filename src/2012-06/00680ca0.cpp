// from server: 95% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
void thunk();
struct C { void (*fn)(); int* p; };
void __stdcall sub(C* c);
int f()
{
    int r = 4;
    C c = { thunk, &r };
    sub(&c);
    return r;
}
