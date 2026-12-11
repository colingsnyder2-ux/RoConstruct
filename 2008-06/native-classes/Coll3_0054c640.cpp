// native-flags: /O2 /Ob2 /Oy- /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 0054c640: 11 B, cdecl, returns arg + 0x4. Callers declare char*(VChunk*).
// INFERRED: field-address accessor (&chunk->member at +0x4); real class/member name unknown (unit VChunk/Mesh).
struct VChunk;
char* fn_0054c640(VChunk* p)
{
    return (char*)p + 0x4;
}
