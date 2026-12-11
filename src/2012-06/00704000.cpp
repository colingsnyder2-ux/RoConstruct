// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <vector>
namespace boost { template<class T> class weak_ptr { public: T* px; void* pn; }; }
namespace G3D { class Vector3 { public: float x, y, z; }; }
namespace RBX {
class PartInstance;
class RootInstance;
typedef std::vector<boost::weak_ptr<PartInstance> > PartArray;
class MegaDragger {
public:
    MegaDragger(PartInstance* mousePart, const PartArray& partArray, RootInstance* rootInstance, bool flag);
    ~MegaDragger();
    char data[0x28];
};
class RootInstance {
public:
    enum MoveType { MOVE_DROP, MOVE_NO_DROP };
    void moveSafe(MegaDragger& megaDragger, G3D::Vector3 move, MoveType moveType);
    void moveSafe(PartArray& partArray, G3D::Vector3 move, MoveType moveType);
};
void RootInstance::moveSafe(PartArray& partArray, G3D::Vector3 move, MoveType moveType)
{
    MegaDragger megaDragger(0, partArray, this, true);
    moveSafe(megaDragger, move, moveType);
}
}