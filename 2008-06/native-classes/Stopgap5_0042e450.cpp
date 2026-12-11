// STOPGAP: getter returning &g_00856018 (orig: jmp 006e1950 = mov eax,0x856018; ret), not exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
extern "C" char g_00856018[];
extern "C" void* __fastcall fn_0042e450() { return g_00856018; }
#pragma comment(linker, "/alternatename:_fn_0042e450=@fn_0042e450@0")
#pragma comment(linker, "/alternatename:_func_0042e450=@fn_0042e450@0")
#pragma comment(linker, "/alternatename:@func_0042e450@0=@fn_0042e450@0")
