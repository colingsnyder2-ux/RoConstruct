// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// EXACT (nc_build 100.00 each): fn_0042d0f0, fn_004ac620, fn_00576630, fn_00576750, fn_00576c80 (link-name analogs). Former STOPGAP: functional rewrite.
// INFERRED: these are boost::detail::shared_count::shared_count(T* p, Creatable<Instance>::Deleter d) instantiations (0042d0f0 /
//   004ac620 / 00576630 / 00576750) and shared_count(T* p) (00576c80): new sp_counted_impl block {vtbl, use=1, weak=1, p[, deleter]}, store it in
//   *this; if operator new throws, run the deleter (checked_delete for 00576c80) on p and rethrow. The vtables are per-instantiation data (g_<VA>).
//   The empty Deleter is one stack dword, so the true form is (this, edx, p, d) = @16 and (this, edx, p) = @12.
#include <new>
extern "C" {
void __fastcall fn_00405e30(void* deleter, int edx, void* p);   // Creatable<Instance>::Deleter::operator()
void __cdecl fn_005767e0(void* p);                              // checked_delete<map<...>>
}
#pragma comment(linker, "/alternatename:@fn_00405e30@12=??RDeleter@?$Creatable@VInstance@RBX@@@RBX@@QAEXPAVInstance@2@@Z")
struct SC { void* pi; };
struct Blk { void* vtbl; int use, weak; void* p; };
namespace RBX { struct Instance; template<class T> struct Creatable { struct Deleter { void operator()(T*) const; }; }; }
#define SC_DELETER(ADDR, VT) extern "C" char g_##VT[]; extern "C" SC* __fastcall fn_##ADDR(SC* self, int edx, RBX::Instance* p, RBX::Creatable<RBX::Instance>::Deleter d) {     self->pi = 0;     try {         Blk* b = (Blk*)::operator new(0x14);         self->pi = b ? (b->use = 1, b->weak = 1, b->vtbl = g_##VT, b->p = p, b) : 0;     } catch (...) { d(p); throw; }     return self; }
SC_DELETER(0042d0f0, 008106dc)
SC_DELETER(004ac620, 008247a8)
SC_DELETER(00576630, 0082fdc0)
SC_DELETER(00576750, 0082fde8)
extern "C" char g_0082fdac[];
extern "C" SC* __fastcall fn_00576c80(SC* self, int edx, void* p) {
    self->pi = 0;
    try {
        Blk* b = (Blk*)::operator new(0x10);
        self->pi = b ? (b->use = 1, b->weak = 1, b->vtbl = g_0082fdac, b->p = p, b) : 0;
    } catch (...) { fn_005767e0(p); throw; }
    return self;
}
#pragma comment(linker, "/alternatename:_fn_0042d0f0=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:@fn_0042d0f0@12=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:@fn_0042d0f0@8=@fn_0042d0f0@16")
#pragma comment(linker, "/alternatename:_fn_004ac620=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:@fn_004ac620@12=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:@fn_004ac620@8=@fn_004ac620@16")
#pragma comment(linker, "/alternatename:_fn_00576630=@fn_00576630@16")
#pragma comment(linker, "/alternatename:@fn_00576630@12=@fn_00576630@16")
#pragma comment(linker, "/alternatename:@fn_00576630@8=@fn_00576630@16")
#pragma comment(linker, "/alternatename:_fn_00576750=@fn_00576750@16")
#pragma comment(linker, "/alternatename:@fn_00576750@12=@fn_00576750@16")
#pragma comment(linker, "/alternatename:@fn_00576750@8=@fn_00576750@16")
#pragma comment(linker, "/alternatename:_fn_00576c80=@fn_00576c80@12")
#pragma comment(linker, "/alternatename:@fn_00576c80@8=@fn_00576c80@12")
#pragma comment(linker, "/alternatename:@fn_00576c80@4=@fn_00576c80@12")
