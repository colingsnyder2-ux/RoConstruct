// =============================================================================
// Minedxtp1122libstrlenrocaboutnativedhtmlhtml79ce9ad77dc69b53.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Minedxtp1122libstrlenrocaboutnativedhtmlhtml79ce9ad77dc69b53.cpp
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

#include <XTToolkitPro.h>
#include <afxdhtml.h>
#include <afxpriv.h>
#include <string>
#include <gl/gl.h>
// Native exact0046a200 establishes this external file-version object's20B
// member layout. Its constructor, Create and destructor stay external.
class FileVersionInfo {
 WORD language,codePage;LPBYTE versionData;LPVOID translation;UINT translations;VS_FIXEDFILEINFO* fixedInfo;
 public: FileVersionInfo();~FileVersionInfo();BOOL Create(const CString&);CString productVersion()const;
};
typedef char VersionExtent[(sizeof(FileVersionInfo)==20)?1:-1];
void __cdecl systemDescription(std::string&);
const std::string& __cdecl glVersion();
const std::string& __cdecl driverVersion();
const std::string& __cdecl vendor();
const std::string& __cdecl renderer();
// Target imports the native CRT member through IAT802464.
extern const char* (__thiscall* native_c_str)(const std::string*);
class AboutDialogEntry:public CDHtmlDialog {public:virtual void DoDataExchange(CDataExchange*);};
void AboutDialogEntry::DoDataExchange(CDataExchange* pDX) {
 if(!pDX->m_bSaveAndValidate) {
  FileVersionInfo version;
  CString filename;
  AfxGetModuleShortFileName(AfxGetApp()->m_hInstance,filename);
  version.Create(filename);
  CString product=version.productVersion();
  DDX_DHtml_ElementText(pDX,"Version",DISPID_IHTMLELEMENT_INNERHTML,product);
  std::string info;
  systemDescription(info);
  DDX_DHtml_ElementText(pDX,"systemInfo",DISPID_IHTMLELEMENT_INNERHTML,CString(native_c_str(&info)));
  if(glGetString(GL_VENDOR)) {
   CString gl=native_c_str(&glVersion());
   DDX_DHtml_ElementText(pDX,"glVersion",DISPID_IHTMLELEMENT_INNERHTML,gl);
   CString driver=native_c_str(&driverVersion());
   DDX_DHtml_ElementText(pDX,"driverVersion",DISPID_IHTMLELEMENT_INNERHTML,driver);
   CString vendorText=native_c_str(&vendor());
   DDX_DHtml_ElementText(pDX,"vendor",DISPID_IHTMLELEMENT_INNERHTML,vendorText);
   CString rendererText=native_c_str(&renderer());
   DDX_DHtml_ElementText(pDX,"renderer",DISPID_IHTMLELEMENT_INNERHTML,rendererText);
  }else {
   CComPtr<IHTMLElement> element;
   if(GetElement("glInfo",&element)==S_OK) {
    CComPtr<IHTMLStyle> style;
    element->get_style(&style);
    style->put_display(CComBSTR("none"));
   }
  }
 }
}
