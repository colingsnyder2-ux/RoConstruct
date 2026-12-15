#pragma once
#include "atlbase.h"
#include <sys/stat.h>
// ATL CPathT<CString> (atlpath.h): m_strPath plus the PathXxx wrappers 2008 code uses. The browser file system is
// POSIX (Emscripten FS), so the separator is '/'; '\\' is still accepted as an existing separator.
namespace ATL {
class CPath {
public:
    CString m_strPath;
    CPath() {}
    CPath(LPCTSTR path) : m_strPath(path) {}
    CPath(const CString& path) : m_strPath(path) {}
    operator LPCTSTR() const { return m_strPath.c_str(); }
    CPath& operator=(LPCTSTR path) { m_strPath = CString(path); return *this; }
    CPath& operator+=(LPCTSTR more) { Append(more); return *this; }
    static bool isSep(char c) { return c == '/' || c == '\\'; }
    void AddBackslash() { if (!m_strPath.empty() && !isSep(m_strPath.back())) m_strPath.push_back('/'); }
    BOOL Append(LPCTSTR more) {
        if (!more) return FALSE;
        while (*more && isSep(*more)) ++more;
        AddBackslash();
        m_strPath += more;
        return TRUE;
    }
    void Combine(LPCTSTR dir, LPCTSTR file) { m_strPath = CString(dir); Append(file); }
    BOOL RemoveFileSpec() {
        size_t end = m_strPath.size();
        while (end > 1 && isSep(m_strPath[end - 1])) --end;
        size_t sep = m_strPath.find_last_of("/\\", end ? end - 1 : 0);
        if (sep == std::string::npos) { BOOL had = !m_strPath.empty(); m_strPath.clear(); return had; }
        m_strPath.resize(sep == 0 ? 1 : sep);
        return TRUE;
    }
    BOOL FileExists() const { struct stat st; return stat(m_strPath.c_str(), &st) == 0 ? TRUE : FALSE; }
    BOOL IsDirectory() const { struct stat st; return stat(m_strPath.c_str(), &st) == 0 && S_ISDIR(st.st_mode) ? TRUE : FALSE; }
};
}
using ATL::CPath;
