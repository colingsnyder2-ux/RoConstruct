// from server: 75% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
namespace RBX {
class Instance { public: virtual ~Instance(); };
class ModelBase : public Instance { };
}
extern bool gflag;
struct Outer { char pad[0x38]; RBX::Instance *p; RBX::Instance *g(); };
struct Sub { bool f(); };
bool Sub::f(){ Outer *o = (Outer *)((char *)this - 0x90); RBX::ModelBase *m = dynamic_cast<RBX::ModelBase *>(*(RBX::Instance **)((char *)this - 0x58)); if (m) { RBX::Instance *q = o->p; if (o->g() != q) return false; } return gflag; }
