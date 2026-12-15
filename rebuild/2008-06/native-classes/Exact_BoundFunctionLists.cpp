// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/rbxgs/Client/Network/raknet30/Source
#include <afxwin.h>
#include "reflection/reflection.h"
#include "AppLeaves2008/DHTMLWindow2008.h"
#include "Network/Player.h"
#include "Network/Server2008.h"
#include "Network/Replicator2008.h"
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Lighting2008.h"
template class RBX::Reflection::BoundFuncDesc<DHTMLWindow, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Server, int(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::RunService, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::DataModel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::ChangeHistoryService, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, float(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, double(), 0>;




#include "v8datamodel/Selection.h"
#include "SoundChannel/SoundChannel.h"
#include "v8datamodel/Visit.h"
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, boost::shared_ptr<RBX::Reflection::DescribedBase>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Network::Replicator, boost::shared_ptr<RBX::Instance>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, boost::shared_ptr<RBX::Instance>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Soundscape::SoundChannel, void(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Visit, std::string(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Lighting, G3D::Vector3(), 0>;

typedef std::vector<boost::shared_ptr<RBX::Instance> > InstanceList;
template class RBX::Reflection::BoundFuncDesc<RBX::Instance, boost::shared_ptr<const InstanceList>(), 0>;
template class RBX::Reflection::BoundFuncDesc<RBX::Selection, boost::shared_ptr<const InstanceList>(), 0>;
