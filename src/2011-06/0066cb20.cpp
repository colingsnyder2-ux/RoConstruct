// from server: 100% by lenkuti

struct PartInstance {
    char pad[0x168];
    void* field_168;
    void* getSomething();
};

extern "C" void* __fastcall sub_006a4b30(void* p);

void* PartInstance::getSomething() {
    void* p = sub_006a4b30(field_168);
    return (char*)p + 0x30;
}

