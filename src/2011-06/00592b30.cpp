// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Descriptor {
    char prefix[0x20];
    int value;
};

extern "C" Descriptor* sub_00592ac0();

int readDescriptorValue() {
    return sub_00592ac0()->value;
}
