// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
void __cdecl release(void*);
struct Vec { void* b; void* e; void* c; ~Vec() { if (b) release(b); b = 0; e = 0; c = 0; } };
struct E { char pad[0x1c]; Vec v; };
void f(E* first, E* last)
{
    if (first == last) return;
    Vec* p = &first->v;
    for (; first != last; ++first, p = (Vec*)((char*)p + 0x28)) p->~Vec();
}

