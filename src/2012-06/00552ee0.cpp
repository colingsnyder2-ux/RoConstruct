// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Desc { int x; };
extern Desc desc;
struct S
{
    char pad[0x1b8];
    int value;
    void raisePropertyChanged(const Desc&);
    void setValue(int);
};
void S::setValue(int v)
{
    if (v < 0)
        v = 1;
    if (v != value) {
        value = v;
        raisePropertyChanged(desc);
    }
}