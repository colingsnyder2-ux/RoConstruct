// Recovered: CRecordset::GetFieldValue(short, CStringA&) per MFC dbcore.cpp; not exact
// native-flags: /O2 /GS- /MT /I{headers}/../../../tools/libs/mfc-9.0/atlmfc/src/mfc /I{headers}/../../../tools/libs/mfc-9.0/atlmfc/include
#include <afxdb.h>
void CRecordset::GetFieldValue(short nIndex, CStringA &strValue)
{
	GetFieldValueEx(nIndex, strValue, SQL_C_CHAR);
}
