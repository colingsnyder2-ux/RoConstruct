// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];
extern "C" void __fastcall fn_004f0840(void* self);

extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags){
  __try {
    *(void**)self=g_0826fec;
    fn_004f0840(self);
    *(void**)self=g_0826e94;
    if (flags&1) ::operator delete(self);
    return self;
  } __except(1) { return 0; }
}
