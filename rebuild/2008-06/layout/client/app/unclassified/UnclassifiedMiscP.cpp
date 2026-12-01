// 00645450: real name from the identity registry; body byte-proved against the native headers (named lane)
#include "humanoid/HumanoidState.h"
#include "util/Name.h"

namespace RBX {
namespace HUMAN {

void __cdecl HumanoidState::stepState(std::auto_ptr<HumanoidState>& state, float dt, Controller* controller)
{
	state->preStep(dt);
	transition(state, dt);
	state->onStep(dt, controller);
}

}
}

// INFERRED: the target is a compiler-generated adjustor thunk (this -= 20, then jump to the
// real vector deleting destructor). It cannot be written by hand, so I rebuild a class layout
// in which DescribedCreatable<Team,Instance,&sTeam> overrides a virtual destructor of a
// secondary base at offset 20. Explicit instantiation then makes the compiler emit the thunk.
// INFERRED: the layout of Instance and its bases is a guess from the adjustor offset alone.
// INFERRED: the template's third parameter is a pointer to a const char* const, which matches
// the mangled name $1?sTeam@2@3QBDB (address of RBX::sTeam). The previous draft used a
// reference parameter, which mangles differently.

namespace RBX {

extern const char* const sTeam;

// INFERRED: primary base, 20 bytes (vptr + 16 bytes of data)
class InstancePrimary {
public:
    InstancePrimary() {}
    virtual void primaryVirtual() {}
    int data[4];
};

// INFERRED: secondary base at offset 20 with a virtual destructor
class InstanceSecondary {
public:
    InstanceSecondary() {}
    virtual ~InstanceSecondary() {}
};

class Instance : public InstancePrimary, public InstanceSecondary {
public:
    Instance() {}
    virtual ~Instance() {}
};

class Team;

template<class Derived, class Base, const char* const* Name>
class DescribedCreatable : public Base {
public:
    DescribedCreatable() {}
    virtual ~DescribedCreatable() {}
};

template class DescribedCreatable<Team, Instance, &sTeam>;

} // namespace RBX

// INFERRED: no header for RBX::JointsService exists. The target is the compiler-generated
// adjustor{16} thunk for the vector deleting destructor (sub ecx,16 ; jmp primary deleting dtor).
// INFERRED: the real class hierarchy is unknown; only the 16-byte offset of the second
// polymorphic base is taken from the thunk.

namespace RBX {

struct JointsServicePrimaryBase {
    virtual ~JointsServicePrimaryBase() {}
    int pad[3]; // INFERRED: fills the first 16 bytes (vptr + 12 bytes)
};

struct JointsServiceSecondaryBase {
    virtual ~JointsServiceSecondaryBase() {}
};

class JointsService : public JointsServicePrimaryBase, public JointsServiceSecondaryBase {
public:
    JointsService();
    virtual ~JointsService();
};

// Defining the constructor forces emission of the vtable, and with it the
// `vector deleting destructor'`adjustor{16}' thunk for the secondary base.
JointsService::JointsService() {}

JointsService::~JointsService() {}

} // namespace RBX

// INFERRED: no class header was available. The target is the MSVC-generated
// adjustor thunk (sub ecx,14h; jmp MenuSpacer::`vector deleting destructor').
// I model it with a primary base of 20 bytes and a second polymorphic base at
// offset 20, so the compiler emits the {20} thunk when the vtable is built.

namespace RBX {

class PrimaryBase20 {
public:
    virtual ~PrimaryBase20() {}
private:
    char pad[16]; // vptr (4) + 16 = 20 bytes
};

class SecondaryBase {
public:
    virtual ~SecondaryBase() {}
};

class MenuSpacer : public PrimaryBase20, public SecondaryBase {
public:
    MenuSpacer();
    virtual ~MenuSpacer();
private:
    int dummy;
};

MenuSpacer::MenuSpacer() : dummy(0) {}

MenuSpacer::~MenuSpacer() {}

} // namespace RBX

// 2008-06 native Minedopenrbxclientdllrocespeonglobalpair31391fc200652c51 (inactive): mined exact source openrbx-client-dll roc_espeon_globalpair_31391fc200652c51.cpp, verbatim.
#include <boost/shared_ptr.hpp>

typedef boost::shared_ptr<void> Pair;
extern Pair global_pair;
Pair __cdecl func_004306c0() { return global_pair; }

// 2008-06 native Minedxtp1122libstrlenrocaboutnativedhtmlhtml79ce9ad77dc69b53 (inactive): mined exact source xtp-11.2.2-lib-strlen roc_about_native_dhtml_html_79ce9ad77dc69b53.cpp, verbatim.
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
// RTTI confirms CDHtmlDialog primary base at0. This method uses no unknown
// CRobloxDHtmlDialog fields and does not allocate the complete dialog.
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
