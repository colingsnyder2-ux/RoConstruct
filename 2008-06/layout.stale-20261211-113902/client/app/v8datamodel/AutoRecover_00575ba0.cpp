// INFERRED: structs below are layout analogs derived from the disassembly offsets.
namespace RBX { double getRealTime(); }

struct GuiEvent {
    int type;
    int a4;
    int a8;
    int ac;
    short x;
    short y;
    void* source;
};

struct GuiResponse {
    void* handled;
    void* target;
};

struct GuiHandler {
    virtual GuiResponse* process(GuiResponse* out, const GuiEvent* ev);
};

extern float g_guiMouseX;  // 0x974d78
extern float g_guiMouseY;  // 0x974d7c
extern "C" void* __fastcall fn_00575890(void* self, int unusedEdx, GuiResponse* out, const GuiEvent* ev);
extern "C" int __fastcall fn_00492320(void* self, int unusedEdx, int a1);

#define FIELD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" void __fastcall fn_00575ba0(void* self, int unusedEdx, const GuiEvent* ev)
{
    double t0 = RBX::getRealTime();

    if (ev->type >= 1 && ev->type <= 7) {
        g_guiMouseX = (float)ev->x;
        g_guiMouseY = (float)ev->y;
    }

    GuiEvent e;
    e.type = ev->type;
    e.a4 = ev->a4;
    e.a8 = ev->a8;
    e.ac = ev->ac;
    e.x = ev->x;
    e.y = ev->y;
    e.source = self ? (char*)self + 0x1f0 : 0;

    GuiResponse tmp;
    GuiResponse* r;
    GuiHandler* cur = FIELD(GuiHandler*, self, 0x22c);
    if (cur) {
        r = cur->process(&tmp, &e);
    } else {
        tmp.handled = 0;
        tmp.target = 0;
        r = &tmp;
    }
    void* handled = r->handled;
    void* target = r->target;

    if (!handled) {
        r = ((GuiHandler*)((char*)FIELD(void*, self, 0x224) + 0x130))->process(&tmp, &e);
        handled = r->handled; target = r->target;
        if (!handled) {
            r = ((GuiHandler*)((char*)FIELD(void*, self, 0x21c) + 0x130))->process(&tmp, &e);
            handled = r->handled; target = r->target;
            if (!handled) {
                r = ((GuiHandler*)((char*)FIELD(void*, self, 0x1fc) + 0x130))->process(&tmp, &e);
                handled = r->handled; target = r->target;
                if (!handled) {
                    r = (GuiResponse*)fn_00575890(self, 0, &tmp, &e);
                    handled = r->handled; target = r->target;
                }
            }
        }
    }

    bool flag = false;
    if (handled) {
        void* p = FIELD(void*, self, 0x204);
        void* cmp = p ? (char*)p + 0x2e8 : 0;
        flag = FIELD(void*, self, 0x22c) != cmp;
    }
    FIELD(char, self, 0x230) = flag;

    if (!handled) {
        void* p = FIELD(void*, self, 0x204);
        r = ((GuiHandler*)((char*)p + 0x2e8))->process(&tmp, &e);
        handled = r->handled;
        target = r->target;
    }

    int t = ev->type;
    if ((t >= 1 && t <= 7) || t == 10)
        fn_00492320(self, 0, 0);

    FIELD(void*, self, 0x22c) = target;
    void* timer = FIELD(void*, self, 0x20c);
    FIELD(double, timer, 0x1e0) += RBX::getRealTime() - t0;
}

#include "G3D/Array.h"
#include "G3D/Vector4.h"

namespace G3D {

// INFERRED: header path "G3D/Array.h" and resize(n, shrinkIfNecessary=true) as func_0048a7c0.
template<>
Array<Vector4>& Array<Vector4>::operator=(const Array<Vector4>& other) {
    resize(other.num, true);
    for (int i = 0; i < num; ++i) {
        data[i] = other.data[i];
    }
    return *this;
}

}

// INFERRED: function-local static with a non-trivial dtor (atexit thunk at 0x7fd3c0).
// Layout from the stores: 3 dwords, then two bools (0, 1). Returns the object's address.
struct Fn00577690Static {
    int a;
    int b;
    int c;
    bool d;
    bool e;
    Fn00577690Static() : b(0), c(0), a(0), d(false), e(true) {}
    ~Fn00577690Static();
};

