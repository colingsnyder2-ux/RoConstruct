// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
// Network::Client::write 006a14a8 returns NULL (the client service is not serialized). Declared minimally: defining
// this one virtual emits no vftable.
class XmlElement;

namespace RBX
{
namespace Network
{
	class Client
	{
	public:
		virtual XmlElement* write();
	};

	XmlElement* Client::write()
	{
		return 0;
	}
}
}
