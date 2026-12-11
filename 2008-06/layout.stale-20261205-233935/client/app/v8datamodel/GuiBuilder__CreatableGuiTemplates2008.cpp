// =============================================================================
// GuiBuilder__CreatableGuiTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GuiBuilder__CreatableGuiTemplates2008.cpp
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

#include "gui/ArrowPanel.h"
#include "gui/WidgetButtons.h"
#include "gui/Gui.h"
#include "v8datamodel/ForceField.h"
#include "v8datamodel/DataModel.h"

using namespace RBX;
template boost::shared_ptr<ForceField> Creatable<Instance>::create<ForceField>();
template boost::shared_ptr<ImageButton> Creatable<Instance>::create<ImageButton, Adorn*, Verb*, const char*>(Adorn*, Verb*, const char*);
template boost::shared_ptr<PercentPanel> Creatable<Instance>::create<PercentPanel, Rect::Location, Rect::Location, G3D::Vector2>(
    Rect::Location,
    Rect::Location,
    G3D::Vector2);
template boost::shared_ptr<ArrowPanel> Creatable<Instance>::create<ArrowPanel, Adorn*, DataModel*, Controller::ControllerType>(
    Adorn*,
    DataModel*,
    Controller::ControllerType);
template boost::shared_ptr<ArrowButton> Creatable<Instance>::create<ArrowButton, Adorn*, std::string, SDLKey, Controller::ControllerType, DataModel*>(
    Adorn*,
    std::string,
    SDLKey,
    Controller::ControllerType,
    DataModel*);
