// native-flags: /O2 /Ob2 /Oy- /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00542e00: 11 B, cdecl, returns arg + 0x1d. Callers declare char*(VChunk*).
// INFERRED: field-address accessor (&chunk->member at +0x1d); real class/member name unknown (unit VChunk/Mesh).
struct VChunk;
char* fn_00542e00(VChunk* p)
{
    return (char*)p + 0x1d;
}
