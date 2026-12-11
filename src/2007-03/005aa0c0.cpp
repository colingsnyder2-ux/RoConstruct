// from server: 100% by GuyWithAComputer_
struct seg_005a0000 {
    void* sub_5a9ca0(void* arg1);
    void* f_005aa0c0(void* arg1);
};
extern "C" void* __stdcall sub_5a9ca0_wrap(void* ecx_val, void* arg1);
void* seg_005a0000::f_005aa0c0(void* arg1) {
    sub_5a9ca0(arg1);
    *(void**)((char*)this + 0) = (void*)0x7b6384;
    *(void**)((char*)this + 4) = (void*)0x7b6378;
    *(void**)((char*)this + 12) = (void*)0x7b6370;
    *(void**)((char*)this + 24) = (void*)0x7b6368;
    *(void**)((char*)this + 28) = (void*)0x7b6358;
    *(void**)((char*)this + 52) = (void*)0x7b6348;
    *(void**)((char*)this + 76) = (void*)0x7b6338;
    *(void**)((char*)this + 100) = (void*)0x7b6328;
    *(void**)((char*)this + 124) = (void*)0x7b6318;
    *(void**)((char*)this + 148) = (void*)0x7b6308;
    *(void**)((char*)this + 240) = (void*)0x7b62f0;
    return this;
}
