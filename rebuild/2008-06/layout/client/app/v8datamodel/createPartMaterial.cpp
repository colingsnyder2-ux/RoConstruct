// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <exception>

class MaterialBase {
public:
    virtual ~MaterialBase();
};

namespace RenderNew { class Material : public MaterialBase { public: Material(); char data[0x14]; }; }
namespace Render { class Material : public MaterialBase { public: Material(); char data[0x14]; }; }

extern int materialFactoryType;

MaterialBase* createMaterial()
{
    if (materialFactoryType == 0)
        return new RenderNew::Material();
    else if (materialFactoryType == 1)
        return new Render::Material();
    else
        throw std::exception("Invalid factory type");
}
// native-flags: /Od /Ob0 /GS /EHsc /MD /Gy
// native-profile: vendor
