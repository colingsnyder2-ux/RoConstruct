// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: Src/Dst are opaque polymorphic types; real names unknown (TDs 0x92907c / 0x92e15c).
// Src has a parent pointer at +0x104 (vptr + 0x100 bytes of unknown members).
struct Dst;
struct Src {
    virtual ~Src() {}
    char pad[0x100];
    Src* parent; // +0x104
};
struct Dst : Src {
};

namespace RBX {
class RunService;
class ServiceProvider {
public:
    template<class T> T* create() const;
};
template<> RunService* ServiceProvider::create<RunService>() const;
}
// ServiceProvider::create<RunService>() const @0x4530f0 (identity registry, body-exact)

// INFERRED: cdecl; walks the parent chain to the first Dst ancestor-or-self, then tail-calls fn_004530f0.
extern "C" void* fn_00492e00(Src* node)
{
    for (; node; node = node->parent) {
        Dst* d = dynamic_cast<Dst*>(node);
        if (d)
            return reinterpret_cast<RBX::ServiceProvider*>(d)->create<RBX::RunService>();
    }
    return 0;
}
