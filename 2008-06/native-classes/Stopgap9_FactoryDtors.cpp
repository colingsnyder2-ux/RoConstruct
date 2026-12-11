// STOPGAP: functional rewrites of 7 FactoryProduct<X,...> destructor bodies (registry folded them all to one name), not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: each original (disassembly + RTTI of the stored vtable) re-stores ~10 vtable pointers of FactoryProduct<X,Base,...>
//   (this+0,0x10,0x14,0x20,0x24,0x44,0x64,0x84,0xa4,0xc4; 005d3bc0 also +0x130) then tail-jumps to 0055a540 = RBX::Instance::~Instance.
//   0040a0e0 AuthoringSettings(GlobalSettings::Item)  004a9b70 NetworkSettings(Item)  00563b40 DebugSettings(Item)
//   005bf0d0 GameSettings(Item)  005d1cb0 SpawnerService(Instance)  0062ba70 FlagStandService(Instance)
//   005d3bc0 ShirtGraphic(CharacterAppearance).
//   The vtable stores are redundant (Instance::~Instance restores its own vtables first), so the stopgap only calls it.
// Link spellings: _fn_<addr> (alias), @fn_<addr>@4/@8, ?fn_<addr>@Local_xxxx@@QAEXXZ (thiscall member).
namespace RBX { struct Instance { virtual ~Instance(); }; }
static __forceinline void kill_instance(void* self) { ((RBX::Instance*)self)->RBX::Instance::~Instance(); }

extern "C" void __fastcall fn_0040a0e0(void* self, int edx) { kill_instance(self); }
extern "C" void __fastcall fn_005bf0d0(void* self, int edx) { kill_instance(self); }
extern "C" void __fastcall fn_005d1cb0(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_005d3bc0(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_0062ba70(void* self) { kill_instance(self); }
extern "C" void __fastcall fn_00563b40(void* self, int edx) { kill_instance(self); }

struct Local_004a9d00 { void fn_004a9b70(); };
void Local_004a9d00::fn_004a9b70() { kill_instance(this); }
struct Local_005640a0 { void fn_00563b40(); };
void Local_005640a0::fn_00563b40() { kill_instance(this); }

#pragma comment(linker, "/alternatename:_fn_0040a0e0=@fn_0040a0e0@8")
#pragma comment(linker, "/alternatename:_fn_005bf0d0=@fn_005bf0d0@8")

