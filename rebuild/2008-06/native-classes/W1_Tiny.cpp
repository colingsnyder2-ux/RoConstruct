// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast
// STOPGAP local-class-name tiny functions (W1 queue); owner adds aliases.
#include <stdlib.h>
// 00402410 std::bad_alloc-ish "has container" test: *this != 0
struct S_00402410 { void* p; bool f(); };
bool S_00402410::f() { return p != 0; }
// 00433360 CNullDoc: returns address of a global
extern char G_00433360;
char* func_00433360() { return &G_00433360; }
// 0057d240 RBX::Instance SignalDesc getter: field at +0x194
struct S_0057d240 { char pad0[404]; int m_x; int f(); };
int S_0057d240::f() { return m_x; }
// 00649300 std::numeric_limits<float>::infinity(): fld [const]
