// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
struct S {
    unsigned char padding[4];
    unsigned char a, b, c, d;
    int f() const;
};

int S::f() const {
    if (a || b || c || d)
        return 1;
    return 0;
}
// native-flags: /O2 /GS- /EHsc /MD
// native-profile: vendor
