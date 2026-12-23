// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlElement.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "v8xml/XmlSerializer.h"
#include <G3D/Log.h>
#include "v8tree/Instance.h"
#include "reflection/Metadata.h"

void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap); // 00591d30

// 00592780. Callees: XmlElement::findAttribute(name_referent) 0057c2b0, XmlNameValuePair::getValue(InstanceHandle&)
// 0057c6e0, InstanceHandle::getTarget 004915b0, map<Instance*,InstanceHandle>::operator[] 00592610 (COMDAT twin),
// shared_ptr count assignment 004025b0. The RBXASSERTs compile out in release.
// BLOCKER (core util/Handle.h, header owner): it declares `~InstanceHandle(void);` out of line (INFERRED header-gap
// row), while the client inlines the shared_ptr release of h and drops the dtor of the null temporary. With that one
// line removed in a scratch copy of util/Handle.h this body is EXACT.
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

#ifdef NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED
#include "util/NativeContentProvider.h"
#include "v8datamodel/DataModel.h"
#endif
#ifndef NATIVE_CONTENTPROVIDER_READCONTENT_DECLARED
#endif

// 00593500 ?load@SerializerV2@@SAXPAVXmlElement@@PAVDataModel@RBX@@@Z (static, registry identity-closure; callers
// CRobloxDoc::handle_455580 at 00455744 and loadXML 00593570 at 00593690; both are call sites, not functions).
// Same ArchiveBinder object: ArchiveBinder() 00592940, the data model's Instance::readChildren 0055b6a0 (public in v8tree/Instance.h), resolveRefs 00592720 called directly,
void SerializerV2::load(XmlElement* root, RBX::DataModel* dataModel)
{
	ArchiveBinder binder;
	dataModel->readChildren(root, binder);
	binder.resolveRefs();
}

#ifdef NATIVE_INSTANCE_READ_DECLARED
// 00593250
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
// 00593730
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

bool ArchiveBinder::processIDREF(const XmlNameValuePair* valueIDREF, RBX::Reflection::DescribedBase* propertyOwner, const RBX::IIDREF* idref)
{
	if (!MergeBinder::processIDREF(valueIDREF, propertyOwner, idref))
	{
		IDREFBinding binding = {valueIDREF, propertyOwner, idref};
		idrefBindings.push_back(binding);
	}

	return true;
}

// Startup descriptor initialization body at 004448f0.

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

// std::map<std::string, RBX::InstanceHandle> members of the ArchiveBinder::idMap instantiation (v8xml ArchiveBinder,
// 00591e60..00592fd0; caller ArchiveBinder::processID 005930c0 uses operator[]). Identity: registry decorated names.
//   00591e60 _Tree::erase(const_iterator) (724 B)   00592140 _Tree::_Erase (61 B, calls ~pair 00496740 out of line)
//   00592fd0 map::operator[] (233 B)
// BLOCKED by core util/Handle.h: it declares `~InstanceHandle(void);` out of line (INFERRED header-gap row), while the
// client inlines the shared_ptr release (lock xadd -1, vtable +4/+8) inside ~pair 00496740 and ~InstanceHandle
// COMDAT 00600660. Measured with a scratch Handle.h without that line: 00591e60, 00592140, 00592fd0 EXACT, plus
// ~pair 00496740, ~InstanceHandle 00600660 and EH funclets 007c6b40 / 007c6b49 / 007d1d30 / 007d1d38 / 007d1d40.
// With the current header all three are non-exact (control run). Drop the guard once the util/Handle.h owner
// removes the out-of-line ~InstanceHandle declaration.
// Not instantiated here: ~_Tree 005928c0 is byte-identical in 112 B, but the registry size 117 swallows the 5-byte
// ~map tail-jump thunk at 00592930 and the 112-B body is a COMDAT twin of 004146d0 / 004247c0 / ... (registry).

template class std::_Tree<std::_Tmap_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,RBX::InstanceHandle,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RBX::InstanceHandle> >,0> >;
template class std::_Vector_const_iterator<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::_Vector_iterator<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;
template class std::allocator<RBX::MergeBinder::IDREFItem>;
template class std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const ,RBX::InstanceHandle> >;
template class std::deque<XmlElement *,std::allocator<XmlElement *> >;
template class std::vector<RBX::MergeBinder::IDREFItem,std::allocator<RBX::MergeBinder::IDREFItem> >;

XmlElement* SerializerV2::newRootElement() {
	static const RBX::Name& tag_xmlnsxmime = RBX::Name::declare("xmlns:xmime", -1);
	XmlElement* root = new XmlElement(tag_roblox);
	root->addAttribute(tag_xmlnsxmime, "http://www.w3.org/2005/05/xmlmime");
	root->addAttribute(tag_xmlnsxsi, "http://www.w3.org/2001/XMLSchema-instance");
	root->addAttribute(tag_xsinoNamespaceSchemaLocation, "http://www.roblox.com/roblox.xsd");
	root->addAttribute(tag_version, 4);
	root->pushBackChild(new XmlElement(tag_External, &value_IDREF_null));
	root->pushBackChild(new XmlElement(tag_External, &value_IDREF_nil));
	return root;
}

void SerializerV2::loadXML(std::istream& stream, RBX::DataModel* dataModel)
{
	TextXmlParser machine(stream.rdbuf());
	std::auto_ptr<XmlElement> root = machine.parse();

	if (root->getTag() == tag_roblox)
	{
		XmlAttribute* version = root->findAttribute(tag_version);
		if (!version->getValue(schemaVersionLoading))
			throw std::runtime_error("SerializerV2::loadXML no version number");

		if (schemaVersionLoading < 4)
			throw std::runtime_error("SerializerV2::loadXML schemaVersionLoading<4");

		load(root.get(), dataModel);
		dataModel->setDirty(false);
	}
	else
	{
		schemaVersionLoading = 1;
		throw std::runtime_error("SerializerV2::loadXML ill-formed XML. No Roblox tag");
	}
}
