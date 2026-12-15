// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/mfc-noinline-pcxstr-strlen /I{headers}/mfc-noinline-pcxstr-len /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// 2008-06 subchat_2 (inactive, PARKED): 00428310 MoveRelative(const char* path, std::string subdir), called by
// ~MainLogManager (MainLogManagerRecovery.cpp) with "error\\" / "archive\\". Moves the log into <log dir>\<subdir>
// (created if missing) under its own file name, deleting it if the move fails; returns the destination path.
// INFERRED: parameter names. 451 B vs target 453 B; the only difference is import hoisting: the target calls the mfc90
// StringLength (#6613) through the IAT both times and hoists only PathAppendA, this build also hoists StringLength.
// Rejected: CString + PathAppendA/GetBuffer form with mfc-import-length (437 B, GetLength hoisted too) or the three
// noinline headers (455 B); Append(name.m_strPath) / Append((const char*)name) / Append(CString(subdir)) (451 / 451 / 490 B).
#include <afxwin.h>
#include <shlwapi.h>
#include <atlpath.h>
#include <direct.h>
#include <string>

std::string MoveRelative(const char* logPath, std::string subdir)
{
	ATL::CPath dir(logPath);
	dir.RemoveFileSpec();
	dir.Append(subdir.c_str());

	if (!dir.FileExists())
		_mkdir(dir);

	ATL::CPath name(logPath);
	name.StripPath();
	dir.Append(name);

	if (!MoveFileA(logPath, dir))
		DeleteFileA(logPath);

	return std::string(dir);
}
