// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS

// INFERRED: vtable addresses stored by the compiler-generated deleting destructor.
extern "C" char g_0826fec[];
extern "C" char g_0826e94[];

// INFERRED: zeroPointer at func_004f0840 is thiscall with no stack arguments.
extern "C" void __fastcall fn_004f0840(void* self);

// INFERRED: a C++ try/catch reproduces the FS:[0] frame of the original
// WeakReferenceCountedPointer destructor; the catch funclet stores the base vtable.
extern "C" void* __fastcall fn_004f0b60(void* self, int unusedEdx, unsigned int flags)
{
    try {
        *reinterpret_cast<void**>(self) = g_0826fec;
        fn_004f0840(self);
    } catch (...) {
        *reinterpret_cast<void**>(self) = g_0826e94;
    }
    if (flags & 1)
        ::operator delete(self);
    return self;
}
