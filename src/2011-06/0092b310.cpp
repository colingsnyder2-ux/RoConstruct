// from server: 100% by lenkuti

struct S
{
    void f();
    void finish();
};

void S::f()
{
    *(int*)((char*)this + 0x34) = -2;
    finish();
}
