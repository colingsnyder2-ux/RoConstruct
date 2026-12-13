// from server: 100% by king_originala
#pragma optimize("", off)
struct S_00541120 {
    void* pointer;
    bool f();
};

bool S_00541120::f() {
    return pointer == 0;
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
