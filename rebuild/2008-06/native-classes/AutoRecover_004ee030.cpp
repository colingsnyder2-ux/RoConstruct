// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: simplified recovery; registry layout and helper types guessed from the disassembly.
extern "C" int __fastcall fn_004e9210(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004d7e30(void* self);
extern "C" int __fastcall fn_004e5cd0(void* self, int unusedEdx, int a1);
extern "C" int __fastcall fn_004e7630(void* self, int unusedEdx, int a1, int a2);
extern "C" int __fastcall fn_004e5d30(void* self, int unusedEdx, int a1);
extern "C" int fn_004ec630(void);
extern "C" void __fastcall fn_004f7780(void* self, int unusedEdx, int a1, int a2);
namespace boost { struct once_flag { long v; };
template <typename F> void call_once(F f, once_flag& flag); // 00557330
}
extern "C" void __fastcall fn_00563090(void* self, int unusedEdx);
extern "C" void __fastcall fn_005630e0(void* self, int unusedEdx);
namespace G3D { class System { public:
    static void* alignedMalloc(unsigned size, unsigned align); // 00508580
    static void memset(void* p, unsigned char v, unsigned n);  // 00508a30
}; }
// (System::memset declared above)
extern "C" void __fastcall fn_00598fa0(void* self, int unusedEdx, void* p);
// (fn_0045ad90 = ReferenceCountedObject_zeroWeakPointers declaration removed: no call sites.)

struct Registry {
    char pad0[8];
    unsigned** buckets;   // 0x08
    unsigned count;       // 0x0c
    char mutex[1];        // 0x10
    char pad1[0x5c - 0x11];
    int counter;          // 0x5c
};

extern Registry* g_registry;   // 0x972738
extern long g_once;            // 0x972750
extern "C" void fn_004d9930();

extern "C" void* fn_004ee030(int a1, unsigned key)
{
    boost::call_once(fn_004d9930, *reinterpret_cast<boost::once_flag*>(&g_once)); // 00557330
    Registry* r = g_registry;
    fn_00563090(r->mutex, 0);

    unsigned* n = r->buckets[key % r->count];
    while (n && !(n[0] == key && n[1] == key))
        n = (unsigned*)n[6];
    if (!n) {
        void* mem = G3D::System::alignedMalloc(0x28, 0x10);
        G3D::System::memset(mem, 0, 0x28);
        fn_004e9210(r, 0, (int)&key, (int)mem);
        fn_004d7e30(mem);
    }

    n = r->buckets[key % r->count];
    while (n && !(n[0] == key && n[1] == key))
        n = (unsigned*)n[6];

    void* slot = n + 2;
    if (!fn_004e5cd0(slot, 0, a1)) {
        fn_004e7630(slot, 0, a1, 0);
    }
    int* p = (int*)fn_004e5d30(slot, 0, a1);
    void* result = (void*)*p;
    if (!result) {
        void* mem = (void*)::operator new(0x8c);
        result = 0;
        if (mem) {
            fn_004f7780(mem, 0, a1, (int)key);
            result = mem;
        }
        fn_00598fa0(p, 0, result);
        if (++r->counter % 100 == 0)
            fn_004ec630();
    }
    fn_005630e0(r->mutex, 0);
    return result;
}
