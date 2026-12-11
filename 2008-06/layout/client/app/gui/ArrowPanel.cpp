// 2008-06 native RBX::ArrowPanel / RBX::ArrowButton unit, second part (inactive): 00656c30..00657c00 (the rows that
// native-classes/ArrowPanel.cpp, verified by tests/record_native_widget.py, does not compile). Classes and layout in
// native-headers/gui/ArrowPanel.h (read-only here); verified by tests/record_native_gui_widgets2008.py.
//
//   ArrowButton::isEnabled 00657be0 (slot 30 of 0084bffc): dataModel (+0x188) -> ServiceProvider::create<RunService>
//   004530f0, then RunService::runState (+0x1b4) == RS_RUNNING.
//   The create<...> / shared_ptr<...> template instances that only ArrowPanel::init 00657240 calls:
//   create<ImageWidget>(Adorn*, std::string) 00656f60 (call 00657295), create<TopMenuBar>(std::string, Layout::Style)
//   00657000 (call 00657504) are instantiated explicitly so that the main build compiles them from the current
//   headers; shared_ptr<ImageWidget>(ImageWidget*, Deleter) 00656e00 (call 00656fce) follows from create<ImageWidget>.
//   shared_ptr<ArrowButton>(ArrowButton*, Deleter) 00656eb0 (call 0065720d) follows only from the pending
//   create<ArrowButton>.
//
// NATIVE_GUIWIDGETS_PENDING bodies need declarations the owners' headers lack (the generated overlay under
// out/native-layouts/gui-widgets2008-pending supplies them; see the recorder):
//   * gui/ArrowPanel.h  ArrowPanel::init(Adorn*, five const std::string&, four SDLKey) (the constructor 00657780 calls
//                       00657240 with ten arguments, ret 0x28);
//   * util/Object.h     Creatable<T>::create with five parameters (create<ArrowButton> 00657190 forwards five
//                       arguments to the ArrowButton constructor 006570a0 at 006571f3).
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

	// 00657240: ArrowPanel::init (ret 0x28). Panel names "LeftPanel" 0084c08c / "ForwardBackPanel" 0084c078, the
	// right panel is named after `right` (create<TopMenuBar, std::string, Layout::Style> 00657000), MenuSpacer(32, 32)
	// from 00833eac. The five-parameter create<ArrowButton> 00657190 comes from the creatable-n-params overlay of
	// util/Object.h (flags line), the same overlay CreatableGuiTemplates2008.cpp uses.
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
	// 00657780: already defined (and exact) in native-classes/ArrowPanel.cpp; this copy stays guarded off.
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

	template boost::shared_ptr<ImageWidget> Creatable<Instance>::create<ImageWidget, Adorn*, std::string>(Adorn*, std::string);
	template boost::shared_ptr<TopMenuBar> Creatable<Instance>::create<TopMenuBar, std::string, Layout::Style>(std::string, Layout::Style);
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class boost::shared_ptr<RBX::ImageWidget>;

// 2008-06 native RBX::ArrowPanel / RBX::ArrowButton unit (inactive): 00656bf0..00657c00.
// Layout and addresses in native-headers/gui/ArrowPanel.h; verified by tests/record_native_widget.py.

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

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<RBX::TextureProxyBase>;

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
