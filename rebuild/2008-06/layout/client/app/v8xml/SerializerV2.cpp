// SerializerV2 handle isolation (v8xml/SerializerV2.cpp): buildIsolationMap 00592780 and
// SerializerV2::isolateHandles 00593480. Both lie in the ArchiveBinder / SerializerV2 object (between
// ArchiveBinder::resolveRefs 00592720 and ArchiveBinder() 00592940; loadInstances 00593250 and load 00593730 follow
// in SerializerV2Load.cpp, flags copied from it and ArchiveBinder.cpp). Identities: registry
// ?buildIsolationMap@@YAXPAVXmlElement@@AAV?$map@PAVInstance@RBX@@VInstanceHandle@2@...@std@@@Z (external linkage,
// self-recursive call at 00592892) and ?isolateHandles@SerializerV2@@SAXPAVXmlElement@@@Z. Body shape: donor
// rbxgs v8xml/SerializerV2.cpp. isolate 00591d30 is in the XmlElement object (next to
// XmlNameValuePair::replaceHandles 00591c60), so it is only declared here.
#include "v8xml/XmlElement.h"
#include "metadata-load/v8xml/SerializerV2.h"

void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap); // 00591d30

// 00592780. Callees: XmlElement::findAttribute(name_referent) 0057c2b0, XmlNameValuePair::getValue(InstanceHandle&)
// 0057c6e0, InstanceHandle::getTarget 004915b0, map<Instance*,InstanceHandle>::operator[] 00592610 (COMDAT twin),
// shared_ptr count assignment 004025b0. The RBXASSERTs compile out in release.
// BLOCKER (core util/Handle.h, header owner): it declares `~InstanceHandle(void);` out of line (INFERRED header-gap
// row), while the client inlines the shared_ptr release of h and drops the dtor of the null temporary. With that one
// line removed in a scratch copy of util/Handle.h this body is EXACT (measured batch 32).
void buildIsolationMap(XmlElement* element, std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap)
{
	XmlAttribute* referent = element->findAttribute(name_referent);
	if (referent)
	{
		RBX::InstanceHandle h;
		referent->getValue(h);

		isolationMap[h.getTarget().get()] = RBX::InstanceHandle();
	}

	for (XmlElement* child = element->firstChild(); child != NULL; child = element->nextChild(child))
	{
		buildIsolationMap(child, isolationMap);
	}
}

// 00593480. Callees: map ctor 00589190, buildIsolationMap 00592780, isolate 00591d30, ~_Tree 004b16a0.
void SerializerV2::isolateHandles(XmlElement* root)
{
	std::map<RBX::Instance*, RBX::InstanceHandle> isolationMap;

	buildIsolationMap(root, isolationMap);
	isolate(root, isolationMap);
}

// SerializerV2::loadInstances 00593250 (550 B) and SerializerV2::load(std::istream&, DataModel*) 00593730 (1142 B).
// Both follow ~ArchiveBinder 005931e0 in the SerializerV2 / ArchiveBinder object (ArchiveBinder.cpp holds the binder
// rows, SerializerRoot.cpp loadXML; neither is this batch's file, flags copied from them). Identities: registry
// ?loadInstances@SerializerV2@@QAEXPAVXmlElement@@AAV?$vector@V?$shared_ptr@VInstance@RBX@@@boost@@...@std@@@Z
// (identity-closure, unique body) and ?load@SerializerV2@@QAEXAAV?$basic_istream@DU?$char_traits@D@std@@@std@@PAVDataModel@RBX@@@Z
// (identity-closure). Body shape: openrbx v8xml/SerializerV2.cpp (2007 client analog), adjusted to the 2008 bytes.
//
// Both bodies are guarded: each needs one declaration that a core header lacks (owner proposals, measured below).
#ifdef NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED
#include "util/NativeContentProvider.h" // first: it renames the donor ContentProvider declaration
#include "v8datamodel/DataModel.h"
#endif
#include "v8xml/XmlSerializer.h"
#include <G3D/Log.h>
#ifndef NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED
#include "v8datamodel/DataModel.h" // SerializerV2::load(XmlElement*, DataModel*) converts DataModel* to Instance*
#endif

