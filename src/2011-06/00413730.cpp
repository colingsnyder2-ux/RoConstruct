// from server: 100% by lenkuti
// roc-lang: cpp
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Guid {
    unsigned long first;
    unsigned short second;
    unsigned short third;
    unsigned char tail[8];
};

static const Guid interfaceId = {
    0x9f4ea997, 0x3e2f, 0x43f5, {0x83, 0x37, 0x40, 0xef, 0xd6, 0xbf, 0xd9, 0x0c}
};

extern "C" long __cdecl sub_00493740(void* result, const Guid& id);

long __stdcall forwardInterface(void*, void* result) {
    return sub_00493740(result, interfaceId);
}
