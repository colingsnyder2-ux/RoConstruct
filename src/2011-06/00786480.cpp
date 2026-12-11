// from server: 100% by lenkuti

struct S
{
    void f();
    void finish();
};

void S::f()
{
    *(int *)this = 0x00a97a0c;
    *((int *)this + 1) = 0x00a979e4;
    finish();
}
