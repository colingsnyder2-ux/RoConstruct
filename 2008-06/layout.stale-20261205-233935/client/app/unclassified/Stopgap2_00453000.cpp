// =============================================================================
// Stopgap2_00453000.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap2_00453000.cpp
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

// INFERRED: 00453000 = ServiceProvider::create-and-register<ChangeHistoryService> (find; else create, store in the per-class slot vector at +0x19c,
#include <string>
#include <typeinfo>
#include <intrin.h>
#include <windows.h>

struct SP { void* px; int* pn; };
typedef void (__fastcall *Vfn)(void*, int);

extern "C" {
void* __fastcall fn_00452a00(void* self, int edx);                    // ServiceProvider::find<ChangeHistoryService>
SP* __cdecl fn_004150d0(SP* ret);                                     // Creatable<Instance>::create<ChangeHistoryService>
void __cdecl fn_00557330(void (*f)(), long* flag);                    // boost::call_once
unsigned __cdecl fn_0044f360();                                       // ServiceProvider::doGetClassIndex<ChangeHistoryService>
void __fastcall fn_004025b0(void* self, int edx, void* src);          // shared_count::operator=
void __fastcall fn_0055a8f0(void* self, int edx, void* parent);       // Instance::setParent
void __cdecl fn_00450850();
extern long g_0096dd6c;
void __fastcall fn_00557490(void* self, int edx, void* child, void* pc);   // Instance::onChildChanged
SP __cdecl fn_00618a40(void* part);                                   // shared_from<PartInstance>
void __fastcall fn_0057b570(void* g, int edx, void* self14, SP sp, int v);
extern char g_009751b0[];
void __fastcall fn_00572ca0(void* self, int edx, void* child);        // ServiceProvider::onChildAdded
void* __fastcall fn_00583380(void* self, int edx, std::string name);  // VerbContainer::getVerb
void __fastcall fn_005a0610(void* self, int edx);
extern char g_0080ea2c[];
extern char g_00819100[];
void __fastcall fn_00467ad0(void* self, int edx, void* out);
void __fastcall fn_00468a60(void* self, int edx, void* in);
extern char g_0094c7f0[];

void* __fastcall fn_00453000(char* self, int edx) {
    void* p = fn_00452a00(self, 0);
    if (p) return p;
    SP sp;
    fn_004150d0(&sp);
    fn_00557330(fn_00450850, &g_0096dd6c);
    unsigned idx = fn_0044f360();
    char* begin = *(char**)(self + 0x19c);
    if (idx >= (unsigned)((*(char**)(self + 0x1a0) - begin) >> 3)) _invalid_parameter_noinfo();
    char* slot = *(char**)(self + 0x19c) + idx * 8;
    *(void**)slot = sp.px;
    fn_004025b0(slot + 4, 0, &sp.pn);
    fn_0055a8f0(sp.px, 0, self);
    void* px = sp.px;
    if (int* pn = sp.pn) {
        if (_InterlockedDecrement((long*)(pn + 1)) == 0) {
            (*(Vfn*)(*(char**)pn + 4))(pn, 0);
            if (_InterlockedDecrement((long*)(pn + 2)) == 0) (*(Vfn*)(*(char**)pn + 8))(pn, 0);
        }
    }
    return px;
}

void __fastcall fn_0057b630(char* self, int edx, void* child, void** pc) {
    fn_00557490(self, 0, child, pc);
    void* m = self + 0x1f0;
    ((void (__fastcall*)(void*, int, int))(*(void***)m)[0])(m, 0, 1);
    void* v = *pc;
    SP sp = fn_00618a40(child);
    fn_0057b570(g_009751b0, 0, self + 0x14, sp, (int)v);
}

void __fastcall fn_00575750(char* self, int edx, char* child) {
    fn_00572ca0(self, 0, child);
    char* nm = (char*)((void* (__fastcall*)(void*, int))(*(void***)(child + 0x10))[1])(child + 0x10, 0);
    std::string& s = *(std::string*)(nm + 4);
    if (s.compare(0, s.size(), g_0080ea2c, 13) == 0) {
        void* verb = fn_00583380(self + 0x1c8, 0, std::string(g_00819100));
        if (verb) ((void (__fastcall*)(void*, int, int))(*(void***)verb)[4])(verb, 0, 0);
        fn_005a0610(*(void**)(self + 0x204), 0);
    }
}

void __fastcall fn_00468b20(char* self, int edx) {
    EnterCriticalSection((CRITICAL_SECTION*)(self + 0x34));
    if (self[0x192]) {
        char tmp[8];
        fn_00467ad0(self, 0, tmp);
        fn_00468a60(self, 0, tmp);
    }
    LeaveCriticalSection((CRITICAL_SECTION*)(self + 0x34));
}

void __cdecl fn_005aa290(void** in, void** out, int op) {
    if (op == 0) {
        if (out) { out[0] = in[0]; out[1] = in[1]; out[2] = in[2]; out[3] = in[3]; }
    } else if (op != 1) {
        *out = (*(const std::type_info*)*out == *(const std::type_info*)g_0094c7f0) ? (void*)in : 0;
    }
}

void* __fastcall fn_00438000(void** self, int edx) { return ((void* (__fastcall*)(void*, int))(*(void***)self)[0])(self, 0); }
}
#define ALIAS(X, Y) __pragma(comment(linker, "/alternatename:" X "=" Y))
ALIAS("@fn_00452a00@8", "??$find@VChangeHistoryService@RBX@@@ServiceProvider@RBX@@QBEPAVChangeHistoryService@1@XZ")
ALIAS("_fn_004150d0", "??$create@VChangeHistoryService@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VChangeHistoryService@RBX@@@boost@@XZ")
ALIAS("_fn_00557330", "?call_once@boost@@YAXP6AXXZAAJ@Z")
ALIAS("_fn_0044f360", "??$doGetClassIndex@VChangeHistoryService@RBX@@@ServiceProvider@RBX@@SAIXZ")
ALIAS("@fn_004025b0@12", "??4shared_count@detail@boost@@QAEAAV012@ABV012@@Z")
ALIAS("@fn_0055a8f0@12", "?setParent@Instance@RBX@@QAEXPAV12@@Z")
ALIAS("@fn_00557490@16", "?onChildChanged@Instance@RBX@@UAEXPAV12@ABVPropertyChanged@2@@Z")
ALIAS("_fn_00618a40", "??$shared_from@VPartInstance@RBX@@@RBX@@YA?AV?$shared_ptr@VPartInstance@RBX@@@boost@@PAVPartInstance@0@@Z")
ALIAS("@fn_00572ca0@12", "?onChildAdded@ServiceProvider@RBX@@MAEXPAVInstance@2@@Z")
ALIAS("@fn_00583380@36", "?getVerb@VerbContainer@RBX@@QAEPAVVerb@2@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z")
// own definitions: tolerate the narrower/underscored spellings
ALIAS("_fn_00453000", "@fn_00453000@8")
ALIAS("@fn_00453000@4", "@fn_00453000@8")
ALIAS("_fn_0057b630", "@fn_0057b630@16")
ALIAS("@fn_0057b630@12", "@fn_0057b630@16")
ALIAS("@fn_0057b630@8", "@fn_0057b630@16")
ALIAS("_fn_00575750", "@fn_00575750@12")
ALIAS("@fn_00575750@8", "@fn_00575750@12")
ALIAS("@fn_00575750@4", "@fn_00575750@12")
ALIAS("_fn_00468b20", "@fn_00468b20@8")
ALIAS("@fn_00468b20@4", "@fn_00468b20@8")
ALIAS("_fn_00438000", "@fn_00438000@8")
ALIAS("@fn_00438000@4", "@fn_00438000@8")
