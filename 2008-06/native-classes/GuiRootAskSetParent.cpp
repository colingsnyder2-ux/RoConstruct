// n29: GuiRoot::askSetParent provider. The 00618a40 roc-lib export defined it
// (canonical obj body: mov al,1; ret 4 -> returns true; ICF-shared with other
// `return true` overrides, e.g. 00565ff0). Trimming that export left it undefined.
#include "gui/Gui.h"

namespace RBX {
bool GuiRoot::askSetParent(const Instance*) const { return true; }
}
