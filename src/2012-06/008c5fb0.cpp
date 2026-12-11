// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
struct VirtualHardwareDevice {
    char pad0[572];
    float a;
    float b;
    void f();
};
void VirtualHardwareDevice::f()
{
    a = 400.0f;
    b = 300.0f;
}
