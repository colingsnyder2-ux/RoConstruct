// native-flags: /O2 /Ob2 /GS- /EHsc /MD /D_DLL
// STOPGAP X4: static-init thunks 007fb770 007fcac0 007fdfa0 007ff500 (shape probe, not yet byte-exact)
struct A { virtual ~A() {} int pad[5]; };   // INFERRED: vptr + 0x14 bytes before the +0x18 base
struct B { B(); ~B(); int d[4]; };          // B::B is the out-of-line 004199e0
struct Outer : A, B { };
Outer g1, g2, g3, g4;
