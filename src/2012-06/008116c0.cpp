// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /GR
namespace RBX {
class Joint { public: virtual ~Joint(); };
class ManualWeldJoint : public Joint { public: int pad[0x25]; int a; };
class ManualGlueJoint : public Joint { public: int pad[0x3f]; int b; };
}
struct S { char pad[0xa8]; RBX::Joint* j; int f(); };
int S::f() { int r = -1;
    RBX::ManualWeldJoint* w = dynamic_cast<RBX::ManualWeldJoint*>(j);
    RBX::ManualGlueJoint* g = dynamic_cast<RBX::ManualGlueJoint*>(j);
    if (w) r = w->a; else if (g) r = g->b; return r;
}


