// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /GS- /EHsc /MD
struct StatsItem
{
    float get() const;
};

static float g_value;

float StatsItem::get() const
{
    if (*((const unsigned char*)this + 2) != 0)
        return 1.0f;
    if (*((const unsigned char*)this + 3) != 0)
        return g_value;
    return 0.0f;
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
