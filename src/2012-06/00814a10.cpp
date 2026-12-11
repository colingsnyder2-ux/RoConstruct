// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /GR
struct Desc;
extern Desc desc;
namespace RBX {
class Joint { public: virtual ~Joint(); };
class ManualWeldJoint : public Joint { public: char pad[0x90]; int v; };
class ManualGlueJoint : public Joint { public: char pad[0xf8]; int v; };
}
using namespace RBX;
struct S {
    char pad[0xa8];
    Joint* joint;
    void raisePropertyChanged(Desc&);
    void set(int v);
};

void S::set(int v)
{
    ManualWeldJoint* a = dynamic_cast<ManualWeldJoint*>(joint);
    ManualGlueJoint* b = dynamic_cast<ManualGlueJoint*>(joint);
    if (a) {
        if (v != a->v) {
            a->v = v;
            raisePropertyChanged(desc);
        }
    } else if (b) {
        if (v != b->v) {
            b->v = v;
            raisePropertyChanged(desc);
        }
    }
}