// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: vtable addresses stored by the compiler-generated deleting destructor.
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];

// INFERRED: zeroPointer at func_004f0840 is thiscall with no stack arguments.
extern "C" void __fastcall fn_004f0840(void* self);

// INFERRED: a rethrow-only handler keeps the EH scope minimal, matching the
// original function's small scope table and FS:[0] frame.
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags)
{
    try {
        *reinterpret_cast<void**>(self) = g_0826fec;
        fn_004f0840(self);
    } catch (...) {
        throw;
    }
    *reinterpret_cast<void**>(self) = g_0826e94;
    if (flags & 1)
        ::operator delete(self);
    return self;
}
