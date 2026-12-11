// =============================================================================
// Script.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/script/Script.cpp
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

#include "util/NativeContentProvider.h"   // the 2008 service class (the 2007 util/ContentProvider.h singleton was 0x88 B)   // first: later headers include the 2007 file
#include "script/Script.h"
#include "script/ScriptContext.h"
#include "v8tree/Service.h"
#include "boost/thread/once.hpp"

namespace RBX
{
	char sScript[] = "Script";             // doDeclare / getClassName 00586310
	char sLocalScript[] = "LocalScript";   // getClassName 005863c0

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }
	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}
	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}
	// DescribedCreatable(Arg0Type) is defined inline in reflection/reflection.h.
}

using namespace RBX;

const Reflection::PropDescriptor<Script, std::string> Script::prop_EmbeddedSourceCode(
	"Source",
	"Data",
	&Script::getEmbeddedCode,
	&Script::setEmbeddedCode,
	Reflection::PropertyDescriptor::LEGACY);
const Reflection::PropDescriptor<Script, ContentId> Script::prop_SourceCodeId(
	"LinkedSource",
	"Data",
	&Script::getScriptId,
	&Script::setScriptId,
	Reflection::PropertyDescriptor::LEGACY);
Reflection::BoundProp<bool, true> Script::prop_Disabled(
	"Disabled",
	"Behavior",
	&Script::disabled,
	Reflection::PropertyDescriptor::STANDARD);

static boost::shared_ptr<const std::string> helloWorld;
static boost::once_flag flagInitScriptCpp = BOOST_ONCE_INIT;

void initScriptCpp()   // 005862a0 (boost::call_once target)
{
	helloWorld.reset(new std::string("print(\"Hello world!\")\r\n"));
}

Script::Script()   // 00586960
	: DescribedCreatable("Script"),
      disabled(false),
      owner(NULL)
{
	boost::call_once(&initScriptCpp, flagInitScriptCpp);
	embeddedSource = helloWorld;
}

LocalScript::LocalScript()   // 00586d70
{
	setName("LocalScript");
}

Script::~Script()   // 00585e40
{
}

LocalScript::~LocalScript()   // 00586eb0
{
}

void Script::setEmbeddedCode(const std::string& value)
{
	if (getEmbeddedCode() != value)
	{
		embeddedSource.reset(new std::string(value));
		raisePropertyChanged(prop_EmbeddedSourceCode);
	}
}

void Script::setScriptId(const ContentId& value)
{
	if (getScriptId() != value)
	{
		scriptId = value;
		requestCode();
		raisePropertyChanged(prop_SourceCodeId);
	}
}

void Script::onAncestorChanged(const AncestorChanged& event)
{
	Instance::onAncestorChanged(event);
	IScriptOwner* newOwner = NULL;
	Instance* parent = this->getParent();
	while (parent)
	{
		IScriptOwner* parentOwner = dynamic_cast<IScriptOwner*>(parent);
		if (parentOwner)
		{
			newOwner = parentOwner->scriptShouldRun(this);
			if (newOwner)
				break;
		}
		parent = parent->getParent();
	}
	if (newOwner != owner)
	{
		if (owner)
			owner->releaseScript(this);
		owner = newOwner;
		ScriptContext* sc = ServiceProvider::find<ScriptContext>(this);
		if (sc)
		{
			sc->removeScript(this);
			if (owner)
				owner->runScript(this, sc);
		}
	}
}

void Script::onServiceProvider(const ServiceProvider* oldProvider, const ServiceProvider* newProvider)
{
	if (ScriptContext* sc = ServiceProvider::find<ScriptContext>(oldProvider))
	{
		sc->removeScript(this);
	}
	if (newProvider)
		requestCode();	// prefetch the script source when entering a provider
}

// INFERRED: ContentProvider::requestContentString (00562730, registry placeholder func_00562730, exact) is not declared
extern "C" boost::shared_ptr<const std::string>* __fastcall fn_00562730(RBX::ContentProvider* self, int unusedEdx,
	boost::shared_ptr<const std::string>* result, const RBX::ContentId& id);

boost::shared_ptr<const std::string> Script::requestCode()
{
	if (scriptId.isNull())
		return embeddedSource;
	else
	{
		if (ContentProvider* provider = ServiceProvider::create<ContentProvider>(this))
		{
			typedef boost::shared_ptr<const std::string> Code;
			union { char raw[sizeof(Code)]; double align; } slot;
			fn_00562730(provider, 0, reinterpret_cast<Code*>(slot.raw), scriptId);
			Code code = *reinterpret_cast<Code*>(slot.raw);
			reinterpret_cast<Code*>(slot.raw)->~Code();
			return code;
		}
		return boost::shared_ptr<const std::string>();
	}
}

template class boost::function1<void,RBX::Security::Context *,std::allocator<boost::function_base> >;
template class boost::function1<void,void *,std::allocator<boost::function_base> >;
template class boost::shared_ptr<std::basic_string<char,std::char_traits<char>,std::allocator<char> > const >;

template void RBX::Name::callDoDeclare<RBX::sScript>();
