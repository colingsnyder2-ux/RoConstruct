You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?createChildItem@Item@Stats@RBX@@QAEPAV123@PBD@Z at 0x005c9c70   (demangled: public: class RBX::Stats::Item * __thiscall RBX::Stats::Item::createChildItem(char const *))
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005c9c70 push   -1                           
005c9c72 push   0x7d51e1                     
005c9c77 mov    eax, dword ptr fs:[0]        
005c9c7d push   eax                          
005c9c7e mov    dword ptr fs:[0], esp        
005c9c85 sub    esp, 0x24                    
005c9c88 push   esi                          
005c9c89 lea    eax, [esp + 4]               
005c9c8d push   edi                          
005c9c8e push   eax                          
005c9c8f mov    esi, ecx                     
005c9c91 call   0x4b4e50                     ; ??$create@VItem@Stats@RBX@@@?$Creatable@VInstance@RBX@@@RBX@@SA?AV?$shared_ptr@VItem@Stats
005c9c96 add    esp, 4                       
005c9c99 mov    ecx, dword ptr [esp + 0x3c]  
005c9c9d push   ecx                          
005c9c9e lea    ecx, [esp + 0x14]            
005c9ca2 mov    dword ptr [esp + 0x38], 0    
005c9caa call   dword ptr [0x802458]         ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
005c9cb0 mov    ecx, dword ptr [esp + 8]     
005c9cb4 mov    edx, dword ptr [ecx]         
005c9cb6 mov    edx, dword ptr [edx + 4]     
005c9cb9 lea    eax, [esp + 0x10]            
005c9cbd push   eax                          
005c9cbe mov    byte ptr [esp + 0x38], 1     
005c9cc3 call   edx                          
005c9cc5 lea    ecx, [esp + 0x10]            
005c9cc9 mov    byte ptr [esp + 0x34], 0     
005c9cce call   dword ptr [0x802468]         ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005c9cd4 mov    ecx, dword ptr [esp + 8]     
005c9cd8 push   esi                          
005c9cd9 call   0x55a8f0                     ; ?setParent@Instance@RBX@@QAEXPAV12@@Z
005c9cde mov    esi, dword ptr [esp + 0xc]   
005c9ce2 mov    edi, dword ptr [esp + 8]     
005c9ce6 mov    dword ptr [esp + 0x34], 0xffffffff 
005c9cee test   esi, esi                     
005c9cf0 je     0x5c9d1c                     
005c9cf2 lea    eax, [esi + 4]               
005c9cf5 or     ecx, 0xffffffff              
005c9cf8 lock xadd dword ptr [eax], ecx         
005c9cfc jne    0x5c9d1c                     
005c9cfe mov    edx, dword ptr [esi]         
005c9d00 mov    eax, dword ptr [edx + 4]     
005c9d03 mov    ecx, esi                     
005c9d05 call   eax                          
005c9d07 lea    ecx, [esi + 8]               
005c9d0a or     edx, 0xffffffff              
005c9d0d lock xadd dword ptr [ecx], edx         
005c9d11 jne    0x5c9d1c                     
005c9d13 mov    eax, dword ptr [esi]         
005c9d15 mov    edx, dword ptr [eax + 8]     
005c9d18 mov    ecx, esi                     
005c9d1a call   edx                          
005c9d1c mov    ecx, dword ptr [esp + 0x2c]  
005c9d20 mov    eax, edi                     
005c9d22 pop    edi                          
005c9d23 pop    esi                          
005c9d24 mov    dword ptr fs:[0], ecx        
005c9d2b add    esp, 0x30                    
005c9d2e ret    4                            
## Class header excerpt (CPropGrid.h)
fication.
class CPropGrid : public CXTPPropertyGrid,
                  public RBX::Listener<RBX::Instance, RBX::PropertyChanged> {
    DECLARE_DYNAMIC(CPropGrid)
    DECLARE_MESSAGE_MAP()
public:
    class Item {
    public:
        virtual void update(RBX::SelectionGroup*) = 0;
        std::vector<const RBX::Reflection::ClassDescriptor*> classes;
        CPropGrid* grid;
        Item(const RBX::Reflection::PropertyDescriptor*, CPropGrid*);
        void addClass(const RBX::Reflection::ClassDescriptor*);
    };
    CPropGrid();
    virtual ~CPropGrid();
    virtual void onEvent(const RBX::Instance*, RBX::PropertyChanged);
    void addInstance(boost::shared_ptr<RBX::Instance>);
    void removeInstance(boost::shared_ptr<RBX::Instance>);
    void requestUpdate()
    {
        boost::recursive_mutex::scoped_lock lock(mutex);
        if (!posted) {
            if (m_hWnd) PostMessage(WM_USER + 101);
            posted = true;
        }
    }
    afx_msg int OnCreate(LPCREATESTRUCT);
    afx_msg LRESULT OnUpdate(WPARAM, LPARAM);
    template<class Editor> void addItem(Editor*);
    CXTPPropertyGridItem* getCategory(const RBX::Name&);
    void rebuild(const RBX::Reflection::ClassDescriptor*);
    virtual void addProperty(const RBX::Reflection::ClassDescriptor*, const RBX::Reflection::PropertyDescriptor*);
    boost::recursive_mutex mutex;
    RBX::DataModel* dataModel;
    std::vector<Item*> items;
    std::map<const RBX::Reflection::PropertyDescriptor*, Item*> propertyItems;
    std::map<void*, void*> itemProperties;
    bool posted;
    bool dirty;
    std::set<Item*> pendingItems;
    RBX::SelectionGroup groups;
};

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
// ---- tools/openrbx/Client/App/v8datamodel/Stats.cpp
ce RBX {
namespace Stats {

// FUNCTION: WEBSERVICE 0x100b29a0
// FUNCTION: ROBLOX 0x005d4140
Item* Item::createChildItem(const char* name)
{
	boost::shared_ptr<Item> item = Creatable<Instance>::create<Item>();
	item->setName(name);
	item->setParent(this);
	return item.get();
}

// FUNCTION: WEBSERVICE 0x100b2a70
// FUNCTION: ROBLOX 0x005d4210
Item* Item::createBoundChildItem(const Profiling::Profiler& p)
{
	boost::shared_ptr<Item> item = Creatable<Instance>::create<ProfilingItem>(&p);
	item->setName(p.name.c_str());
	item->setParent(this);
	return item.get();
}

// FUNCTION: WEBSERVICE 0x100b2c20
// FUNCTION: ROBLOX 0x005d43c0
Item* Item::createBoundMemChildItem(const char* name, const unsigned int& v)
{
	boost::shared_ptr<Item> item = Creatable<Instance>::create<TypedMemItem>(&v);
	item->setName(name);
	item->setParent(this);
	return item.get();
}

} // namespace Stats
} // namespace RBX


