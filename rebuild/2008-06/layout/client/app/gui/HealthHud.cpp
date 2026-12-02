// =============================================================================
// HealthHud.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/gui/HealthHud.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// 2008-06 native RBX::HealthHud unit (inactive): 00656490..00656940.
// Layout and addresses in native-headers/gui/HealthHud.h; verified by tests/record_native_widget.py.
#include "gui/HealthHud.h"
#include "v8datamodel/Visit.h"
#include "humanoid/Humanoid2008.h"
#include "util/Color.h"

namespace RBX
{
	HealthHud::HealthHud()
	{
		setGuiSize(G3D::Vector2(10.0f, 100.0f));
	}

	// 00656690
	void HealthHud::render2d(Adorn* adorn)
	{
		G3D::Rect2D viewport = adorn->getViewport();
		float height = viewport.height() * 0.125f;
		setGuiSize(G3D::Vector2(height * 0.1f, height));

		int textSize = (int)(height * 0.18f);

		if (!visit)
			visit = shared_from(ServiceProvider::find<Visit>(this));

		if (visit)
		{
			if (Humanoid* humanoid = Humanoid::getLocalHumanoidFromContext(this))
			{
				Rect rect = getMyRect();
				Rect greenBarRect = rect;
				Rect redBarRect = rect;

				greenBarRect.low.y = rect.high.y - (rect.high.y - rect.low.y) * (humanoid->getHealth() / humanoid->getMaxHealth());
				redBarRect.high.y = greenBarRect.low.y;

				adorn->rect2d(greenBarRect.toRect2D(), G3D::Color4(Color::lightGreen(), 1.0f));
				adorn->rect2d(redBarRect.toRect2D(), G3D::Color4(G3D::Color3::red(), 1.0f));

				G3D::Color4 textColor(G3D::Color3::blue(), 1.0f);
				adorn->drawFont2D("Health", rect.positionPoint(Rect::CENTER, Rect::BOTTOM), textSize, textColor,
					G3D::Color4::clear(), Adorn::XALIGN_CENTER,
					Adorn::YALIGN_TOP, Adorn::PROPORTIONAL_SPACING);
			}
		}
	}
}

// INFERRED: the real class names are unknown. These local stand-ins give a
// polymorphic base (RTTI descriptor 0x92907c) and a derived type
// (descriptor 0x92e15c). The parent pointer is at offset 0x104.
struct InstanceBase {
    virtual ~InstanceBase() {}
    char pad[0x100];
    InstanceBase* parent; // +0x104
};

struct TargetType : public InstanceBase {
    virtual void anchor() {}
};

// thiscall helper at 0x452b40, declared per the fixed convention.
// INFERRED: the return type is a pointer-sized value.
extern "C" void* __fastcall fn_00452b40(TargetType* self, int unusedEdx);

// Walks up the parent chain and calls fn_00452b40 on the first ancestor
// that is a TargetType (tail call). Returns null if none is found.
extern "C" void* fn_00656640(InstanceBase* node)
{
    while (node) {
        TargetType* t = dynamic_cast<TargetType*>(node);
        if (t)
            return fn_00452b40(t, 0);
        node = node->parent;
    }
    return 0;
}
