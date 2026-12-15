// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// V1: CXTPReportRecordItemId::Set(int,int) 005a8200. Recovered: two-int class reduced from XTP ReportControl
// (XTPReportRecordItemRange.cpp: m_nColumn/m_nRecord assigned in order), no MFC needed.
class CXTPReportRecordItemId
{
public:
	void Set(int nColumn, int nRecord);
	int m_nColumn;
	int m_nRecord;
};
void CXTPReportRecordItemId::Set(int nColumn, int nRecord)
{
	m_nColumn = nColumn;
	m_nRecord = nRecord;
}
