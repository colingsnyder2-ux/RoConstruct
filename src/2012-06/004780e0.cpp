// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Entry { int value; int b; int c; };
extern Entry* g_table;
struct S
{
    char pad[0x178];
    int index;
    bool dirty;
    int value;
    void update();
    void f();
};

void S::f()
{
    if (index != -1)
    {
        value = g_table[index].value;
        dirty = true;
    }
    update();
}