// from server: 98% by GuyWithAComputer_
struct seg_004a0000 {
    int unk_00[64];
    int f();
};

extern "C" void __stdcall sub_004A5710(void*);

int seg_004a0000::f() {
    sub_004A5710(this);
    *(int*)((char*)this + 0) = 0x0079C4EC;
    *(int*)((char*)this + 4) = 0x0079C4E0;
    *(int*)((char*)this + 12) = 0x0079C4D8;
    *(int*)((char*)this + 24) = 0x0079C4D0;
    *(int*)((char*)this + 28) = 0x0079C4C0;
    *(int*)((char*)this + 52) = 0x0079C4B0;
    *(int*)((char*)this + 76) = 0x0079C4A0;
    *(int*)((char*)this + 100) = 0x0079C490;
    *(int*)((char*)this + 124) = 0x0079C480;
    *(int*)((char*)this + 148) = 0x0079C470;
    *(int*)((char*)this + 240) = 0;
    return (int)this;
}