// ---- tools/rbxgs/Client/App/v8datamodel/Stats.cpp
s;
			va_start(args, fmt);
			setValue(val, G3D::vformat(fmt, args));
			va_end(args);
		}

		Item* Item::createChildItem(const char* name)
		{
			boost::shared_ptr<Item> item = Creatable::create<Item>();
			item->setName(name);
			item->setParent(this);

			return item.get();
		}

		template<>
		void Item::formatValue<double>(const double& value)
		{
			formatValue(value, "%.3g", value);
		}

		template<>
		void Item::formatValue<int>(const int& value)
		{
			formatValue((double)value, "%d", value);
		}

		template<>
		void Item::formatValue<size_t>(const size_t& value)
		{
			formatValue((double)value, "%d", value);
		}

		template<>
		void Item::formatValue<bool>(const bool& value)
		{
			sValue = value ? "true" : "false";
			val = (double)(value ? 1 : 0);
		}

		Item* Item::createBoundChildItem(const Profiling::Profiler& p)
		{
			boost::shared_ptr<Item> item = Creatable::create<ProfilingItem>(&p);
			item->setName(p.name.c_str());
			item->setParent(this);

			return item.get();
		}

		Item* Item::createBoundMemChildItem(const char* name, const size_t& v)
		{
			boost::shared_ptr<Item> item = Creatable::create<TypedMemItem>(&v);
			item->setName(name);
			item->setParent(this);

			return item.get();
		}
	}
}

ProfilingItem::ProfilingItem(const RBX::Profiling::Profiler* p)
	: p(*p)
{
}

void ProfilingItem::update()
{
	RBX::Profiling::Bucket b = p.getData(5.0);

	if (b.sampleTimeSpan > 0.0)
	{
		val = b.getTotalTime() / b.sampleTimeSpan;

		char buffer[256];
		if (b.frames > 0)
		{
			std::string t = RBX::Log::formatTime(b.getFrameTime());
			sprintf(buffer, "%s, %.3gfps (%.3g%%)", t.c_str(), b.getNominalFPS(), val * 100.0);
		}
		else
		{
			sprintf(buffer, "%.3g%%", val * 100.0);
		}

		sValue = buffer;
	}
	else
	{
		val = 0.0;
		sValue = "?";
	}
}

## A sibling native source (style example)
// AppUnit5A4StatsItems.cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
#undef _RELEASEASSERT
// 2008-06 native rows of the Workspace.cpp unit (application range 005a4000..005a8000): the Stats::TypedStatsItem
// <double> / <float> update overrides the unit's stats items instantiate (inactive). Built against the committed
// native stats/Stats.h (read-only). Verified by tests/record_native_app_unit5a4.py.
//
// Evidence: slot 16 of the TypedStatsItem<double> vtable 00833b9c holds 005a4020 and slot 16 of the
// TypedStatsItem<float> vtable 00833c64 holds 005a4160 (RTTI .?AV?$TypedStatsItem@N@Stats@RBX@@ / @M@); both bodies
// call the boost::function0 at +0x158 (operator() 0042afc0) and pass the result to Item::formatValue<double>
// 005c90b0 / formatValue<float> 005c90e0.
#include "stats/Stats.h"

template void RBX::Stats::TypedStatsItem<double>::update(); // 005a4020
template void RBX::Stats::TypedStatsItem<float>::update();  // 005a4160

