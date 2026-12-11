// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct T { ~T(); };
struct Ptr { T* p; ~Ptr() { delete p; } };
struct S { char pad[8]; Ptr a; Ptr b; ~S(); };
S::~S() {}

