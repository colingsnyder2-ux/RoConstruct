// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /MD
extern "C" __declspec(noreturn) void InvalidIndex();

struct PointerArray {
    unsigned char prefix[0x24];
    void** entries;
    int count;

    void** at(int index);
};

void** PointerArray::at(int index) {
    if (index < 0 || index >= count)
        InvalidIndex();
    return entries + index;
}
