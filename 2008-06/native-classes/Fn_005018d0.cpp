// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 005018d0 class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl boost::lexical_cast<class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,int>(int const &) as its own unit (template mode, extract_fn.py; includes from ScoreHud.cpp), no afx prelude.
#include "gui/ScoreHud.h"
#include "v8tree/Service.h"
#include "v8tree/InstanceEvents.h"
#include "Network/Players.h"
#include "Network/Player.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Team.h"
#include "util/Color.h"
#include <boost/lexical_cast.hpp>
#include <vector>
#include <memory>
#include "util/Name.h"
#include "LuaBridge2008/LuaArguments2008.h"

template std::basic_string<char,std::char_traits<char>,std::allocator<char> > boost::lexical_cast<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,int>(int const &);
