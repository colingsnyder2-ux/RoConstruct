// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

struct Tag {};

// INFERRED: the disassembly shows a plain cdecl call (4 pushes, "add esp, 0x10"), not a thiscall.
// The fourth argument is an empty by-value struct, as in the verified analog.
extern "C" void __cdecl fn_005a0af0(void* source, void* destination, int operation, Tag tag);

extern "C" void __cdecl fn_005a12e0(void* source, void* destination, int operation)
{
    if (operation != 3)
        fn_005a0af0(source, destination, operation, Tag());
    else
        *static_cast<unsigned long*>(destination) = 0x0094B940UL;
}
