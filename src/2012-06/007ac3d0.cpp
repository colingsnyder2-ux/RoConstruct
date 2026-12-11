// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct Sig { int x; };
static Sig g;
struct EventDesc {
    char pad[0x1b8];
    float value;
    void notify(Sig*);
    void setValue(float v);
};
void EventDesc::setValue(float v)
{
    if (v != value) {
        value = v;
        notify(&g);
    }
}