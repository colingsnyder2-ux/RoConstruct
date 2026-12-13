// from server: 100% by colin
// roc-flags: /O2 /GS- /EHsc /MD
#pragma optimize("g", off)
struct B{void f();}; struct S_005404d0{char pad[0x8]; B b; void g();};
void S_005404d0::g(){b.f();}
// native-profile: vendor
// native-flags: /O2 /GS- /EHsc /MD
