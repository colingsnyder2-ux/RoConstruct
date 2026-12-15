// EXACT 100.00: fn_004117b0, fn_0045aef0, fn_005834b0, fn_004d6fe0. NEAR 87.88: fn_004d6f80 (target loads eax=[esp+4] before first fld; 5 variants tried). Opaque-blob analogs.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: 004117b0 / 0045aef0 / 005834b0 are anonymous member-address getters (lea eax,[ecx+N]; ret);
//   004d6fe0 returns the float at +0x288 (fld); 004d6f80 copies 3 floats at +0x270 to *out (ret 4).
//   Owning classes are unknown, so the objects are opaque byte blobs.
// The link may ask for a narrower fastcall decoration than the true (this, edx, ...) form; alias those.
extern "C" {
void* __fastcall fn_004117b0(char* self, int edx) { return self + 0x110; }
void* __fastcall fn_0045aef0(char* self, int edx) { return self + 0x1a4; }
void* __fastcall fn_005834b0(char* self, int edx) { return self + 0x1b0; }
float __fastcall fn_004d6fe0(char* self, int edx) { return *(float*)(self + 0x288); }
void  __fastcall fn_004d6f80(char* self, int edx, float* out) {
    out[0] = *(float*)(self + 0x270);
    out[1] = *(float*)(self + 0x274);
    out[2] = *(float*)(self + 0x278);
}
}
#pragma comment(linker, "/alternatename:_fn_004117b0=@fn_004117b0@8")
#pragma comment(linker, "/alternatename:@fn_004117b0@4=@fn_004117b0@8")
#pragma comment(linker, "/alternatename:_fn_0045aef0=@fn_0045aef0@8")
#pragma comment(linker, "/alternatename:@fn_0045aef0@4=@fn_0045aef0@8")
#pragma comment(linker, "/alternatename:_fn_005834b0=@fn_005834b0@8")
#pragma comment(linker, "/alternatename:@fn_005834b0@4=@fn_005834b0@8")
#pragma comment(linker, "/alternatename:_fn_004d6fe0=@fn_004d6fe0@8")
#pragma comment(linker, "/alternatename:@fn_004d6fe0@4=@fn_004d6fe0@8")
#pragma comment(linker, "/alternatename:_fn_004d6f80=@fn_004d6f80@12")
#pragma comment(linker, "/alternatename:@fn_004d6f80@8=@fn_004d6f80@12")
#pragma comment(linker, "/alternatename:@fn_004d6f80@4=@fn_004d6f80@12")
