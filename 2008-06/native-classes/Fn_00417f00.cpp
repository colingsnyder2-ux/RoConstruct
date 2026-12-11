// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
// 00417f00 protected: struct std::_List_nod<struct RBX::Reflection::SignatureDescriptor::Item,class std::allocator<struct RBX::Reflection::SignatureDescriptor::Item> >::_Node * __thiscall std::list<struct RBX::Reflection::SignatureDescriptor::Item,class std::allocator<struct RBX::Reflection::SignatureDescriptor::Item> >::_Buynode(struct std::_List_nod<struct RBX::Reflection::SignatureDescriptor::Item,class std::allocator<struct RBX::Reflection::SignatureDescriptor::Item> >::_Node *,struct std::_List_nod<struct RBX::Reflection::SignatureDescriptor::Item,class std::allocator<struct RBX::Reflection::SignatureDescriptor::Item> >::_Node *,struct RBX::Reflection::SignatureDescriptor::Item const &) as its own unit (template mode, extract_fn.py; includes from ReplicatorRecovery_004b96b0.cpp), no afx prelude.
#include "Network/Replicator2008.h"
#include "Network/ReplicatorMarker.h"
#include "util/Profiling.h"
#include "RakPeerInterface.h"
#include "Network/NetworkSettings.h"
#include "Network/PhysicsSenders2008.h"
#include <G3D/System.h>
#include "reflection/signal.h"

template std::_List_nod<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Node * std::list<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Buynode(std::_List_nod<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Node *,std::_List_nod<RBX::Reflection::SignatureDescriptor::Item,std::allocator<RBX::Reflection::SignatureDescriptor::Item> >::_Node *,RBX::Reflection::SignatureDescriptor::Item const &);
