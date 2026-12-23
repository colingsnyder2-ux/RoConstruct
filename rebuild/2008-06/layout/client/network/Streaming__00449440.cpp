// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
int g_value;

struct S
{
    int f();
    char padding[0x130];
    int value;
};

int S::f()
{
    if (!g_value)
        g_value = value;
    return g_value;
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
