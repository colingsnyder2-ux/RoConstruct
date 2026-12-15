// explicit std instantiation (vector<Listener<Players,SuperSafeChanged>*>::_Umove); byte-exact
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#include <vector>
#include "CRobloxView.h"
typedef RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged>* LP;
template LP* std::vector<LP>::_Umove<LP*>(LP*, LP*, LP*);
