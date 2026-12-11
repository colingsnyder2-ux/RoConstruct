// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/scintilla-mfc-1.20 /I{headers}/mfc-noinline-pcxstr /I{headers}/std-noinline-string
// hand-written 004649f0 public: virtual void __thiscall RBX::MarshaledListener<class RBX::Instance,class RBX::PropertyChanged,class RBX::Instance,class RBX::PropertyChanged>::onEvent(class RBX::Instance const *,class RBX::PropertyChanged) as its own unit (template mode, extract_fn.py; includes from CScriptEditor.cpp), no afx prelude.
// PARKED: orig has extra 4B local (push ecx; mov [esp+0x10],esp) around inlined PropertyChanged copy in throw() fn; ours lacks it; best 78.13
#include "CScriptEditor.h"
#include "script/Script.h"
#include "v8datamodel/DataModel.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>
#include <algorithm>
#include <memory>
#include <sstream>
#define WM_SCRIPT_RELOAD (WM_USER + 0x65)

namespace RBX
{
	// INFERRED: copy through a temporary Property(descriptor, instance) as in CScriptEditor.cpp batch 50 notes.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}
	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
		: property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance())) {}
}

template void RBX::MarshaledListener<RBX::Instance,RBX::PropertyChanged,RBX::Instance,RBX::PropertyChanged>::onEvent(RBX::Instance const *,RBX::PropertyChanged);
