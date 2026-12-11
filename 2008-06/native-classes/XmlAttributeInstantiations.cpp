// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// Template instantiations of v8xml/XmlElement.h that the 2008 exe emits as out-of-line functions:
//   XmlAttribute::XmlAttribute<std::string>(Name, string) 00496170, <InstanceHandle> 00558030,
//   XmlElement::addAttribute<std::string> 00497120, <const Name*> 00557e30, <InstanceHandle> 00558830, <const char*> 00591970.
// Without a definition of the XmlAttribute constructor the string addAttribute (every XML save) calls address 0.
#include "v8xml/XmlElement.h"
#include <string>

template XmlAttribute::XmlAttribute(const RBX::Name&, std::string);
template XmlAttribute::XmlAttribute(const RBX::Name&, RBX::InstanceHandle);
template void XmlElement::addAttribute(const RBX::Name&, std::string);
template void XmlElement::addAttribute(const RBX::Name&, const RBX::Name*);
template void XmlElement::addAttribute(const RBX::Name&, RBX::InstanceHandle);
template void XmlElement::addAttribute(const RBX::Name&, const char*);
