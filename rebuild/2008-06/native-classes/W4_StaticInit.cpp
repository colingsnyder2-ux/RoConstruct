// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG
// STOPGAP W4: atexit destructors 007fcb00 / 007ff8c0 (member dtor 004199e0, then vptr store 0x80b730).
// INFERRED: layout (vptr + 0x14 bytes, then M member at +0x18) from the asm only; real class unknown.
struct M { ~M(); char d[16]; };
struct P { virtual ~P() {} char pad[0x14]; };
struct A : P { M m; };
struct B : P { M m; };
A gA;
B gB;
