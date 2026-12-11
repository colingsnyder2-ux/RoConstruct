// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /arch:SSE /fp:fast
static int g;
struct Camera {
    char pad[0x148]; int type; char pad2[0x10]; float zoom;
    void notify(void* p);
    void set(int v);
};
void Camera::set(int v)
{
    if (type != v) { type = v; notify(&g); }
    if (type != 6) zoom = 0.0f;
}