// 00593500 ?load@SerializerV2@@SAXPAVXmlElement@@PAVDataModel@RBX@@@Z (static, registry identity-closure; callers
// CRobloxDoc::handle_455580 at 00455744 and loadXML 00593570 at 00593690; both are call sites, not functions).
// Same ArchiveBinder object: ArchiveBinder() 00592940, the data model's Instance::readChildren 0055b6a0 (public in v8tree/Instance.h), resolveRefs 00592720 called directly,
// ~ArchiveBinder 005931e0 (EH state 0, handler 007d1df8). Body follows openrbx v8xml/SerializerV2.cpp.
void SerializerV2::load(XmlElement* root, RBX::DataModel* dataModel)
{
	ArchiveBinder binder;
	dataModel->readChildren(root, binder);
	binder.resolveRefs();
}

#ifdef NATIVE_INSTANCE_READ_DECLARED
// 00593250 (`ret 8`). Callees: findAttribute 0057c2b0, getValue(int&) 0057c4f0, ArchiveBinder() 00592940,
// findFirstChildByTag 0057c230, getValue(const Name*&) 0057c360, AbstractFactoryProduct<Instance>::create 00420190,
// Instance::read 0055b6f0, vector push_back 00420110, StandardOut::singleton 00569620 / print 005693a0
// ("Unknown object class \"%s\" while reading XML" 00831f34), findNextChildWithSameTag 0057c250,
// resolveRefs 00592720, ~ArchiveBinder 005931e0, G3D::Log::common 00509db0 / println 00509ef0 (00831ee0).
// BLOCKER: core v8tree/Instance.h does not declare `void read(const ::XmlElement*, IReferenceBinder&); // 0055b6f0`
// (public; the body is in AppUnit558_2008Instance.cpp). With that one line in a scratch copy of Instance.h this body
// compiles to 550 bytes, IDENTICAL to 00593250 (relocations masked).
void SerializerV2::loadInstances(XmlElement* root, std::vector<boost::shared_ptr<RBX::Instance> >& instances)
{
	if (root->getTag() == tag_roblox)
	{
		XmlAttribute* version = root->findAttribute(tag_version);
		if (version && version->getValue(schemaVersionLoading) && schemaVersionLoading >= 4)
		{
			ArchiveBinder binder;
			const XmlElement* itemElement = root->findFirstChildByTag(tag_Item);
			while (itemElement)
			{
				const RBX::Name* className = NULL;
				if (itemElement->findAttributeValue(tag_class, className))
				{
					boost::shared_ptr<RBX::Instance> instance = RBX::AbstractFactoryProduct<RBX::Instance>::create(*className);
					if (instance)
					{
						instance->read(itemElement, binder);
						instances.push_back(instance);
					}
					else
					{
						RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING, "Unknown object class \"%s\" while reading XML", className ? className->c_str() : "");
					}
				}
				itemElement = root->findNextChildWithSameTag(itemElement);
			}
			binder.resolveRefs();
			return;
		}
	}
	G3D::Log::common()->println("Version 1.0 - 3.0 model files not supported - all future version will be supported");
}
#endif

