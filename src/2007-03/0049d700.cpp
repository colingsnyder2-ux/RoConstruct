// from server: 91% by GuyWithAComputer_
extern "C" long __cdecl _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

extern "C" void* __stdcall sub_61e108(unsigned int size);

struct Struct_0049D700 {
    void* f_0;
    void* f_1;
    void* f_2;
    void* f_3;
    void* f_4;
    char f_5;
    char f_6;
    char pad[2];
};

extern "C" Struct_0049D700* __stdcall sub_49d700(void* arg0, void* arg1, void* arg2, void** arg3, char arg4) {
    Struct_0049D700* p = (Struct_0049D700*)sub_61e108(0x18);
    if (p) {
        p->f_0 = arg0;
        p->f_2 = arg1;
        p->f_1 = arg2;
        p->f_3 = *arg3;
        void* ref_ptr = arg3[1];
        p->f_4 = ref_ptr;
        if (ref_ptr) {
            _InterlockedExchangeAdd((volatile long*)((char*)ref_ptr + 8), 1);
        }
        p->f_5 = arg4;
        p->f_6 = 0;
    }
    return p;
}
