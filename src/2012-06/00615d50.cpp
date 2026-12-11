// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE2
struct Base
{
    char pad[0x28];
    Base(int);
};

struct PrismBuilder : Base
{
    int kind;
    float value;
    PrismBuilder(int);
};

PrismBuilder::PrismBuilder(int a1) : Base(a1), kind(0xc2), value(0.0f)
{
}