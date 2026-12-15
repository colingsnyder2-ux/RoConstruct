// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// PARKED at 86.6%: target does lea ecx,[eax+0x288] then loads the vptr from ecx and reuses eax for the profiler
// pointer; member, MI-base and ref variants all schedule the loads differently (3 hypotheses rejected).
// 2008-06 00578e50 (155 B): per-heartbeat step of the DataModel-owned run loop: profile mark, step 00578ca0, camera
// onHeartbeat, backpack update 005fbd80. Layout and names are INFERRED from this body only (no donor header):
// INFERRED: +0x259 "running" flag, +0x204 owner struct (profiler at +0x428, CameraHolder at +0x288), +0x1fc backpack.
namespace RBX {
    namespace Profiling {
        class CodeProfiler;
        class Mark {
        public:
            Mark(CodeProfiler& profiler, bool enable);   // 005c3f80
            ~Mark();                                      // 005c42d0
        private:
            char storage[24];   // INFERRED: frame size of 00578e50 leaves 0x18 bytes
        };
    }
    class Camera { public: void onHeartbeat(); };         // 005cd100
}
struct CameraHolder {
    virtual void* slot0();
    virtual RBX::Camera* getCamera();   // vtable slot 1
};
struct Fn00578e50Owner {   // INFERRED: object at Self+0x204
    char pad0[0x288];
    CameraHolder cameraHolder;
    char pad1[0x428 - 0x288 - sizeof(CameraHolder)];
    RBX::Profiling::CodeProfiler* profiler;
};
struct Fn00578e50Backpack { void update(); };             // 005fbd80
struct Fn00578e50Self {
    char pad0[0x1fc];
    Fn00578e50Backpack* backpack;
    char pad1[0x204 - 0x200];
    Fn00578e50Owner* owner;
    char pad2[0x259 - 0x208];
    bool running;
    void step(float dt);                                  // 00578ca0
    void heartbeat(float dt);                             // 00578e50
};
void Fn00578e50Self::heartbeat(float dt)
{
    if (running) {
        RBX::Profiling::Mark mark(*owner->profiler, true);
        step(dt);
        owner->cameraHolder.getCamera()->onHeartbeat();
        backpack->update();
    }
}
