// from server: 97% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Pool;
void* operator new(unsigned, Pool*);
struct R;
struct Item { virtual void v0(); int x4; int a, b; R* owner; double d; Item(R* r) { a = 0; b = 0; d = 0.0; owner = r; } };
struct L { void add(Item*); };
struct R { char pad[0x1928]; Pool* pool; char pad2[0x1a54-0x1928-4]; L list; bool f(); };
bool R::f() {
    Item* it = new (pool) Item(this);
    list.add(it);
    return true;
}


