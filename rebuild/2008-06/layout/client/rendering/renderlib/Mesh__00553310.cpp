// from server: 100% by king_originala
struct S_00553310 {
    unsigned int f();
};

#pragma optimize("", off)
unsigned int S_00553310::f()
{
    unsigned int count = 0x06666666;
    return count > 0 ? count : 1;
}
#pragma optimize("", on)
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
