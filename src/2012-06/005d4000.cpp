// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct Desc { bool isA(const Desc*); };
struct B1 { char pad[0x1c]; };
struct B2 { char pad[0xc]; Desc* desc; };
struct Inst : B1, B2 {};
struct Src { int a; char pad[0x20]; int b; };
extern const Desc* classDesc();
static __forceinline Inst* cast(Inst* p) {
  if (p) { B2* b2 = p; if (b2) { Desc* d = b2->desc; if (d->isA(classDesc())) return static_cast<Inst*>(b2); } }
  return 0;
}
struct Creator { int a, b; Inst* c; int d; Creator(Inst* p, Src* s); };
Creator::Creator(Inst* p, Src* s) : a(s->a), b(s->b) {
  c = cast(p); d = 0; if (c) d = 1;
}