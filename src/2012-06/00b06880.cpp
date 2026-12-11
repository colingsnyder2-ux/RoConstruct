// from server: 83% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD
struct Fl { bool a, b; };
inline Fl mk() { Fl f; f.a = false; f.b = false; return f; }
struct Base { Base(int, const char*, const char*, const char*, int, Fl, int); virtual ~Base(); char pad[0x30]; };
struct Foo : Base {
    int m34, m38;
    Foo() : Base(0x140, "DragStopped", "x", "y", 0, mk(), 0), m34(0), m38(1) {}
    ~Foo();
};
static Foo g;

