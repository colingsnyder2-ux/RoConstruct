// from server: 82% by Xemicl
// roc-cl: 50727
// roc-flags: /O2 /GS- /EHsc /MD
struct Base { virtual ~Base() { if (b) delete b; b = 0; e = 0; c = 0; } char pad[0x44]; int* b; int* e; int* c; };
struct Y : Base { Y(); };
Y::Y() {}
