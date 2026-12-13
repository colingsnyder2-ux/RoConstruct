// from server: 100% by king_originala
#pragma optimize("", off)

struct VChunk {
    char pad[4];
};

char* __cdecl getPointer(VChunk* p);

struct S_005423f0 {
    char pad[0x18];
    VChunk* pointer;
    char* f();
};

char* S_005423f0::f() {
    return getPointer(pointer);
}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
