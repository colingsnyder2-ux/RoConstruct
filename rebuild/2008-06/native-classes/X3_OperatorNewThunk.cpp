// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// STOPGAP X3: 006a0920 `jmp [0x803f24]` (operator new import) as a tail call through a dllimport pointer.
extern "C" __declspec(dllimport) void *__cdecl imp_new(unsigned int);
void *__cdecl x3_new(unsigned int n) { return imp_new(n); }
