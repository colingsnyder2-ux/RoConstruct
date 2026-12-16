// =============================================================================
// DocumentExecute.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/win/DocumentExecute.cpp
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

#include <afxwin.h>
#include <afxole.h>
#include <afxcmn.h>
#include <afxext.h>
#include <afxmt.h>
#include <XTToolkitPro.h>
#include <sstream>
#include <boost/iostreams/copy.hpp>
#include "util/NativeContentProvider.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/StandardOut.h"

void CRobloxDoc::handle_453c30(NMHDR* header, LRESULT* result)
{
	CXTPControlComboBox* combo = static_cast<CXTPControlComboBox*>(reinterpret_cast<NMXTPCONTROL*>(header)->pControl);
	if (combo->GetType() != xtpControlComboBox) return;
	std::string script(combo->GetEditText());
	if (combo->FindString(-1, script.c_str()) == -1) {
		combo->InsertString(0, script.c_str());
		if (combo->GetCount() > 10) combo->DeleteItem(combo->GetCount() - 1);
	}
	combo->SetEnabled(FALSE);
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_OUTPUT, "> %s", script.c_str());
	try {
		if (RBX::ContentProvider::isUrl(script)) {
			std::auto_ptr<std::istream> stream(RBX::ServiceProvider::create<RBX::ContentProvider>(getDataModel().get())->getContent(RBX::ContentId(script)));
			std::ostringstream buffer;
			boost::iostreams::copy(*stream, buffer, 4096);
			script = buffer.str();
		}
		RBX::DataModel::Lock lock(getDataModel());
		workspace->getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(RBX::Security::CmdLine, script.c_str(), "Cmd");
	} catch (std::exception&) {}
	combo->SetEnabled(TRUE);
	combo->GetEditCtrl()->SetSel(0, -1);
	combo->GetEditCtrl()->SetFocus();
	*result = 1;
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template class boost::iostreams::detail::basic_buffer<char,std::allocator<char> >;
