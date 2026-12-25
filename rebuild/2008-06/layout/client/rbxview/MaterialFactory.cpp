// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "viewrbx-ctor-profile/ViewNew/MaterialFactory2008.h"
#include <exception>

RBX::ViewNew::MaterialFactory::~MaterialFactory() {}

#pragma float_control(precise, on, push)
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

class MaterialBase
{
public:
	virtual ~MaterialBase();
};

namespace RenderNew
{
	class Material : public MaterialBase
	{
	public:
		Material();
		char data[0x14];
	};
}

namespace Render
{
	class Material : public MaterialBase
	{
	public:
		Material();
		char data[0x14];
	};
}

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

#pragma float_control(pop)
