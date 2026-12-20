// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/scintilla-mfc-1.20 /I{headers}/variants/mfc-noinline-pcxstr /I{headers}/variants/std-noinline-string
// PARKED: 83 vs 77 B; original copies 8-byte PropertyChanged inline, header declares out-of-line copy ctor (see CScriptEditor.cpp notes)
// 00465110 CScriptEditor::marshal hand-written (body from CScriptEditor.cpp)
#include "CScriptEditor.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"

namespace RBX
{
	// INFERRED: original copies PropertyChanged inline (see Fn_004649f0.cpp); RBXASSERT in ConstProperty(desc, inst) is empty in release flags.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
		: property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance())) {}
}

void CScriptEditor::marshal(const RBX::Instance* source, RBX::PropertyChanged event) throw()
{
    if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
        RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
    else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
        RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
}
