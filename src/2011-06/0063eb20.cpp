// from server: 100% by lenkuti

struct S
{
    void f();
};

void S::f()
{
    struct V
    {
        char prefix[0x38];
        void (__thiscall *g)(V *, int);
    };

    S *p = *(S **)((char *)this + 12);
    if (p)
        ((V *)*(int *)p)->g((V *)p, 1);
}
