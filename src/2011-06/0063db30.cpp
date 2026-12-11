// from server: 100% by lenkuti

struct ArrowToolBase {
    int Method(int);
};

int ArrowToolBase::Method(int)
{
    struct VTable {
        char pad[0x30];
        void (__thiscall *fn)(ArrowToolBase*);
    };
    VTable* vt = *(VTable**)this;
    vt->fn(this);
    return 0;
}
