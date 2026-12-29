// XmlSerializer.cpp
// Text XML reader and writer used for model and place files.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8xml/XmlSerializer.h"
#include "util/base64.hpp"
// parse calls registerImageContent/MD5Hasher::convertToLegacyHash, serializeNode calls getContent
#include "util/ContentProvider.h"
#include "util/ImageContent.h"

static bool whitespaces[256] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};

XmlParser::XmlParser(std::streambuf* buffer) : buffer(buffer) {}

void TextXmlParser::skipWhitespace()
{
	while (whitespaces[(char)buffer->sgetc()])
		buffer->sbumpc();
}

// Reads the next complete tag from the stream.
std::string TextXmlParser::readTag()
{
	skipWhitespace();

	if ((char)buffer->sbumpc() != '<')
		throw std::runtime_error("tag expected");

	std::string tag;
	tag += '<';

	char lastChar;
	do
	{
		lastChar = buffer->sbumpc();
		tag += lastChar;
	} while (lastChar != '>');

	return tag;
}

// Reads the first tag, skipping a byte order mark.
std::string TextXmlParser::readFirstTag()
{
	skipWhitespace();

	int count = 0;
	char c;
	do
	{
		if (count++ > 4)
		{
			std::string message = "tag expected after Byte-Order-Mark";
			throw std::runtime_error(message);
		}
		c = buffer->sbumpc();
		if (buffer->sgetc() == -1)
			throw std::runtime_error("Expected '<' but got EOF in Xml stream");
	} while (c != '<');

	std::string tag;
	tag += '<';

	do
	{
		c = buffer->sbumpc();
		if (buffer->sgetc() == -1)
			throw std::runtime_error("Expected '>' but got EOF in Xml stream");
		tag += c;
	} while (c != '>');

	return tag;
}

// Expands XML entities in a string.
std::string decodeString(std::string source)
{
	std::string result;

	size_t i = 0;
	while (i < source.size())
	{
		char c = source[i++];
		if (c == '&')
		{
			std::string entity;
			while (i < source.size())
			{
				c = source[i++];
				if (c == ';')
					break;
				entity += c;
			}

			if (entity == "lt")
				result += '<';
			else if (entity == "gt")
				result += '>';
			else if (entity == "amp")
				result += '&';
			else if (entity == "quot")
				result += '"';
			else if (entity == "apos")
				result += '\'';
			else if (entity == "nbsp")
				result += ' ';
			else if (entity.c_str()[0] == '#')
			{
				if (entity.size() < 2)
					throw std::runtime_error("bad XML. No character code following #");
				if (entity[1] == 'x')
					throw std::runtime_error("Unable to parse hexidecimal character code");
				result += (char)atoi(entity.substr(1).c_str());
			}
			else
			{
				result += "&" + entity + ";";
			}
		}
		else
		{
			result += c;
		}
	}

	return result;
}

// Reads text up to the next tag, optionally decoding entities.
std::string TextXmlParser::readText(bool decode)
{
	skipWhitespace();

	std::string text;
	while ((char)buffer->sgetc() != '<')
		text += buffer->sbumpc();

	if (decode)
		return decodeString(text);

	return text;
}

// Extracts the tag name from a tag's contents and advances the index past it.
std::string TextXmlParser::removeTag(const std::string& contents, int& index)
{
	size_t i = 0;
	while (whitespaces[contents[i]] && i < contents.size())
		i++;

	size_t j = i;
	while (!whitespaces[contents[j]] && j < contents.size())
		j++;

	std::string contentsNoTag = contents.substr(i, j - i);
	index = (int)j + 1;

	return contentsNoTag;
}

