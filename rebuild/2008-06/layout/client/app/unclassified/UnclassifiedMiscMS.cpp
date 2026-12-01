// =============================================================================
// DataModelRecovery_00578e50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataModelRecovery_00578e50.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// onHeartbeat, backpack update 005fbd80. Layout and names are INFERRED from this body only (no donor header):
// INFERRED: +0x259 "running" flag, +0x204 owner struct (profiler at +0x428, CameraHolder at +0x288), +0x1fc backpack.
namespace RBX
{
    namespace Profiling
    {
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
