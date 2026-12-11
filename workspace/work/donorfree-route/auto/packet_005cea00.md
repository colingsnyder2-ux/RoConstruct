You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?init@UserInputBase@RBX@@QAEXPAVAdorn@2@@Z at 0x005cea00   (demangled: public: void __thiscall RBX::UserInputBase::init(class RBX::Adorn *))
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005cea00 push   -1                           
005cea02 push   0x7d54e0                     
005cea07 mov    eax, dword ptr fs:[0]        
005cea0d push   eax                          
005cea0e mov    dword ptr fs:[0], esp        
005cea15 sub    esp, 0x40                    
005cea18 push   esi                          
005cea19 push   edi                          
005cea1a lea    eax, [esp + 0x28]            
005cea1e push   0x8300d0                     ; 'Textures\\ArrowCursor.png'
005cea23 push   eax                          
005cea24 mov    esi, ecx                     
005cea26 call   0x55bd80                     ; ?fromAssets@ContentId@RBX@@SA?AV12@PBD@Z
005cea2b add    esp, 8                       
005cea2e mov    edi, eax                     
005cea30 push   edi                          
005cea31 lea    ecx, [esp + 0xc]             
005cea35 mov    dword ptr [esp + 0x54], 0    
005cea3d call   dword ptr [0x80245c]         ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z
005cea43 mov    ecx, dword ptr [edi + 0x1c]  
005cea46 mov    dword ptr [esp + 0x24], ecx  
005cea4a mov    ecx, dword ptr [esp + 0x58]  
005cea4e mov    edx, dword ptr [esi]         
005cea50 mov    edx, dword ptr [edx + 0x1c]  
005cea53 lea    eax, [esp + 8]               
005cea57 push   eax                          
005cea58 push   ecx                          
005cea59 mov    ecx, esi                     
005cea5b mov    byte ptr [esp + 0x58], 1     
005cea60 call   edx                          
005cea62 lea    ecx, [esp + 8]               
005cea66 mov    byte ptr [esp + 0x50], 0     
005cea6b call   dword ptr [0x802468]         ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005cea71 lea    ecx, [esp + 0x28]            
005cea75 mov    dword ptr [esp + 0x50], 0xffffffff 
005cea7d call   dword ptr [0x802468]         ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
005cea83 mov    ecx, dword ptr [esp + 0x48]  
005cea87 pop    edi                          
005cea88 pop    esi                          
005cea89 mov    dword ptr fs:[0], ecx        
005cea90 add    esp, 0x4c                    
005cea93 ret    4                            
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Class header excerpt (util/UserInputBase.h)
novtable) - the ctor 005ceaa0 never stores a vftable pointer (only the string member at +4,
	// ContentId +0x20 and currentCursor +0x24 are written); MSVC omits that store only for novtable classes.
	class __declspec(novtable) UserInputBase
	{
	public:
		enum WrapMode
		{
			WRAP_AUTO,
			WRAP_CENTER
		};

	private:
		ContentId currentCursorId;
		G3D::ReferenceCountedPointer<TextureProxyBase> currentCursor;
	  
	protected:
		virtual G3D::Vector2 getCursorPosition() = 0;
		virtual G3D::ReferenceCountedPointer<TextureProxyBase> getGameCursor(Adorn*);
	public:
		UserInputBase();
	public:
		void init(Adorn*);
	public:
		~UserInputBase();
	public:
		virtual void setWrapMode(WrapMode) = 0;
		virtual WrapMode getWrapMode() const = 0;
		virtual void centerCursor() = 0;
		virtual bool keyDown(SDLKey) const = 0;
		void getMovementKeys(MovementKeys&) const;
		bool altKeyDown() const;
		bool shiftKeyDown() const;
		bool ctrlKeyDown() const;
		virtual void setKeyState(SDLKey, bool) = 0;
		virtual void setCursorId(Adorn*, const TextureId&);
		void renderGameCursor(Adorn*);
	public:
		bool sub_004674a0();   // INFERRED: 004674a0, placeholder name (identity tier), body byte-proved (Inferred_004674a0.cpp)
	};
}

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
// ---- tools/openrbx/Client/App/util/UserInputBase.cpp
sdw = keyDown(SDLK_d);
	navKeys.space = keyDown(SDLK_SPACE);
}

// FUNCTION: ROBLOX 0x005d8c00
void UserInputBase::init(Adorn* adorn)
{
	setCursorId(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
}

// FUNCTION: ROBLOX 0x005d8ce0
UserInputBase::UserInputBase() : currentCursor(NULL)
{
}

// FUNCTION: ROBLOX 0x005d8d40
G3D::ReferenceCountedPointer<TextureProxyBase> UserInputBase::getGameCursor(Adorn* adorn)
{
	return currentCursor;
}

// FUNCTION: ROBLOX 0x005d8d70
void UserInputBase::setCursorId(Adorn* adorn, const TextureId& cursorId)
{
	if (currentCursorId != cursorId) {
		currentCursorId = cursorId;
		currentCursor = Textures::getTextureProxy(adorn, cursorId);

		if (currentCursor.isNull()) {
			currentCursor = Textures::getTextureProxy(adorn, ContentId::fromAssets("Textures\\ArrowCursor.png"));
		}
	}
}

// FUNCTION: ROBLOX 0x005d8ee0
void UserInputBase::renderGameCursor(Adorn* adorn)
{
	G3D::ReferenceCountedPointer<TextureProxyBase> cursor = getGameCursor(adorn);
	if (cursor.notNull()) {
		G3D::Rect2D rect = adorn->getTextureSize(cursor);
		rect = (rect - rect.center()) + getCursorPosition();

		adorn->setTexture(0, cursor);
		adorn->rect2d(rect, G3D::Color4(1.0f, 1.0f, 1.0f, 1.0f));
		adorn->setTexture(0, NULL);
	}
}

} // namespace RBX

## A sibling native source (style example)
// OgreAuto_RBX_UserInputBase.cpp
// native-flags: /O2 /GS- /EHsc /MD /D_AFXDLL /GS-
#include "../native-headers/util/UserInputBase.h"

namespace RBX {
UserInputBase::UserInputBase()
    : currentCursorId(),
      currentCursor(NULL)
{
}
}

namespace RBX {
UserInputBase::~UserInputBase()
{
}
}