// Returns the next attribute token, keeping quoted spaces together.
std::string TextXmlParser::findNextToken(const std::string& contents, int& index)
{
	size_t i;
	for (i = index; i < contents.size(); i++)
	{
		if (!whitespaces[contents[i]])
			break;
	}

	bool inQuotes = false;
	size_t j = i;

	for (; j < contents.size(); j++)
	{
		if (contents[j] == '"')
		{
			inQuotes = !inQuotes;
		}
		else if (!inQuotes && whitespaces[contents[j]])
		{
			break;
		}
	}

	if (j != i)
	{
		std::string answer = contents.substr(i, j - i);
		index = (int)j + 1;
		return answer;
	}

	index = (int)contents.size();
	return "";
}

// Creates an element from a tag and attaches its attributes.
XmlElement* TextXmlParser::parseAttributes(const std::string& currentTag)
{
	std::string tagGuts = currentTag.substr(1, currentTag.size() - 2);

	int index = 0;
	std::string tagName = removeTag(tagGuts, index);

	XmlElement* element = new XmlElement(RBX::Name::lookup(tagName));

	std::string attribute = findNextToken(tagGuts, index);
	while (attribute.size() > 0)
	{
		size_t equalsSignIndex = attribute.find("=", 0, 1);
		std::string attributeName = attribute.substr(0, equalsSignIndex);

		size_t startQuoteMarkIndex = attribute.find('\"');
		size_t endQuoteMarkIndex = attribute.rfind('\"');
		std::string text =
		    decodeString(attribute.substr(startQuoteMarkIndex + 1, endQuoteMarkIndex - startQuoteMarkIndex - 1));

		element->addAttribute(RBX::Name::lookup(attributeName), text);

		attribute = findNextToken(tagGuts, index);
	}

	return element;
}

// Returns true if the string is a closing tag.
bool isCloseTag(const std::string& test)
{
	if (test.size() >= 2)
		return test.substr(0, 2) == "</";

	return false;
}

// Returns true if the tag closes itself.
bool endsWithClose(const std::string& test)
{
	if (test.size() >= 2)
		return test.substr(test.size() - 2, 2) == "/>";

	return false;
}

std::auto_ptr<XmlElement> TextXmlParser::parse()
{
	if (buffer->sgetc() == -1)
		throw std::runtime_error("TextXmlParser::parse empty file");

	bool firstTag = true;
	while (true)
	{
		std::string currentTag;
		if (firstTag)
		{
			firstTag = false;
			currentTag = readFirstTag();
			if (currentTag.substr(0, 2) == "<?")
				continue;
		}
		else
		{
			currentTag = readTag();
		}

		XmlElement* currentElement = elements.empty() ? NULL : elements.top();
		if (isCloseTag(currentTag))
		{
			if (!currentElement)
				throw std::runtime_error(
				    G3D::format("TextXmlParser::parse - Got close tag %s without open tag.", currentTag.c_str()));

			elements.pop();
			if (elements.empty())
				return std::auto_ptr<XmlElement>(currentElement);
		}
		else
		{
			XmlElement* newElement = parseAttributes(currentTag);
			elements.push(newElement);

			if (newElement->getTag() == RBX::Reflection::Type::singleton<RBX::ContentId>().tag)
			{
				bool isXsiNil;
				const XmlAttribute* xsiNilAttribute = newElement->findAttribute(name_xsinil);
				if (!xsiNilAttribute || !xsiNilAttribute->getValue(isXsiNil) || !isXsiNil)
				{
					if (readText(false) != "")
					{
					}
					else
					{
						const RBX::Name* mimeType;
						const XmlAttribute* mimeTypeAttribute = newElement->findAttribute(tag_mimeType);
						if (mimeTypeAttribute)
							mimeTypeAttribute->getValue(mimeType);
						else
							mimeType = &RBX::Name::getNullName();

						std::string contentChild = readTag();
						std::string tagName = contentChild.substr(1, contentChild.size() - 2);

						if (tagName.substr(0, 6) == "binary")
						{
							std::stringbuf encoded(readText(false), std::ios_base::in);
							std::istreambuf_iterator<char> from(&encoded);
							std::istreambuf_iterator<char> to;
							std::stringstream decoded;
							std::ostreambuf_iterator<char> out(decoded.rdbuf());
							int ioStatus = 0;
							base64<char> decoder;
							decoder.get(from, to, out, ioStatus);

							decoded.flush();

							RBX::ContentId contentId = RBX::registerImageContent(decoded, *mimeType);
							std::string oldHash = RBX::MD5Hasher::convertToLegacyHash(contentId.toString());
							entities[oldHash] = contentId.toString();
							newElement->setValue(contentId);
						}
						else if (tag_hash == tagName)
						{
							std::string name = readText(false);
							if (entities.find(name) != entities.end())
								name = entities[name];
							newElement->setValue(RBX::ContentId(name.c_str(), *mimeType));
						}
						else if (tagName.substr(0, 3) == "url")
						{
							newElement->setValue(RBX::ContentId(readText(true).c_str(), *mimeType));
						}
						else if (tag_null == tagName)
						{
							newElement->setValue(RBX::ContentId());
						}
						else
						{
							throw std::runtime_error(
							    G3D::format("TextXmlParser::parse - Unknown tag '%s'.", tagName.substr(0, 32).c_str()));
						}

						std::string closingTag = readTag();
						if (!isCloseTag(closingTag))
							throw std::runtime_error(G3D::format("TextXmlParser::parse - '%s' should be a closing tag",
							    closingTag.substr(0, 32).c_str()));
					}
				}
			}
			else
			{
				newElement->setValue(readText(true));
			}

			if (currentElement)
				currentElement->pushBackChild(newElement);

			if (endsWithClose(currentTag))
				elements.pop();
		}
	}
}

