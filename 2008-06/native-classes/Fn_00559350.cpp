// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 00559350 RBX::Instance::clone as its own unit (hand-written: needs file-local fromXmlRoot 00559250; body from Stg1InstanceClone.cpp)
#include "v8tree/Instance.h"
#include "v8xml/SerializerV2.h"
#include <boost/scoped_ptr.hpp>

namespace RBX {
inline __declspec(noinline) boost::shared_ptr<Instance> fromXmlRoot(XmlElement* root)
{
    SerializerV2::isolateHandles(root);
    std::vector<boost::shared_ptr<Instance> > instances;
    SerializerV2 serializer;
    serializer.loadInstances(root, instances);
    if (instances.empty())
        return boost::shared_ptr<Instance>();
    return instances.front();
}

// 00559350
boost::shared_ptr<Instance> Instance::clone()
{
    XmlElement* top = SerializerV2::newRootElement();
    top->addChild(write());
    boost::scoped_ptr<XmlElement> root(top);
    return fromXmlRoot(root.get());
}
}
