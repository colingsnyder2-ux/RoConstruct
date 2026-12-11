// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /fp:fast /DNATIVE_GUIHUD_PENDING /I{headers}/_scratch_object
// 00600a00 public: __thiscall boost::detail::shared_count::shared_count<class RBX::PercentPanel *,class RBX::Creatable<class RBX::Instance>::Deleter>(class RBX::PercentPanel *,class RBX::Creatable<class RBX::Instance>::Deleter) as its own unit (template mode, extract_fn.py; includes from GuiHudBuilder2008.cpp), no afx prelude.
#include "GuiHud2008/GuiBuilder2008.h"
#include "gui/HealthHud.h"
#include "gui/ScoreHud.h"
#include "gui/ChatOutput.h"
#include "gui/WidgetChat.h"
#include "gui/WidgetMenuItem.h"
#include "gui/WidgetButtons.h"
#include "gui/EquationDisplay.h"
#include "gui/ArrowPanel.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include <G3D/Color3.h>
#include <boost/lexical_cast.hpp>

template boost::detail::shared_count::shared_count<RBX::PercentPanel *,RBX::Creatable<RBX::Instance>::Deleter>(RBX::PercentPanel *,RBX::Creatable<RBX::Instance>::Deleter);
