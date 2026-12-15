// STOPGAP: functional rewrite from disassembly, not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 0057bbe0 / 005aed20 / 005b2ea0 / 005e1470 are anonymous vector/scalar deleting destructors:
//   call the real destructor, free(this) when flag bit 0 is set, return this (ret 4).
// The link asks for narrower fastcall decorations (@4/@8) than the true (this, edx, flags) = @12; alias them.
#include <stdlib.h>

// INFERRED: the callees are really __thiscall member dtors (edx never set); minimal member decls, bodies live at the
// original addresses named in the comments (0057ad70 DataModel dtor body, 005ae730 ScriptContext, 005b1230 Hat factory, 005df560 Lighting factory).
namespace RBX {
class DataModel_0057ad70 { public: virtual ~DataModel_0057ad70(); };  // INFERRED: placeholder for the unnamed DataModel dtor body at 0057ad70
class ScriptContext { public: virtual ~ScriptContext(); };
extern const char sHat[];
extern char sLighting[];
class Hat; class Lighting; class Accoutrement; class Instance;
template<class C, class D, const char* N> class FactoryProduct {
protected: virtual ~FactoryProduct();
public: static void callDtor(FactoryProduct* p) { p->FactoryProduct::~FactoryProduct(); }
};
}

extern "C" void* __fastcall fn_0057bbe0(void* self, int edx, unsigned flags) {
    static_cast<RBX::DataModel_0057ad70*>(self)->RBX::DataModel_0057ad70::~DataModel_0057ad70();
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005aed20(void* self, int edx, unsigned flags) {
    static_cast<RBX::ScriptContext*>(self)->RBX::ScriptContext::~ScriptContext();
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005b2ea0(void* self, int edx, unsigned flags) {
    RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>::callDtor(static_cast<RBX::FactoryProduct<RBX::Hat, RBX::Accoutrement, RBX::sHat>*>(self));
    if (flags & 1) free(self);
    return self;
}
extern "C" void* __fastcall fn_005e1470(void* self, int edx, unsigned flags) {
    RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>::callDtor(static_cast<RBX::FactoryProduct<RBX::Lighting, RBX::Instance, RBX::sLighting>*>(self));
    if (flags & 1) free(self);
    return self;
}
#pragma comment(linker, "/alternatename:@fn_0057bbe0@4=@fn_0057bbe0@12")
#pragma comment(linker, "/alternatename:@fn_0057bbe0@8=@fn_0057bbe0@12")
#pragma comment(linker, "/alternatename:@fn_005e1470@8=@fn_005e1470@12")
#pragma comment(linker, "/alternatename:_fn_005e1470=@fn_005e1470@12")
