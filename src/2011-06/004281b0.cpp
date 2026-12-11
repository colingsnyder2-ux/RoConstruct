// from server: 100% by lenkuti

extern "C" void __cdecl sub_0080A058(void *);

struct DirectPhysicsReceiver
{
    char prefix[0xc];
    int field_c;
    void *field_10;
    void f();
};

void DirectPhysicsReceiver::f()
{
    if (field_c != 0)
        sub_0080A058(field_10);
}
