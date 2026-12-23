// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// W5: 0054bf70 Wml::MTVertex::GetLabel (/Od-compiled unit, ICF-shared with std checked-iterator getters). Class stub: label at +4 (INFERRED: asm [this+4]).
namespace Wml
{
	class MTVertex
	{
	public:
		virtual ~MTVertex();
		int GetLabel() const;
		int m_iLabel;
	};

	int MTVertex::GetLabel() const
	{
		return m_iLabel;
	}
}
