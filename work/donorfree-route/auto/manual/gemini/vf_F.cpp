// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);

struct Outer { void* s; __forceinline Outer(void* p):s(p){*(void**)p=g_0826fec;} __forceinline ~Outer(){*(void**)s=g_0826e94;} };
struct Inner { void* s; __forceinline Inner(void* p):s(p){} __forceinline ~Inner(){ fn_004f0840(s); } };
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  Outer o(self);
  { Inner in(self); }
  if (flags&1) ::operator delete(self);
  return self;
}
