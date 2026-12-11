// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
struct __declspec(dllimport) String { String(const char*); ~String(); char d[28]; };
struct Base { Base(void*, const String &); virtual ~Base(); int a, b; };
struct D : Base { int m; D(void* x, int y); virtual ~D(); };
D::D(void* x, int y) : Base(x, "ToggleFullScreen"), m(y) {}