#ifdef NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED
// 00593730 (`ret 8`). Strings 008321b8 / 0083217c / 00832150 / 00832124 and "(1)".."(6)" 008320bc / 00832088 /
// 00832054 / 00832020 / 008320f0 / 00831fec; "RBX_" 008321b0 compared by the inline strcmp; std::runtime_error
// 00409d50; non-"RBX_" and final paths call loadXML 00593570; the compound-file loop calls
// ServiceProvider::create<ContentProvider> 0041eea0 (NULL-checked provider) and ContentProvider 00562a30 (hidden
// ContentId return, destroyed at once).
// BLOCKER: the native ContentProvider (core util/NativeContentProvider.h) does not declare the donor
// `ContentId readContent(const char* id, std::istream& stream, unsigned long dataLength); // 00562a30`. With that line
// (public, after getContent) in a scratch copy of the header this body compiles to 1142 bytes, IDENTICAL to 00593730
// (relocations masked). Trial 1 (loadXML once after the if/else, openrbx shape): 1121 B, `this` spilled instead of
// kept in edi (rejected); trial 2 (loadXML and return inside the non-"RBX_" branch): exact.
void SerializerV2::load(std::istream& stream, RBX::DataModel* dataModel)
{
	char header[5];
	header[4] = 0;
	if (!stream.read(header, 4).good())
		throw std::runtime_error("SerializerV2::load can't read header");

	if (strcmp(header, "RBX_") != 0)
	{
		stream.clear();
		stream.seekg(0, std::ios_base::beg);
		loadXML(stream, dataModel);
		return;
	}
	else
	{
		unsigned long fileFormatVersion;
		if (!stream.read((char*)&fileFormatVersion, 4).good())
			throw std::runtime_error("SerializerV2::load can't read old fileFormatVersion");
		if (fileFormatVersion != 1)
			throw std::runtime_error("SerializerV2::load canfileFormatVersion!=1");

		unsigned long contentPos = 0;
		if (!stream.read((char*)&contentPos, 4).good())
			throw std::runtime_error("SerializerV2::load can't read contentPos");

		if (contentPos != 0)
		{
			std::streamoff xmlPos = stream.tellg();
			stream.clear();
			stream.seekg(contentPos, std::ios_base::beg);

			while (stream.peek())
			{
				char id[33];
				id[32] = 0;
				if (!stream.read(id, 32).good())
					throw std::runtime_error("SerializerV2::load error reading compound file (1)");

				unsigned long contentLength;
				if (!stream.read((char*)&contentLength, 4).good())
					throw std::runtime_error("SerializerV2::load error reading compound file (2)");

				char compression;
				if (!stream.read(&compression, 1).good())
					throw std::runtime_error("SerializerV2::load error reading compound file (3)");
				if (compression != 0)
					throw std::runtime_error("SerializerV2::load error reading compound file (4)");

				RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel)->readContent(id, stream, contentLength);
			}

			stream.clear();
			stream.seekg(xmlPos, std::ios_base::beg);
		}

		char xmlCompression;
		if (!stream.read(&xmlCompression, 1).good())
			throw std::runtime_error("SerializerV2::load error reading compound file (5)");
		if (xmlCompression != 0)
			throw std::runtime_error("SerializerV2::load error reading compound file (6)");
	}

	loadXML(stream, dataModel);
}
#endif

// isolate 00591d30 (?isolate@@YAXPAVXmlElement@@ABV?$map@PAVInstance@RBX@@VInstanceHandle@2@...@std@@@Z, registry
// name, external linkage). It lies in the XmlElement object directly after XmlNameValuePair::replaceHandles 00591c60
// (XmlNameValuePair.cpp, flags copied from it); its only caller is SerializerV2::isolateHandles 00593480
// (SerializerV2Isolation.cpp). Body shape from the target: replaceHandles on the element's own XmlNameValuePair
// (+0x10), then on every attribute (attributes list +0x20, XmlAttribute pair at +8, next sibling +0), then recursion
// over the child elements (Parent<XmlElement> first child +4, next sibling +0).

void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap);

// 00591d30
void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap)
{
	element->replaceHandles(isolationMap);

	for (XmlAttribute* attribute = element->getFirstAttribute(); attribute != NULL; attribute = element->getNextAttribute(attribute))
	{
		attribute->replaceHandles(isolationMap);
	}

	for (XmlElement* child = element->firstChild(); child != NULL; child = element->nextChild(child))
	{
		isolate(child, isolationMap);
	}
}

bool ArchiveBinder::resolveIDREF(IDREFBinding binding)
{
	std::string s;
	binding.valueIDREF->getValue(s);

	std::map<std::string, RBX::InstanceHandle>::iterator iter = idMap.find(s);

	if (iter != idMap.end()) {
		const RBX::InstanceHandle& value = iter->second;

		binding.idref->assignIDREF(binding.propertyOwner, value);

		return true;
	}

	binding.idref->assignIDREF(binding.propertyOwner, RBX::InstanceHandle(NULL));

	return false;
}

bool ArchiveBinder::resolveRefs()
{
	size_t resolvedCount = std::count_if(
		idrefBindings.begin(),
		idrefBindings.end(),
		std::bind1st(std::mem_fun(&ArchiveBinder::resolveIDREF), this)
	);

	return MergeBinder::resolveRefs() && resolvedCount == idrefBindings.size();
}

