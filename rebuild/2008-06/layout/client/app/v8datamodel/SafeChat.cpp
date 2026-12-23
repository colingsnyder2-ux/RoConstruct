// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "GuiHud2008/GuiBuilder2008.h"
#include <boost/thread/once.hpp>
#include <algorithm>
#include <fstream>
#include <boost/algorithm/string/trim.hpp>
#include <boost/lexical_cast.hpp>
#include "util/Name.h"
#include "v8xml/XmlElement.h"
#include "v8xml/XmlSerializer.h"

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char*); // 0055d0b0
	}
}

// Dynamic initializer of the reference (stored as a pointer in .data 0097d948; read by loadChildren 00658378).
static const RBX::Name& utterance = RBX::Name::declare("utterance", -1);

// 00657c40 (file-local, result in esi): the SafeChat tree file. INFERRED name: the
static std::string safeChatFile()
{
	return RBX::LDraw2Lua::resolveMapPath("Fonts\\safechat.xml"); // 0084c1f0
}

static boost::scoped_ptr<RBX::SafeChat> sing;
static boost::once_flag once_SafeChat_singleton = BOOST_ONCE_INIT;

// 006587e0 (the inline SafeChat() constructor calls loadChatTree 00658660; the old object's ~ChatOption is 00658200)
static void SafeChat_singleton()
{
	sing.reset(new RBX::SafeChat());
}

static void del(RBX::ChatOption* c)
{
	delete c;
}

namespace RBX
{
	// 00658100
	ChatOption::ChatOption() {}

	// 00658170: the text member is default-constructed (00658149-like call at 006581bd) and then assigned (006581cf)
	ChatOption::ChatOption(std::string text)
	{
		this->text = text;
	}

	// 00658200
	ChatOption::~ChatOption()
	{
		std::for_each(children.begin(), children.end(), &del);
	}

	// 00658360
	void SafeChat::loadChildren(ChatOption* parent, const XmlElement* parentElement)
	{
		for (const XmlElement* child = parentElement->findFirstChildByTag(utterance); child != NULL;
		    child = parentElement->findNextChildWithSameTag(child))
		{
			std::string text;
			child->getValue(text);
			boost::algorithm::trim(text);

			ChatOption* option = new ChatOption(text);
			parent->children.push_back(option);
			loadChildren(option, child);
		}
	}

	// 006584e0
	std::string SafeChat::getMessage(std::vector<std::string> code)
	{
		ChatOption* option = chatRoot.get();

		for (unsigned int i = 1; i < code.size(); i++)
		{
			int index = boost::lexical_cast<int>(code[i]);

			if (index >= option->children.size())
				return "";

			option = option->children[index];
		}

		return option->text;
	}

	// 00658660
	void SafeChat::loadChatTree()
	{
		std::string fileName = safeChatFile();
		std::ifstream stream(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
		TextXmlParser parser(stream.rdbuf());
		std::auto_ptr<XmlElement> root = parser.parse();

		chatRoot.reset(new ChatOption());
		chatRoot->text = "ROOT";
		loadChildren(chatRoot.get(), root.get());
	}

	// 00658880
	SafeChat& SafeChat::singleton()
	{
		boost::call_once(SafeChat_singleton, once_SafeChat_singleton);
		return *sing;
	}
}

// INFERRED: getSafeChatPath (name for 00657c40 chosen from the function's behavior)

namespace RBX
{
	namespace LDraw2Lua
	{
		std::string resolveMapPath(const char* path);
	}

	static __declspec(noinline) std::string getSafeChatPath()
	{
		return LDraw2Lua::resolveMapPath("Fonts\\safechat.xml");
	}

	void use(const char* path);

	void loadSafeChat()
	{
		std::string path = getSafeChatPath();
		use(path.c_str());
	}
}
