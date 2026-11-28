You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ??0ViewBase@RBX@@IAE@V?$shared_ptr@VDataModel@RBX@@@boost@@@Z at 0x004d8a20   (demangled: protected: __thiscall RBX::ViewBase::ViewBase(class boost::shared_ptr<class RBX::DataModel>))
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004d8a20 xor    eax, eax                     
004d8a22 push   esi                          
004d8a23 mov    esi, ecx                     
004d8a25 mov    ecx, dword ptr [esp + 8]     
004d8a29 mov    dword ptr [esi], 0x826c24    
004d8a2f mov    dword ptr [esi + 4], eax     
004d8a32 mov    dword ptr [esi + 8], eax     
004d8a35 mov    dword ptr [esi + 0xc], eax   
004d8a38 mov    dword ptr [esi + 0x10], eax  
004d8a3b mov    dword ptr [esi + 0x14], ecx  
004d8a3e mov    ecx, dword ptr [esp + 0xc]   
004d8a42 mov    dword ptr [esi + 0x18], ecx  
004d8a45 cmp    ecx, eax                     
004d8a47 je     0x4d8a59                     
004d8a49 add    ecx, 4                       
004d8a4c mov    edx, 1                       
004d8a51 lock xadd dword ptr [ecx], edx         
004d8a55 mov    ecx, dword ptr [esp + 0xc]   
004d8a59 mov    dword ptr [esi + 0x20], eax  
004d8a5c mov    dword ptr [esi + 0x24], eax  
004d8a5f mov    byte ptr [esi + 0x28], al    
004d8a62 mov    byte ptr [esi + 0x2c], al    
004d8a65 mov    dword ptr [esi + 0x34], eax  
004d8a68 mov    dword ptr [esi + 0x38], eax  
004d8a6b mov    byte ptr [esi + 0x3c], al    
004d8a6e mov    byte ptr [esi + 0x40], al    
004d8a71 mov    byte ptr [esi + 0x44], al    
004d8a74 cmp    ecx, eax                     
004d8a76 je     0x4d8aac                     
004d8a78 push   edi                          
004d8a79 mov    edi, ecx                     
004d8a7b add    ecx, 4                       
004d8a7e or     eax, 0xffffffff              
004d8a81 lock xadd dword ptr [ecx], eax         
004d8a85 jne    0x4d8aa5                     
004d8a87 mov    edx, dword ptr [edi]         
004d8a89 mov    eax, dword ptr [edx + 4]     
004d8a8c mov    ecx, edi                     
004d8a8e call   eax                          
004d8a90 lea    ecx, [edi + 8]               
004d8a93 or     edx, 0xffffffff              
004d8a96 lock xadd dword ptr [ecx], edx         
004d8a9a jne    0x4d8aa5                     
004d8a9c mov    eax, dword ptr [edi]         
004d8a9e mov    edx, dword ptr [eax + 8]     
004d8aa1 mov    ecx, edi                     
004d8aa3 call   edx                          
004d8aa5 pop    edi                          
004d8aa6 mov    eax, esi                     
004d8aa8 pop    esi                          
004d8aa9 ret    8                            
004d8aac mov    eax, esi                     
004d8aae pop    esi                          
004d8aaf ret    8                            
## Class header excerpt (RenderLib/ViewBase2008.h)
LG3D/TextureManager.h>
#include <boost/shared_ptr.hpp>
#include <boost/signals/connection.hpp>
#include <memory>

struct NativeRenderSceneLayout;

namespace RBX
{
	class Instance;
	class DataModel;

	class ViewBase
	{
		friend struct ::NativeRenderSceneLayout;
	public:
		std::auto_ptr<RenderBase::SceneManager> sceneManager;           // +0x04
		std::auto_ptr<RenderBase::RenderSceneBase> renderLibScene;      // +0x08
		std::auto_ptr<G3D::TextureManager> textureManager;              // +0x0c
		std::auto_ptr<ViewNew::MaterialFactory> materialFactory;        // +0x10 (ViewNew/MaterialFactory2008.h: dtor only)
	protected:
		boost::shared_ptr<DataModel> dataModel;                         // +0x14
		boost::signals::scoped_connection lightingChangedConnection;    // +0x1c
		boost::signals::scoped_connection workspaceDescendentAddedConnection; // +0x30
		bool lightingValid;                                             // +0x44

		ViewBase(boost::shared_ptr<DataModel> dataModel);               // 004d8a20
	public:
		virtual ~ViewBase();                                            // 004d8920 (??_G 004d8ac0)
		virtual void render(G3D::RenderDevice* rd) = 0;             // rd goes to renderLibScene slot 5 (004daf44)
		virtual float getShadingQuality() const = 0;
		virtual float getMeshDetail() const = 0;
		virtual void updateSettings(float shadingQuality, float meshDetail, bool shadows, float cameraDistance) = 0;
		virtual void suppressSkybox() = 0;
		virtual Instance* getWorkspace() = 0;
		virtual RenderStats& getRenderStats() = 0;
	private:
		virtual void onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent) = 0;
		virtual void updateLighting() = 0;
		virtual void invalidateLighting(bool updateSkybox) = 0;
	};
}

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// RenderSceneViewBase2008.cpp
// 2008-06 native RBX::ViewBase (inactive; document-swap flags, /O2). Rows: ctor 004d8a20, dtor 004d8920 and ??_G
// 004d8ac0 (emitted with the vtable, calls the dtor out of line). The dtor deletes the materialFactory auto_ptr through
// the out-of-line ~MaterialFactory 004d7460 (ViewNew/MaterialFactory2008.h declares only that destructor).
#include "RenderLib/ViewBase2008.h"

namespace RBX
{
	ViewBase::ViewBase(boost::shared_ptr<DataModel> dataModel)
		: dataModel(dataModel),
		  lightingValid(false)
	{
	}

	ViewBase::~ViewBase()
	{
	}
}

// Template members emitted by this unit (bodies byte-identical to the 2008-06 client).
template class G3D::ReferenceCountedPointer<G3D::Texture>;
template class std::auto_ptr<G3D::TextureManager>;
template class std::auto_ptr<RBX::RenderBase::SceneManager>;
template class std::auto_ptr<RBX::ViewNew::MaterialFactory>;

