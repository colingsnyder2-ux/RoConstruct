// native-flags: /Od /Oy- /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// W5: 0054bf70 Wml::MTVertex::GetLabel (/Od-compiled unit, ICF-shared with std checked-iterator getters). Class stub: label at +4 (INFERRED: asm [this+4]).
namespace Wml {
	class MTVertex {
	public:
		virtual ~MTVertex();
		int GetLabel() const;
		int m_iLabel;
	};
	int MTVertex::GetLabel() const { return m_iLabel; }
}