void TextXmlWriter::encodedWrite(std::ostream& stream, const std::string& text)
{
	encodedWrite(stream, text.c_str());
}

// Writes an indented opening tag with its attributes.
void TextXmlWriter::writeOpenTag(const XmlElement* element, int depth, const XmlAttribute* extraAttribute)
{
	for (int i = 0; i < depth; i++)
		stream << '\t';

	stream << '<' << element->getTag().name;

	for (const XmlAttribute* attribute = element->getFirstAttribute(); attribute != NULL;
	    attribute = attribute->nextSibling())
	{
		stream << ' ' << attribute->getTag().name << "=\"";
		encodedWrite(stream, attribute->toString(this));
		stream << '\"';
	}

	if (extraAttribute)
	{
		stream << ' ' << extraAttribute->getTag().name << "=\"";
		encodedWrite(stream, extraAttribute->toString(this));
		stream << '\"';
	}

	stream << '>';
}

// Writes an indented closing tag.
void TextXmlWriter::writeCloseTag(const XmlElement* element, int depth)
{
	for (int i = 0; i < depth; i++)
		stream << '\t';

	stream << "</" << element->getTag().name << '>';
}

// Writes one element's tags and value, with a special form for content ids.
void TextXmlWriter::serializeNode(const XmlElement* xmlNode, int depth)
{
	if (xmlNode->isValueType<RBX::ContentId>())
	{
		writeOpenTag(xmlNode, depth, NULL);

		RBX::ContentId contentId;
		xmlNode->getValue(contentId);
		if (contentId.isNull())
		{
			stream << "<null></null>";
		}
		else
		{
			stream << "<hash>";
			stream << xmlNode->toString(this);
			stream << "</hash>";
		}
	}
	else
	{
		writeOpenTag(xmlNode, depth, NULL);
		encodedWrite(stream, xmlNode->toString(this));
	}
}

void TextXmlWriter::serialize(const XmlElement* xmlNode)
{
	serialize(xmlNode, 0);
}

