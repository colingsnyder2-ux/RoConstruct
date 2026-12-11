// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Base { Base(const Base&); virtual ~Base(); char pad[0x24]; };
struct String { __declspec(dllimport) String(const String&); __declspec(dllimport) ~String(); char d[28]; };
struct D : Base {
    int a, b; String s;
    D(const D& o);
    virtual ~D();
};
D::D(const D& o) : Base(o), a(o.a), b(o.b), s(o.s) {}
