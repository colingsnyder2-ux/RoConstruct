// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct Arg;
struct NewNullTool {
    char pad[0x104];
    NewNullTool(Arg* a);
};
struct Creator {
    char pad[0x20];
    Arg* a;
    NewNullTool* create();
};
NewNullTool* Creator::create()
{
    return new NewNullTool(a);
}
