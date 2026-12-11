// from server: 100% by Xemicl
// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD /D_SECURE_SCL=0
#include <vector>
namespace G3D { class Vector3; class Ray; }
namespace RBX {
class PartInstance; class ContactManager; class Primitive; class HitTestFilter;
class MouseCommand {
public:
    static PartInstance* getMousePart(const G3D::Ray& ray, const ContactManager& contactManager, const std::vector<const Primitive*>& ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxDistance);
    static PartInstance* getMousePart(const G3D::Ray& ray, const ContactManager& contactManager, const Primitive* ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxDistance);
};
PartInstance* MouseCommand::getMousePart(const G3D::Ray& ray, const ContactManager& contactManager, const Primitive* ignore, const HitTestFilter* filter, G3D::Vector3& hitPoint, float maxDistance)
{
    std::vector<const Primitive*> ignorePrims;
    ignorePrims.push_back(ignore);
    return getMousePart(ray, contactManager, ignorePrims, filter, hitPoint, maxDistance);
}
}