// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const String& o); ~String(); char d[28]; };
struct SP { void* a; void* b; SP() : a(0), b(0) {} ~SP(); };
struct Base { char pad[0x54]; Base(); virtual ~Base(); };
struct D : Base { SP s; String n; D(String name); virtual void f(); };
D::D(String name) : n(name) {}
