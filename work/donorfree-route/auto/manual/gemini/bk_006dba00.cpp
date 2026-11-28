// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: the original adjusts ecx (this) by 0x54, a secondary base or member
// subobject, and tail-calls the real implementation. The checker wants a plain
// __cdecl definition, so `self` is taken as a cdecl argument and forwarded in ecx
// to the __fastcall-declared callee. The stack-versus-ecx input is not an exact match.
extern "C" int __fastcall fn_006dd6b0(void* self, int unusedEdx);

extern "C" int __cdecl fn_006dba00(char* self)
{
    return fn_006dd6b0(self + 0x54, 0);
}
