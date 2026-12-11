// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// NOT BYTE-EXACT 63: candidate 21 B lacks the EH frame (fs:[0] registration, state 0) around the Inner ctor; Inner dtor variant adds atexit (32 B). Owner of the EH unwind action unknown.
// STOPGAP X3: 007fb770 007fcac0 007fdfa0 007ff500 static-init thunks: Inner ctor (004199e0) on a global member, then the owner's vptr store (0x80b730).
// INFERRED: Outer layout (vptr at +0, Inner member at +0x18) from asm: ctor on 0x96fcb8, store to 0x96fca0 after it.
struct Inner { Inner(); };
extern char vtbl_80b730[];
struct Outer { void *vp; char pad[0x14]; Inner in; __forceinline Outer() { vp = vtbl_80b730; } };
Outer g_a;
Outer g_b;
Outer g_c;
Outer g_d;
