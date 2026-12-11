// from server: 100% by lenkuti

extern "C" void __stdcall sub_80B1D8(void *, int, int, void *);

struct S
{
    void f();
};

void S::f()
{
    sub_80B1D8(this, 0x30, 2, (void *)0x86b640);
}