// Writes an element and all its children recursively.
void TextXmlWriter::serialize(const XmlElement* xmlNode, int depth)
{
	if (xmlNode)
	{
		serializeNode(xmlNode, depth);
		const XmlElement* child = xmlNode->firstChild();
		if (child)
		{
			for (; child != NULL; child = child->nextSibling())
			{
				stream << '\n';
				serialize(child, depth + 1);
			}
			stream << '\n';
			writeCloseTag(xmlNode, depth);
		}
		else
		{
			writeCloseTag(xmlNode, 0);
		}
	}
}

// Writes text with XML special and non-printable characters escaped.
void TextXmlWriter::encodedWrite(std::ostream& stream, const char* text)
{
	size_t len = strlen(text);
	for (size_t i = 0; i != len; ++i)
	{
		unsigned char c = *text++;
		if (c == '<')
		{
			stream << "&lt;";
		}
		else if (c == '>')
		{
			stream << "&gt;";
		}
		else if (c == '&')
		{
			stream << "&amp;";
		}
		else if (c == '"')
		{
			stream << "&quot;";
		}
		else if (c == '\'')
		{
			stream << "&apos;";
		}
		else if ((c < ' ' && c != '\t' && c != '\n' && c != '\r') || c > '~')
		{
			char buffer[8];
			sprintf(buffer, "&#%d;", c);
			stream << buffer;
		}
		else
		{
			stream << c;
		}
	}
}

// Writes a node, embedding the file data of content ids inline.
void TextXmlWriterWithEmbeddedContent::serializeNode(const XmlElement* xmlNode, int depth)
{
	if (xmlNode->isValueType<RBX::ContentId>())
	{
		RBX::ContentId contentId;
		xmlNode->getValue(contentId);

		if (contentId.mimeType() == RBX::Name::getNullName())
		{
			writeOpenTag(xmlNode, depth, NULL);
		}
		else
		{
			XmlAttribute mimeTypeAttribute(tag_mimeType, contentId.mimeType().c_str());
			writeOpenTag(xmlNode, depth, &mimeTypeAttribute);
		}

		if (!xmlNode->findAttribute(name_xsinil))
		{
			if (contentId.isNull())
			{
				stream << "<null></null>";
			}
			else
			{
				if (contentId.isAsset() || contentId.isHttp())
				{
					stream << "<url>";
					TextXmlWriter::encodedWrite(stream, contentId.c_str());
					stream << "</url>";
				}
				else if (embeddedContent.find(contentId) == embeddedContent.end())
				{
					embeddedContent.insert(contentId);

					std::auto_ptr<std::istream> contentStream;

					try
					{
						contentStream = contentProvider->getContent(contentId);
					}
					catch (std::exception&)
					{
						goto hash;
					}

					if (contentId.mimeType() == RBX::Name::getNullName())
					{
						stream << "<binary>";
					}
					else
					{
						stream << "<binary xmime:contentType=\"" << contentId.mimeType().c_str() << "\">";
					}

					std::istreambuf_iterator<char> _From(contentStream->rdbuf());
					std::istreambuf_iterator<char> _To;
					std::ostreambuf_iterator<char> _Out(stream.rdbuf());
					int _State;

					base64<char> encoder;
					encoder.put(_From, _To, _Out, _State, base64<>::crlf());

					stream << "</binary>";
				}
				else
				{
				hash:
					embeddedContent.insert(contentId);

					stream << "<hash>";
					stream << xmlNode->toString(this);
					stream << "</hash>";
				}
			}
		}
	}
	else
	{
		TextXmlWriter::serializeNode(xmlNode, depth);
	}
}

#include "v8xml/SerializerV2.h"
#include <G3D/Log.h>
#include "reflection/Metadata.h"
#include "v8datamodel/DataModel.h"
#include "v8tree/ServiceFind.h"

void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap);

// Maps every referenced instance in the XML subtree to an empty handle.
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

void SerializerV2::isolateHandles(XmlElement* root)
{
	std::map<RBX::Instance*, RBX::InstanceHandle> isolationMap;

	buildIsolationMap(root, isolationMap);
	isolate(root, isolationMap);
}

