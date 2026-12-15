// native-flags: /O2 /Ob2 /GS- /EHsc /MD /D_DLL
// STOPGAP X8 NOT BYTE-EXACT 74 vs 63: always adds atexit(dtor); ~35 shape variants tried (EHa, /EHs, throw(), init_seg, inline dtors, /O1, /GS)
struct A { virtual ~A() {} int pad[5]; };   // INFERRED: vptr + 0x14 bytes before the +0x18 base
struct B { B(); ~B(); int d[4]; };
struct Outer : A, B { };
Outer g1;