Fn00577690Static::~Fn00577690Static() {
    // INFERRED: real dtor body lives at the 0x7fd3c0 thunk; not recovered here.
}

extern "C" Fn00577690Static* fn_00577690()
{
    static Fn00577690Static instance;
    return &instance;
}

// INFERRED: no headers were provided, so the types below are minimal local declarations.
// The Mark ctor/dtor and Camera::onHeartbeat link to the mangled names in the disassembly comments.
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);
            ~Mark();
        private:
            // INFERRED: the object occupies at most 0x20 bytes on the stack.
            char storage[28];
        };
    }
    class Camera {
    public:
        void onHeartbeat();
    };
}

// INFERRED: the object embedded at +0x288 has a vtable whose slot 1 returns the Camera.
struct CameraHolder {
    virtual void* slot0();
    virtual RBX::Camera* getCamera();
};

extern "C" int __fastcall fn_00578ca0(void* self, int unusedEdx, float a1);
extern "C" int __fastcall fn_005fbd80(void* self, int unusedEdx);

extern "C" void __fastcall fn_00578e50(void* self, int unusedEdx, float arg)
{
    char* p = (char*)self;
    if (*(p + 0x259) != 0) {
        char* inner = *(char**)(p + 0x204);
        RBX::Profiling::CodeProfiler* prof = *(RBX::Profiling::CodeProfiler**)(inner + 0x428);
        RBX::Profiling::Mark mark(*prof, true);

        fn_00578ca0(self, 0, arg);

        char* inner2 = *(char**)(p + 0x204);
        CameraHolder* holder = (CameraHolder*)(inner2 + 0x288);
        holder->getCamera()->onHeartbeat();

        fn_005fbd80(*(void**)(p + 0x1fc), 0);
    }
}

// INFERRED: no class headers were available, so the object is accessed by raw offsets
// and the callees are declared as fn_ externs.

struct Adorn;

struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a); // vtable slot 3
};

extern "C" void* __fastcall fn_004b34c0(void* self, int unusedEdx);                 // ServiceProvider::find<JointsService>
extern "C" void  __fastcall fn_005dd360(void* self, int unusedEdx, Adorn* a);       // IRenderableBucket::render3dAdornItems
extern "C" int   __fastcall fn_00578c20(void* self, int unusedEdx, int a1);
extern "C" int   __fastcall fn_00608890(void* self, int unusedEdx, int a1);
extern "C" void  __cdecl    fn_00507d20(void* p);                                   // G3D::System::alignedFree

extern bool g_flag_00974e61; // INFERRED: global flags
extern bool g_flag_00974e62;

// INFERRED: G3D-array-like local with a destructor that frees its buffer
struct LocalArray {
    void* data;
    int   size;
    int   alloc;
    bool  b0;
    bool  b1;
    LocalArray() : data(0), size(0), alloc(0), b0(false), b1(true) {}
    ~LocalArray() { fn_00507d20(data); }
};

struct RenderSelf;

extern "C" void __fastcall fn_0057a6c0(RenderSelf* self, int unusedEdx, Adorn* adorn)
{
    char* base = reinterpret_cast<char*>(self);
    if (*(bool*)(base + 0x259)) {
        ++*(int*)(base + 0x250);
        if (adorn) {
            char* p204 = *(char**)(base + 0x204);
            IAdornSink* sink = (IAdornSink*)(p204 + 0x1a0);
            sink->render(adorn);

            void* joints = fn_004b34c0(self, 0);
            if (joints)
                fn_005dd360((char*)joints + 0x138, 0, adorn);

            if (!*(bool*)(base + 0x230)) {
                char* o = *(char**)(*(char**)(base + 0x204) + 0x3b0);
                IAdornSink* s2 = (IAdornSink*)(o + 4);
                s2->render(adorn);
            }

            if (g_flag_00974e61 && g_flag_00974e62) {
                LocalArray arr;
                fn_00578c20(self, 0, (int)&arr);
                fn_00608890(&arr, 0, (int)adorn);
            }
        }
    }
}

