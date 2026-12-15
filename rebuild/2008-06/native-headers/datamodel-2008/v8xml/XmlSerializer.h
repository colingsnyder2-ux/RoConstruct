#pragma once
#include <boost/noncopyable.hpp>
#include <iostream>
#include <memory>
#include <stack>
#include <vector>
#include <set>
#include <map>
#include "v8xml/XmlElement.h"

class XmlParser : public boost::noncopyable
{
protected:
	std::streambuf* buffer;
	std::stack<XmlElement*> elements;

protected:
	XmlParser(std::streambuf* buffer);

public:
	virtual std::auto_ptr<XmlElement> parse() = 0;
};

class TextXmlParser : public XmlParser
{
private:
	// 00415350/004147c0 construct and destroy this map at +0x28.
	std::map<std::string, std::string> entities;
public:
	__declspec(noinline) TextXmlParser(std::streambuf* buffer)
		: XmlParser(buffer)
	{
	}
public:
	virtual std::auto_ptr<XmlElement> parse();

private:
	void skipWhitespace();
	std::string readTag();
	std::string readFirstTag();
	std::string readText(bool);
	std::string removeTag(const std::string&, int&);
	std::string findNextToken(const std::string&, int&);
	std::string findText(const std::string&);
	XmlElement* parseAttributes(const std::string&);
};

class BinaryXmlParser : public XmlParser
{
public:
	BinaryXmlParser(std::streambuf*);

public:
	virtual std::auto_ptr<XmlElement> parse();
};

class __declspec(novtable) XmlWriter : public boost::noncopyable
{
protected:
	std::map<RBX::InstanceHandle, int> handles;
	std::ostream& stream;

protected:
	XmlWriter(std::ostream& stream);

public:
	virtual void serialize(const XmlElement*) = 0;
	int getHandleIndex(RBX::InstanceHandle h);
};

class TextXmlWriter : public XmlWriter
{
public:
	TextXmlWriter(std::ostream& stream)
		: XmlWriter(stream)
	{
	}

protected:
	void serialize(const XmlElement*, int);
public:
	virtual void serialize(const XmlElement*);
protected:
	void writeOpenTag(const XmlElement*, int, const XmlAttribute*);
	void writeCloseTag(const XmlElement*, int);
	void writeText(const std::string&, bool);
	void writeText(const char*, bool);
	virtual void serializeNode(const XmlElement*, int);

public:
	static void encodedWrite(std::ostream&, const std::string&);
	static void encodedWrite(std::ostream&, const char*);
};

namespace RBX { class ContentProvider; }

class TextXmlWriterWithEmbeddedContent : public TextXmlWriter
{
private:
	std::set<RBX::ContentId> embeddedContent;
	RBX::ContentProvider* contentProvider;

public:
	__declspec(noinline) TextXmlWriterWithEmbeddedContent(RBX::ContentProvider* provider, std::ostream& stream)
			: TextXmlWriter(stream), contentProvider(provider)
	{
	}

	// INFERRED: 00579c10 destroys this object inline (~set<ContentId> 0x46b070 then
	// ~map<InstanceHandle,int> 0x4146d0), so the 2008-06 declaration had an implicit dtor.

protected:
	virtual void serializeNode(const XmlElement*, int);
};

class BinaryXmlWriter : public XmlWriter
{
public:
	BinaryXmlWriter(std::ostream&);

private:
	void serialize(const std::vector<RBX::InstanceHandle>*);
	void serialize(RBX::InstanceHandle);
	void serialize(const RBX::Name&);
	void serialize(const RBX::Name*);
	void serialize(bool);
	void serialize(float);
	void serialize(unsigned);
	void serialize(int);
	void serialize(RBX::ContentId);
	void serialize(const std::string&);
public:
	virtual void serialize(const XmlElement*);
private:
	void serializeAttribute(const XmlAttribute*);
	void serializeNameValuePair(const XmlNameValuePair*);
};
