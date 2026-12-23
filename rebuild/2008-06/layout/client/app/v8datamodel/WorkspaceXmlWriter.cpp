// =============================================================================
// WorkspaceXmlWriter.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/WorkspaceXmlWriter.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/writer-2008
#include <afxwin.h>
#include "util/NativeContentProvider.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "v8xml/XmlSerializer.h"

// EH-state placeholder (codegen analog, cf. mining src/2008-06/0046b860.cpp swallow):
// occupies EH state 0 so the writer temp is state 1, as in the 2008-06 binary (bdiff 0046b860).
struct LaneDummy { ~LaneDummy(); void g(); };  // defs in LaneDummy.cpp (separate TU: defining here perturbs write() EH numbering)
__forceinline void lane_swallow(bool b) { if (b) { LaneDummy d; d.g(); } }

HRESULT CWorkspace::write(XmlElement* element, std::ostream& stream)
{
    lane_swallow(false);
    TextXmlWriterWithEmbeddedContent writer(dataModel ? RBX::ServiceProvider::create<RBX::ContentProvider>(dataModel.get()) : 0, stream);
    writer.serialize(element);
    return S_OK;
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::ContentId> >;
template class std::_Tree<std::_Tset_traits<RBX::ContentId,std::less<RBX::ContentId>,std::allocator<RBX::ContentId>,0> >;
template class std::allocator<RBX::ContentId>;
template class std::allocator<std::_Tree_nod<std::_Tset_traits<RBX::ContentId,std::less<RBX::ContentId>,std::allocator<RBX::ContentId>,0> >::_Node *>;
