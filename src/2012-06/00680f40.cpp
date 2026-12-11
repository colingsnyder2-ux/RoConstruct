// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Tag {};
struct E { void* p; void* c; };
void __cdecl destroy(E*, E*, void*, Tag);
struct S {
    char pad[4];
    E* first;
    E* last;
    void f();
};
void S::f()
{
    if (!(last - first == 0)) {
        Tag t;
        destroy(last - 1, last, this, t);
        --last;
    }
}

