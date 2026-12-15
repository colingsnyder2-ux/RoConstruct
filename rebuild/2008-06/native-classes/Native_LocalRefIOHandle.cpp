// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD
// STOPGAP (2026-12-01): the layout object client_app_util_ContentProvider.cpp.obj binds Local_RefIO_Handle::Local_RefIO_Handle(Instance*) to boost's
// counted_time_system::get_time_rep (stale registry name for original 0x618a40, now shared_from<PartInstance>): InstanceHandle writes (RefProp serialization on Run, e.g.
// Workspace.CurrentCamera) then fault in XmlNameValuePair::setValue. Forward to the real InstanceHandle ctor until layout-compile regenerates ContentProvider.cpp.obj.
inline void* operator new(unsigned, void* p) { return p; }
namespace RBX
{
	class Instance;
	struct InstanceHandle { char d[8]; InstanceHandle(Instance*); };
	struct Local_RefIO_Handle { char d[8]; Local_RefIO_Handle(Instance* i); };
	Local_RefIO_Handle::Local_RefIO_Handle(Instance* i) { new (this) InstanceHandle(i); }
}
