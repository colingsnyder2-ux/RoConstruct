// native-flags: /O2 /Ob2 /Oy- /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 00541d90: 11 B, cdecl, returns arg + 0x15. Callers declare char*(VChunk*).
// INFERRED: field-address accessor (&chunk->member at +0x15); real class/member name unknown (unit VChunk/Mesh).
struct VChunk;
char* fn_00541d90(VChunk* p)
{
    return (char*)p + 0x15;
}