// Reads the XML children into the data model and resolves references.
void SerializerV2::load(XmlElement* root, RBX::DataModel* dataModel)
{
	ArchiveBinder binder;
	dataModel->readChildren(root, binder);
	binder.resolveRefs();
}

// Creates instances from a supported roblox XML document and resolves their references.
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
					boost::shared_ptr<RBX::Instance> instance =
					    RBX::AbstractFactoryProduct<RBX::Instance>::create(*className);
					if (instance)
					{
						instance->read(itemElement, binder);
						instances.push_back(instance);
					}
					else
					{
						RBX::StandardOut::singleton()->print(RBX::MESSAGE_WARNING,
						    "Unknown object class \"%s\" while reading XML", className ? className->c_str() : "");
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

// Loads a place from a stream, detecting binary or XML format from the header.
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

// Replaces instance handles throughout the XML subtree using the map.
void isolate(XmlElement* element, const std::map<RBX::Instance*, RBX::InstanceHandle>& isolationMap)
{
	element->replaceHandles(isolationMap);

	for (XmlAttribute* attribute = element->getFirstAttribute(); attribute != NULL;
	    attribute = element->getNextAttribute(attribute))
	{
		attribute->replaceHandles(isolationMap);
	}

	for (XmlElement* child = element->firstChild(); child != NULL; child = element->nextChild(child))
	{
		isolate(child, isolationMap);
	}
}

// Assigns one saved reference if its target id has been seen.
bool ArchiveBinder::resolveIDREF(IDREFBinding binding)
{
	std::string s;
	binding.valueIDREF->getValue(s);

	std::map<std::string, RBX::InstanceHandle>::iterator iter = idMap.find(s);

	if (iter != idMap.end())
	{
		const RBX::InstanceHandle& value = iter->second;

		binding.idref->assignIDREF(binding.propertyOwner, value);

		return true;
	}

	binding.idref->assignIDREF(binding.propertyOwner, RBX::InstanceHandle(NULL));

	return false;
}

// Resolves all deferred references and reports whether all succeeded.
bool ArchiveBinder::resolveRefs()
{
	size_t resolvedCount = std::count_if(
	    idrefBindings.begin(), idrefBindings.end(), std::bind1st(std::mem_fun(&ArchiveBinder::resolveIDREF), this));

	return MergeBinder::resolveRefs() && resolvedCount == idrefBindings.size();
}

// Records which instance owns a saved id.
bool ArchiveBinder::processID(const XmlNameValuePair* valueID, RBX::Instance* source)
{
	if (!MergeBinder::processID(valueID, source))
	{
		std::string s;
		valueID->getValue(s);

		idMap[s].linkTo(RBX::shared_from(source));
	}

	return true;
}

// Defers a reference that cannot be resolved yet.
bool ArchiveBinder::processIDREF(
    const XmlNameValuePair* valueIDREF, RBX::Reflection::DescribedBase* propertyOwner, const RBX::IIDREF* idref)
{
	if (!MergeBinder::processIDREF(valueIDREF, propertyOwner, idref))
	{
		IDREFBinding binding = {valueIDREF, propertyOwner, idref};
		idrefBindings.push_back(binding);
	}

	return true;
}

void registerMetadataClasses()
{
	RBX::Metadata::Reflection::classDescriptor();
	RBX::Reflection::Metadata::Classes::classDescriptor();
	RBX::Reflection::Metadata::Functions::classDescriptor();
	RBX::Reflection::Metadata::Member::classDescriptor();
	RBX::Reflection::Metadata::Properties::classDescriptor();
	RBX::Reflection::Metadata::Events::classDescriptor();
}

// std::map<std::string, RBX::InstanceHandle> members of ArchiveBinder::idMap.

// Builds the empty roblox root element with schema attributes.
XmlElement* SerializerV2::newRootElement()
{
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

// Parses a roblox XML stream, checks the version and loads it into the data model.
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
