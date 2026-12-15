// native-flags: /O2 /Ob2 /Oy- /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00543640: 11 B, cdecl, returns arg + 0xc. Callers declare char*(VChunk*).
// INFERRED: field-address accessor (&chunk->member at +0xc); real class/member name unknown (unit VChunk/Mesh).
struct VChunk;
char* fn_00543640(VChunk* p)
{
    return (char*)p + 0xc;
}
