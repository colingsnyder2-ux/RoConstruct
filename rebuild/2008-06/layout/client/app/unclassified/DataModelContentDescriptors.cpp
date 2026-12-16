// =============================================================================
// DataModelContentDescriptors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/DataModelContentDescriptors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/DataModel.h"
#include "v8datamodel/Workspace.h"
#include "util/ContentProvider.h"
#include "util/standardout.h"
#include "metadata-load/v8xml/SerializerV2.h"
#include "util/Http.h"
#include "reflection/reflection.h"
#include <G3D/System.h>
#include <sstream>

namespace RBX
{
	void DataModel::loadContent(ContentId contentId)
	{
		G3D::RealTime start = G3D::System::time();
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);
		G3D::RealTime loaded = G3D::System::time();
		StandardOut::singleton()->print(MESSAGE_INFO, "DataModel Loading %s", contentId.c_str());
		SerializerV2 serializer;
		serializer.load(*stream, this);
		G3D::RealTime parsed = G3D::System::time();
		workspace->joinAllHack();
		G3D::RealTime joined = G3D::System::time();
		workspace->unknown0x410 = loaded - start;   // INFERRED: donor exeLoadTime (+0x410)
		workspace->unknown0x418 = parsed - loaded;   // INFERRED: donor exeParseTime (+0x418)
		workspace->unknown0x420 = joined - parsed;   // INFERRED: donor exeJoinTime (+0x420)
	}

	boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > > DataModel::get(ContentId contentId)
	{
		std::auto_ptr<std::istream> stream = ServiceProvider::create<ContentProvider>(this)->getContent(contentId);
		TextXmlParser machine(stream->rdbuf());
		std::auto_ptr<XmlElement> root = machine.parse();
		boost::shared_ptr<std::vector<boost::shared_ptr<Instance> > > result(new std::vector<boost::shared_ptr<Instance> >);
		SerializerV2 serializer;
		serializer.loadInstances(root.get(), *result);
		return result;
	}

	void DataModel::save(ContentId contentId)
	{
		std::stringstream stream;
		{
			boost::scoped_ptr<XmlElement> root(SerializerV2::newRootElement());
			writeChildren(root.get());
			TextXmlWriterWithEmbeddedContent machine(this ? getContentProvider() : 0, stream);
			machine.serialize(root.get());
			stream.flush();
		}
		std::string response;
		Http(contentId.toString()).post(stream, true, response);
	}

	static Reflection::BoundFuncDesc<DataModel, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1> func_get(&DataModel::get, "get", "url", Reflection::FunctionDescriptor::AnyCaller);   // 007f3470
	static Reflection::BoundFuncDesc<DataModel, boost::shared_ptr<const std::vector<boost::shared_ptr<Instance> > >(ContentId), 1> func_GetObjects(&DataModel::get, "GetObjects", "url", Reflection::FunctionDescriptor::AnyCaller);   // 007f34a0
	static Reflection::BoundFuncDesc<DataModel, void(ContentId), 1> func_Load(&DataModel::loadContent, "Load", "url", Reflection::FunctionDescriptor::AnyCaller);   // 007f34d0
	static Reflection::BoundFuncDesc<DataModel, void(ContentId), 1> func_Save(&DataModel::save, "Save", "url", static_cast<Reflection::FunctionDescriptor::Security>(4));   // 007f3500
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> func_HttpGet(&DataModel::httpGet, "HttpGet", "url", "synchronous", false, static_cast<Reflection::FunctionDescriptor::Security>(4));   // 007f3530
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_ClearContent(&DataModel::clearContents, "ClearContent", Reflection::FunctionDescriptor::AnyCaller);   // 007f35b0
	static Reflection::BoundFuncDesc<DataModel, void(std::string), 1> func_SetMessage(&DataModel::setUiMessage, "SetMessage", "message", Reflection::FunctionDescriptor::AnyCaller);   // 007f3610
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_ClearMessage(&DataModel::clearUiMessage, "ClearMessage", Reflection::FunctionDescriptor::AnyCaller);   // 007f3640
	static Reflection::BoundFuncDesc<DataModel, void(), 0> func_SetMessageBrickCount(&DataModel::setUiMessageBrickCount, "SetMessageBrickCount", Reflection::FunctionDescriptor::AnyCaller);   // 007f3670
}
