// from server: 100% by Xemicl
// roc-cl: 21022
// roc-flags: /O2 /GS- /EHsc /MD /GR
namespace RBX {
class CameraSubject { public: virtual ~CameraSubject(); int f(); };
class Instance : public CameraSubject { };
struct Obj { char pad[0xa4]; int val; };
Obj* getObj(Instance*);
int CameraSubject::f() {
    Instance* d = dynamic_cast<Instance*>(this);
    if (d) {
        Obj* o = getObj(d);
        if (o) return o->val;
    }
    return 0;
}
}