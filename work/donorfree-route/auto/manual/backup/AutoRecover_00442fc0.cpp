// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: __RTDynamicCast(obj, vfDelta=0, srcType=0x92907c, dstType=0x92ac4c, isReference=0); result tested for non-null.
extern "C" void* __cdecl __RTDynamicCast(void* obj, int vfDelta, void* srcType, void* dstType, int isRef);

extern "C" char g_0092907c[];
extern "C" char g_0092ac4c[];

extern "C" bool __stdcall fn_00442fc0(void* p)
{
    return __RTDynamicCast(p, 0, g_0092907c, g_0092ac4c, 0) != 0;
}
