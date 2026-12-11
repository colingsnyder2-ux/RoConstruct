// from server: 100% by lenkuti

namespace ns_ROCX000012 {
struct Color3
{
    float x, y, z;
};

struct S
{
    Color3 get();
};

Color3 S::get()
{
    Color3 c;
    c.x = *(float *)((char *)this + 0x24);
    c.y = *(float *)((char *)this + 0x28);
    c.z = *(float *)((char *)this + 0x2c);
    return c;
}
}