bool ArchiveBinder::processID(const XmlNameValuePair* valueID, RBX::Instance* source)
{
	if (!MergeBinder::processID(valueID, source)) {
		std::string s;
		valueID->getValue(s);

		idMap[s].linkTo(RBX::shared_from(source));
	}

	return true;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,RBX::InstanceHandle,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RBX::InstanceHandle> >,0> >;
template class std::_Vector_const_iterator<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::_Vector_iterator<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::allocator<RBX::MergeBinder::IDREFItem>;
template class std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RBX::InstanceHandle> >;
template class std::deque<XmlElement *,std::allocator<XmlElement *> >;
template class std::vector<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;

bool ArchiveBinder::processIDREF(const XmlNameValuePair* valueIDREF, RBX::Reflection::DescribedBase* propertyOwner, const RBX::IIDREF* idref)
{
	if (!MergeBinder::processIDREF(valueIDREF, propertyOwner, idref))
	{
		IDREFBinding binding = {valueIDREF, propertyOwner, idref};
		idrefBindings.push_back(binding);
	}

	return true;
}

// 2008-06 native rows of the reflection-metadata unit inside the application range 00440000..00444000 (inactive).
// Verified by tests/record_native_app_unit440.py. Every header is read-only here: reflection/Metadata.h (Reflection
// 0x134 with the Classes child at +0x130), v8tree/Instance.h (findFirstChildOfType, findFirstChildByName 00557950)
// and reflection/reflection.h (MemberDescriptor: name +4, owner +0xc).
//
// The original unit runs 00442f90..0044521f: askAddChild bodies, the FactoryProduct<Reflection> constructor and
// destructor, Classes::lookup 00443140, Reflection::lookup 00443210, the reflection descriptor instances of the
// metadata properties, findFirstChildOfType<C> 004436e0 / 00443780 / 00443820 / 004438c0 and the member lookups
// 00443ab0 / 00443b00 / 00443b50, then the MergeBinder rows and Reflection::load / singleton.
//
// This file adds what the committed Metadata*.cpp sources do not define:
//   * the member lookups Reflection::lookup(const PropertyDescriptor& / FunctionDescriptor& / SignalDescriptor&),
//     which reflection/Metadata.h declares: the owner class (descriptor.owner.name, +0xc then +4) is looked up in the
//     Classes child (+0x130), then its Properties / Functions / Events child (findFirstChildOfType), then the member
//     by its own name (+4). Each body is 73 bytes and ends in a tail call;
//   * the explicit instantiations of Instance::findFirstChildOfType<Classes / Properties / Functions / Events>, which
//     the original emits in this unit (the RTTI each one dynamic_casts to names the class).
#include "reflection/Metadata.h"
#include "reflection/reflection.h"

namespace RBX { namespace Metadata {

// The class lookup is Reflection::lookup(owner, false) 00443210 with Classes::lookup 00443140 inlined (the recorder
// compiles this file after the committed MetadataClassesLookup.cpp / MetadataReflectionLookup.cpp in one generated
// unit, as in the original): the classes == NULL branch materializes NULL before the shared test (xor eax, eax;
// test eax, eax), which a direct `classes ? classes->findFirstChildByName(...) : NULL` does not reproduce.
RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::PropertyDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Properties* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Properties>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::FunctionDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Functions* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Functions>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

RBX::Reflection::Metadata::Member* Reflection::lookup(const RBX::Reflection::SignalDescriptor& descriptor) const
{
    if (RBX::Reflection::Metadata::Class* item = lookup(descriptor.owner, false))
        if (RBX::Reflection::Metadata::Events* members = item->findFirstChildOfType<RBX::Reflection::Metadata::Events>())
            return static_cast<RBX::Reflection::Metadata::Member*>(members->findFirstChildByName(descriptor.name.toString()));
    return NULL;
}

}} // namespace RBX::Metadata

template RBX::Reflection::Metadata::Classes* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Classes>() const;
template RBX::Reflection::Metadata::Properties* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Properties>() const;
template RBX::Reflection::Metadata::Functions* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Functions>() const;
template RBX::Reflection::Metadata::Events* RBX::Instance::findFirstChildOfType<RBX::Reflection::Metadata::Events>() const;

// Startup descriptor initialization body at 004448f0.
#include "v8tree/Instance.h"

// 004448f0: the first call 00444550 is Described<RBX::Metadata::Reflection, ..., sReflection>::classDescriptor() (registry
// name; it passes Instance::classDescriptor 0040ad80 as the base), not Instance::classDescriptor itself.
void nativeInitializeTypes()
{
	RBX::Metadata::Reflection::classDescriptor();
	RBX::Reflection::Metadata::Classes::classDescriptor();
	RBX::Reflection::Metadata::Functions::classDescriptor();
	RBX::Reflection::Metadata::Member::classDescriptor();
	RBX::Reflection::Metadata::Properties::classDescriptor();
	RBX::Reflection::Metadata::Events::classDescriptor();
}
