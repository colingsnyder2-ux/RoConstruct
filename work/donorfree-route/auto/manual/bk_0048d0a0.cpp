// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: callee is a __thiscall member helper whose return type is unknown; int is assumed.
extern "C" int __fastcall fn_00422c60(void* self, int unusedEdx);

// INFERRED: the target takes ecx implicitly (__thiscall, no stack args, so a plain ret
// looks like cdecl). It is modelled as a member of a file-local type and exported as
// fn_0048d0a0 through an alternatename alias.
struct Local_0048d0a0
{
    int run();
};

int Local_0048d0a0::run()
{
    return fn_00422c60((char*)this + 4, 0);
}

#pragma comment(linker, "/alternatename:_fn_0048d0a0=?run@Local_0048d0a0@@QAEHXZ")
