// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// stg1: RBX::Instance::clone 00559350 from the original bytes (replaces the StopgapLuaPush2008 clone, 41%).
// clone = toNewXmlRoot(this) (SerializerV2::newRootElement 00591a30 + addChild(write())), then fromXmlRoot(root)
// 00559250 (SerializerV2::isolateHandles 00593480, loadInstances 00593250 into a vector, front or empty), then
// `delete root`. The stopgap omitted isolateHandles and tested write()'s result.
// INFERRED: fromXmlRoot is the static Instance::fromXmlRoot of openrbx v8tree/Instance.cpp; the core header does not
// declare it, so it is a file-local out-of-line function here (the original keeps it out of line: 00559250).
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