extern "C" char g_00849b9c[];   // INFERRED: unnamed global at 0x00849b9c in the original
extern "C" char g_00849bb8[];   // INFERRED: unnamed global at 0x00849bb8 in the original
extern "C" char g_00849bc0[];   // INFERRED: unnamed global at 0x00849bc0 in the original
extern "C" char g_00849bcc[];   // INFERRED: unnamed global at 0x00849bcc in the original
extern "C" char g_00849be4[];   // INFERRED: unnamed global at 0x00849be4 in the original
extern "C" char g_00849bf0[];   // INFERRED: unnamed global at 0x00849bf0 in the original
extern "C" char g_00849c00[];   // INFERRED: unnamed global at 0x00849c00 in the original
extern "C" char g_00849c0c[];   // INFERRED: unnamed global at 0x00849c0c in the original
extern "C" char g_00849c1c[];   // INFERRED: unnamed global at 0x00849c1c in the original
extern "C" char g_00849c2c[];   // INFERRED: unnamed global at 0x00849c2c in the original
extern "C" char g_00849c3c[];   // INFERRED: unnamed global at 0x00849c3c in the original
extern "C" char g_00849c4c[];   // INFERRED: unnamed global at 0x00849c4c in the original
extern "C" char g_00849c5c[];   // INFERRED: unnamed global at 0x00849c5c in the original
extern "C" char g_00849c6c[];   // INFERRED: unnamed global at 0x00849c6c in the original
extern "C" char g_00849c74[];   // INFERRED: unnamed global at 0x00849c74 in the original
extern "C" char g_00849c7c[];   // INFERRED: unnamed global at 0x00849c7c in the original
extern "C" char g_00849c8c[];   // INFERRED: unnamed global at 0x00849c8c in the original

struct Local_0063c430 {
    unsigned int words[77];
    int* offsets;
    unsigned int rest[38];
};

// INFERRED: tail-called base destructor body at 0x59b970 (thiscall, no stack args)
extern "C" void __fastcall fn_0059b970(Local_0063c430* self, int unusedEdx);

extern "C" void __fastcall fn_0063c430(Local_0063c430* self, int unusedEdx)
{
    int* table = self->offsets;
    self->words[0] = ((int)&g_00849c8c);
    self->words[4] = ((int)&g_00849c7c);
    self->words[5] = ((int)&g_00849c74);
    self->words[8] = ((int)&g_00849c6c);
    self->words[9] = ((int)&g_00849c5c);
    self->words[17] = ((int)&g_00849c4c);
    self->words[25] = ((int)&g_00849c3c);
    self->words[33] = ((int)&g_00849c2c);
    self->words[41] = ((int)&g_00849c1c);
    self->words[49] = ((int)&g_00849c0c);
    self->words[76] = ((int)&g_00849c00);
    self->rest[26] = ((int)&g_00849bf0);
    self->rest[34] = ((int)&g_00849be4);
    self->rest[37] = ((int)&g_00849bcc);

    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + table[1]) = ((int)&g_00849bc0);
    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + self->offsets[2]) = ((int)&g_00849bb8);
    *reinterpret_cast<unsigned int*>(
        reinterpret_cast<char*>(self) + 0x134 + self->offsets[3]) = ((int)&g_00849b9c);

    int displacement = self->offsets[1];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2b8;

    displacement = self->offsets[2];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2c0;

    displacement = self->offsets[3];
    *reinterpret_cast<int*>(
        reinterpret_cast<char*>(self) + 0x130 + displacement) =
        displacement - 0x2c8;

    fn_0059b970(self, unusedEdx);
}

// INFERRED: stand-in for the static BoundProp<TextureId,1> object layout.
extern "C" {
    extern void* g_009745f4;   // heap pointer member (e.g. owned string buffer)
    extern void* g_009745dc;   // vtable slot of the static prop object
    extern char  g_0080b730[]; // vtable of base descriptor class
}

// INFERRED: atexit destructor for RBX::Sky::prop_SkyRt
extern "C" void __cdecl fn_007fcdd0(void)
{
    if (g_009745f4)
        operator delete(g_009745f4);
    g_009745dc = (void*)g_0080b730;
}
