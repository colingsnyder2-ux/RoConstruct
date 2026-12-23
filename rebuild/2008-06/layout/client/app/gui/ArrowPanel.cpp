// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/RunStateOwner.h"

namespace RBX
{
	bool ArrowButton::isEnabled()
	{
		return dataModel->create<RunService>()->getRunState() == RS_RUNNING;
	}

	// 00656db0
	bool ArrowPanel::isVisible() const
	{
		return dataModel->getWorkspace()->getControllersUsed().hasController(controller);
	}

	// 00657240
	void ArrowPanel::init(Adorn* adorn, const std::string& title, const std::string& up, const std::string& down,
						  const std::string& left, const std::string& right, SDLKey upKey, SDLKey downKey, SDLKey leftKey,
						  SDLKey rightKey)
	{
		boost::shared_ptr<TopMenuBar> leftPanel = Creatable<Instance>::create<TopMenuBar>("LeftPanel", Layout::VERTICAL);
		leftPanel->addGuiItem(Creatable<Instance>::create<ImageWidget>(adorn, title));
		leftPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, left, leftKey, controller, dataModel));

		boost::shared_ptr<TopMenuBar> forwardBackPanel =
			Creatable<Instance>::create<TopMenuBar>("ForwardBackPanel", Layout::VERTICAL);
		forwardBackPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, up, upKey, controller, dataModel));
		forwardBackPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, down, downKey, controller, dataModel));

		boost::shared_ptr<TopMenuBar> rightPanel = Creatable<Instance>::create<TopMenuBar>(right, Layout::VERTICAL);
		rightPanel->addGuiItem(Creatable<Instance>::create<MenuSpacer>(32.0f, 32.0f));
		rightPanel->addGuiItem(Creatable<Instance>::create<ArrowButton>(adorn, right, rightKey, controller, dataModel));

		addGuiItem(leftPanel);
		addGuiItem(forwardBackPanel);
		addGuiItem(rightPanel);
	}

#ifdef NATIVE_GUIWIDGETS_PENDING
	ArrowPanel::ArrowPanel(Adorn* adorn, DataModel* dataModel, Controller::ControllerType controller)
		: TopMenuBar("ArrowPanel", Layout::HORIZONTAL)
	{
		this->dataModel = dataModel;
		this->controller = controller;
		switch (controller)
		{
		case Controller::PLAYER_CONTROLLER:
			init(adorn, "Character", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
			break;
		case Controller::PRIMARY_CONTROLLER:
			init(adorn, "Controller1", "U_key", "J_key", "H_key", "K_key", SDLK_u, SDLK_j, SDLK_h, SDLK_k);
			break;
		case Controller::SECONDARY_CONTROLLER:
			init(adorn, "Controller2", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
			break;
		}
	}
#endif

}

namespace RBX
{
	G3D::Vector2 ArrowPanel::getSize() const
	{
		if (isVisible())
			return TopMenuBar::getSize();
		else
			return G3D::Vector2::zero();
	}

	ArrowButton::ArrowButton(Adorn* adorn, const std::string& name, SDLKey key, Controller::ControllerType controller,
							 DataModel* dataModel)
		: ImageKeyButton(adorn, name, key),
		  dataModel(dataModel),
		  controller(controller)
	{
	}
}

namespace RBX {
ArrowPanel::ArrowPanel(Adorn* adorn, DataModel* model, Controller::ControllerType type)
    : TopMenuBar("ArrowPanel", Layout::HORIZONTAL, false)
{
    dataModel = model;
    controller = type;
    switch (type) {
    case Controller::PLAYER_CONTROLLER:
        this->ArrowPanel::init(adorn, "Character", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
        break;
    case Controller::PRIMARY_CONTROLLER:
        this->ArrowPanel::init(adorn, "Controller1", "U_key", "J_key", "H_key", "K_key", SDLK_u, SDLK_j, SDLK_h, SDLK_k);
        break;
    case Controller::SECONDARY_CONTROLLER:
        this->ArrowPanel::init(adorn, "Controller2", "W_key", "S_key", "A_key", "D_key", SDLK_w, SDLK_s, SDLK_a, SDLK_d);
        break;
    }
}
}

// INFERRED: layout reconstructed from the disassembly only. This is a lazily
// evaluated cached 8-byte value whose getter is a member-function pointer
// with a virtual-base adjustment (adjustor at +0x14, vbtable offset at +0x18).
struct Value8 {
    float a;
    float b;
};

typedef Value8* (__thiscall *GetterFn)(void* self, Value8* out);

struct LazyValue8 {
    Value8 cached;      // +0x00
    bool   dirty;       // +0x08
    char   pad[3];
    char*  owner;       // +0x0c
    GetterFn getter;    // +0x10
    int    adjustor;    // +0x14
    int    vbtableOff;  // +0x18
};

extern "C" Value8* __fastcall fn_00656c30(LazyValue8* self, int unusedEdx, Value8* out)
{
    if (self->dirty) {
        char* owner = self->owner;
        // INFERRED: vbptr stored at owner+0x134
        char* vbptr = *(char**)(owner + 0x134);
        int vbDelta = *(int*)(vbptr + self->vbtableOff);
        void* thisPtr = owner + 0x134 + (vbDelta + self->adjustor);
        Value8 tmp;
        Value8* r = self->getter(thisPtr, &tmp);
        self->cached.a = r->a;
        self->cached.b = r->b;
        self->dirty = false;
    }
    out->a = self->cached.a;
    out->b = self->cached.b;
    return out;
}
