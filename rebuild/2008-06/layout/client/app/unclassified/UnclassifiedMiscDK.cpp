// =============================================================================
// DataModelRecovery_0057a6c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataModelRecovery_0057a6c0.cpp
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

// a local array and hands it to 00608890. Names INFERRED from call shapes only.
struct Adorn;
struct IAdornSink {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void render(Adorn* a);   // vtable slot 3
};
struct Fn0057a6c0JointsBucket { void renderAdorn(Adorn* a); };   // 005dd360 at JointsService+0x138
struct Fn0057a6c0Joints { char pad[0x138]; Fn0057a6c0JointsBucket bucket; };
struct Fn0057a6c0Finder { Fn0057a6c0Joints* findJoints(); };      // 004b34c0 ServiceProvider::find<JointsService>
extern "C" void __cdecl fn_00507d20(void* p);                     // G3D::System::alignedFree
extern bool g_flag_00974e61;   // INFERRED: debug globals
extern bool g_flag_00974e62;

struct Fn0057a6c0Array {   // INFERRED: G3D-array-like local freed by its dtor
    void* data;
    int size;
    int alloc;
    bool b0;
    bool b1;
    Fn0057a6c0Array() { size = 0; alloc = 0; data = 0; b0 = false; b1 = true; }   // INFERRED: store order in 0057a6c0 is +4,+8,+0,+0xc,+0xd
    ~Fn0057a6c0Array() { fn_00507d20(data); }
    void consume(Adorn* a);   // 00608890
};
struct Fn0057a6c0SecondBase { virtual void vfFirst(); };
struct Fn0057a6c0Second : Fn0057a6c0SecondBase, IAdornSink {};   // INFERRED: IAdornSink is a second base at +4 (lea ecx,[eax+4] then vptr load)
struct Fn0057a6c0Owner {   // object at Self+0x204
    char pad0[0x1a0];
    IAdornSink sink0;
    char pad1[0x3b0 - 0x1a0 - sizeof(IAdornSink)];
    Fn0057a6c0Second* second;
};
struct Fn0057a6c0Self {
    char pad0[0x204];
    Fn0057a6c0Owner* owner;
    char pad1[0x230 - 0x208];
    bool flag230;
    char pad2[0x250 - 0x231];
    int passCount;
    char pad3[0x259 - 0x254];
    bool running;
    void collect(Fn0057a6c0Array* out);   // 00578c20 (see DataModelRecovery_00578c20.cpp)
    void renderAdorn(Adorn* adorn);       // 0057a6c0
};
void Fn0057a6c0Self::renderAdorn(Adorn* adorn)
{
    if (running) {
        ++passCount;
        if (adorn) {
            owner->sink0.render(adorn);
            Fn0057a6c0Joints* joints = ((Fn0057a6c0Finder*)this)->findJoints();
            if (joints)
                joints->bucket.renderAdorn(adorn);
            if (!flag230)
                owner->second->render(adorn);
            if (g_flag_00974e61 && g_flag_00974e62) {
                Fn0057a6c0Array arr;
                collect(&arr);
                arr.consume(adorn);
            }
        }
    }
}
