You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ??0DebugSettings@RBX@@QAE@XZ at 0x00565ac0   (demangled: public: __thiscall RBX::DebugSettings::DebugSettings(void))
Target ABI from its own code: __thiscall, 0 stack argument dword(s) (ret 0). If unnamed, declare it exactly as extern "C" <ret> __fastcall fn_<addr>(<Class>* self, int unusedEdx)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00565ac0 push -1
00565ac2 push 0x7cf411
00565ac7 mov eax, dword ptr fs:[0]
00565acd push eax
00565ace mov dword ptr fs:[0], esp
00565ad5 sub esp, 0x20
00565ad8 push ebx
00565ad9 push esi
00565ada mov esi, ecx
00565adc mov dword ptr [esp + 8], esi
00565ae0 call 0x5655b0 ; ??0?$GlobalSettingsItem@VDebugSettings@RBX@@$1?sDebugSettings@2@3QBDB@RBX@@IAE@XZ
00565ae5 xor ebx, ebx
00565ae7 push 0x8243a0 ; 'Diagnostics'
00565aec lea ecx, [esp + 0x10]
00565af0 mov dword ptr [esp + 0x34], ebx
00565af4 mov dword ptr [esi], 0x82e6e4
00565afa mov dword ptr [esi + 0x10], 0x82e6d8
00565b01 mov dword ptr [esi + 0x14], 0x82e6d0 ; '@AV'
00565b08 mov dword ptr [esi + 0x20], 0x82e6c8
00565b0f mov dword ptr [esi + 0x24], 0x82e6b8
00565b16 mov dword ptr [esi + 0x44], 0x82e6a8
00565b1d mov dword ptr [esi + 0x64], 0x82e698
00565b24 mov dword ptr [esi + 0x84], 0x82e688 ; ' AV'
00565b2e mov dword ptr [esi + 0xa4], 0x82e678
00565b38 mov dword ptr [esi + 0xc4], 0x82e668 ; '0AV'
00565b42 mov byte ptr [esi + 0x130], 1
00565b49 mov byte ptr [esi + 0x131], bl
00565b4f mov byte ptr [esi + 0x133], bl
00565b55 mov dword ptr [esi + 0x134], 1
00565b5f call dword ptr [0x802458] ; MSVCP90!??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z
00565b65 lea eax, [esp + 0xc]
00565b69 push eax
00565b6a mov ecx, esi
00565b6c mov byte ptr [esp + 0x34], 1
00565b71 call 0x55af90 ; func_0055af90
00565b76 lea ecx, [esp + 0xc]
00565b7a mov byte ptr [esp + 0x30], bl
00565b7e call dword ptr [0x802468] ; MSVCP90!??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ
00565b84 mov ecx, dword ptr [esp + 0x28]
00565b88 mov eax, esi
00565b8a pop esi
00565b8b pop ebx
00565b8c mov dword ptr fs:[0], ecx
00565b93 add esp, 0x2c
00565b96 ret
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
0x0055af90: void Instance::setName(const std::string& value)   (defined in AppUnit558_2008Instance.cpp; headers AppUnit558_2008/InstanceDescendantRemoving2008.h, v8xml/XmlElement.h, v8datamodel/MergeBinder2008.h)
## Class header excerpt (GLG3D/RenderDevice.h)
me buffer is complete, or a string in 
        whyIncomplete explaining the problem.
        Potentially slow. */
    bool checkFramebuffer(std::string& whyIncomplete = dummyString) const;

public:

	class DebugSettings {
	public:
		/** 
		Stop rendering after @a primitiveCutoff primitives (i.e., RenderDevice::beginPrimitive or 
		RenderDevice::sendIndices calls) have been processed.  The last primitive rendered before 
		the cutoff will be shown as a wireframe mesh.

        -1 means render all.  Default is -1
		*/
		int				primitiveCutoff;

		/** Forces wireframe mode for all primitives. Default is false. */
		bool			forceWireframe;

        enum Pipeline {
            // Ignore all draw calls
            PIPELINE_NONE,

            // Process vertices but not pixels
            PIPELINE_VERTICES_ONLY,

            // Process full pipeline of vertices and pixels
            PIPELINE_FULL
        };

        /** Default is PIPELINE_FULL */
        Pipeline        pipeline;

        enum Reveal {
            REVEAL_COLOR,
            REVEAL_DEPTH,
            REVEAL_STENCIL,
            REVEAL_ALPHA,
            REVEAL_OVERDRAW
        };

        /** Default is REVEAL_COLOR */
        Reveal          reveal;
	};


	class StatusInfo {
	public:
		uint32			minorStateChangeCount;
		uint32			minorOpenGLStateChangeCount;

		uint32			majorStateChangeCount;
		uint32			majorOpenGLStateChangeCount;

		uint32			pushStateCount;

		uint32			primitiveCount;

		/** Triangles in the last frame */
		uint32			triangleCount;

		/** Amount of time spent in swapbuffers (when large, indicates 
		    that the GPU is blocking the CPU). */
		RealTime		swapbuffersTime;

        /** Inverse of beginframe->endframe time.  Accounts for the frame
            timing of the system as a whole, not just graphics.*/
		float			frameRate;

		/** Exponentially weighted moving average of frame rate */
		float			smoothFrameRate;

		float			triangleRate;		
	};

    // These are abstracted to make it easy to put breakpoints in them
    /**
      State change to RenderDevice.
      Use to update the state change statistics when raw OpenGL calls are made. */
    inline void majStateChange(int inc = 1) {
        mDebugNumMajorStateChanges += inc;
    }

    /** 
      State change to RenderDevice.
     Use to update the state change statistics when raw OpenGL calls are made. */
    inline void minStateChange(int inc = 1) {
        mDebugNumMinorStateChanges += inc;
    }

    /** 
     State change to OpenGL (possibly because of a state change to RenderDevice).
      Use to update the state change statistics when raw OpenGL calls are made. */
    inline void majGLStateChange(int inc = 1) {
        mDebugNumMajorOpenGLStateChanges += inc;
    }

    /** 
      State change to OpenGL (possibly because of a state change to RenderDevice).
      Use to update the state change statistics when raw OpenGL calls are made. */
    inline void minGLStateChange(int inc = 1) {
        mDebugNumMinorOpenGLStateChanges += inc;
    }

    /** Allows the UserInput to find the RenderDevice 
        @deprecated */
    static RenderDevice*        lastRenderDeviceCreated;

    /** Number of RenderDevice state changes.
    
        "OpenGL state changes" are those that forced underlying OpenGL
        state changes; RenderDevice optimizes away redundant state
        changes so many changes will not affect OpenGL. 
        
        Many programs are limited by the number of GL state
        changes; sorting objects in the render pipeline to minimize this 
        can dramatically increase performance.

        Major state changes are texture, shader, camera, and projection changes.
        These are particularly expensive because they can cause cache misses and
        pipeline stalls.  Graphics cards can handle about
        100 of these in real-time. Minor state changes are color, vertex,
        and test changes.  About 2000 of these can be made per frame in real-time.

        One way to locate the code that causes state changes is to put breakpoints
        in RenderDevice::minGLStateChange and RenderDevice::majGLStateChange
        and look at the call stack.

        Zeroed by beginFrame.*/
    uint32 debugNumMajorOpenGLStateChanges() const;
    uint32 debugNumMinorOpenGLStateChanges() const;
    uint32 debugNumMajorStateChanges() const;
    uint32 debugNumMinorStateChanges() const;
    uint32 debugNumPushStateCalls() const;

    RenderDevice();

    ~RenderDevice();


    /**
     Prints a human-readable description of this machine
     to the text output stream.  Either argument may be NULL.
     */
    void describeSystem(
        TextOutput& t);

    inline void describeSystem(
        std::string&        s) {
    
        TextOutput t;
        describeSystem(t);
        t.commitString(s);
    }

    /**
     Checkmarks all RenderDevice state (anything that can be set 
     using RenderDevice methods).

     If you are using some other OpenGL state that is not covered by
     any of the above (e.g., the glReadBuffer and other buffer options),
     you can call glPushAttrib(GL_ALL_ATTRIB_BITS) immediately before 
     pushState to ensure that it is pushed as 
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by king_originala
struct String;

extern "C" {
extern void (__thiscall *string_construct)(String *, const char *);
extern void (__thiscall *string_destroy)(String *);
}

struct String {
    unsigned char storage[28];
    String(const char *text) { string_construct(this, text); }
    ~String() { string_destroy(this); }
};

struct Base {
    unsigned int words[76];
    unsigned char enabled;
    unsigned char flag1;
    unsigned char flag2;
    unsigned char flag3;
    int mode;

    Base();
    ~Base();
    void setName(const String &name);
};

struct S : Base {
    S();
};

S::S()
{
    words[0] = 0x82e6e4;
    words[4] = 0x82e6d8;
    words[5] = 0x82e6d0;
    words[8] = 0x82e6c8;
    words[9] = 0x82e6b8;
    words[17] = 0x82e6a8;
    words[25] = 0x82e698;
    words[33] = 0x82e688;
    words[41] = 0x82e678;
    words[49] = 0x82e668;
    enabled = 1;
    flag1 = 0;
    flag3 = 0;
    mode = 1;
    String name("Diagnostics");
    setName(name);
}

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
// ---- tools/openrbx/Client/App/v8datamodel/DebugSettings.cpp
");
}

} // namespace Reflection

// FUNCTION: WEBSERVICE 0x100b5090
// FUNCTION: ROBLOX 0x0057d040
DebugSettings::DebugSettings()
	: stackTracingEnabled(true), ioEnabled(false), soundWarnings(false), errorReporting(Prompt)
{
	setName("Diagnostics");
}

// FUNCTION: WEBSERVICE 0x100b51f0
void DebugSettings::setShowAnchoredParts(bool value)
{
	if (value != PartInstance::showAnchoredParts) {
		PartInstance::showAnchoredParts = value;
		raisePropertyChanged(prop_AnchoredParts);
	}
}

// FUNCTION: WEBSERVICE 0x100b5220
void DebugSettings::setShowUnalignedParts(bool value)
{
	if (value != PartInstance::showUnalignedParts) {
		PartInstance::showUnalignedParts = value;
		raisePropertyChanged(prop_PartCoordinateFrames);
	}
}

// FUNCTION: WEBSERVICE 0x100b5250
void DebugSettings::setShowPartCoordinateFrames(bool value)
{
	if (value != PartInstance::showPartCoord) {
		PartInstance::showPartCoord = value;
		raisePropertyChanged(prop_PartCoordinateFrames);
	}
}

// FUNCTION: WEBSERVICE 0x100b5280
void DebugSettings::setShowModelCoordinateFrames(bool value)
{
	if (value != ModelInstance::showModelCoord) {
		ModelInstance::showModelCoord = value;
		raisePropertyChanged(prop_ModelCoordinateFrames);
	}
}

// FUNCTION: WEBSERVICE 0x100b52b0
void DebugSettings::setShowWorldCoordinateFrames(bool value)
{
	if (value != Workspace::showWorldCoord) {
		Workspace::showWorldCoord = value;
		raisePropertyChanged(prop_WorldCoordinateFrames);
	}
}

// FUNCTION: WEBSERVICE 0x100b52e0
void DebugSettings::setDisableEnvironmentalThrottle(bool value)
{
	if (value != World::disableEnvironmentalThrottle) {
		World::disableEnvironmentalThrottle = value;
		raisePropertyChanged(prop_DisableEnvironmentalThrottle);
	}
}

// FUNCTION: WEBSERVICE 0x100b5310
void DebugSettings::setValidatingDebug(bool value)
{
	if (value != Debugable::validatingDebug) {
		Debugable::validatingDebug = value;
		raisePropertyChanged(prop_ValidatingDebug);
	}
}

// FUNCTION: WEBSERVICE 0x100b5340
void DebugSettings::setAssertAction(Debugable::AssertAction value)
{
	if (value != Debugable::assertAction) {
		Debugable::assertAction = value;
		raisePropertyChanged(prop_assertAction);
	}
}

// FUNCTION: WEBSERVICE 0x100b5370
void DebugSettings::setErrorReporting(ErrorReporting value)
{
	if (value != errorReporting) {
		errorReporting = value;
		raisePropertyChanged(prop_errorReporting);
	}
}
} // namespace RBX


// ---- tools/rbxgs/Client/App/roc_espeon_aug2007_native_app_workspace_7075b163f138f154.cpp
BX::DebugSettings::soundWarnings, RBX::Reflection::PropertyDescriptor::STANDARD);

namespace RBX
{
	DebugSettings::DebugSettings()
		: stackTracingEnabled(true),
		  ioEnabled(false),
		  soundWarnings(false),
		  errorReporting(Prompt)
	{
		setName("Diagnostics");
	}

	bool DebugSettings::getShowAnchoredParts() const
	{
		return PartInstance::showAnchoredParts;
	}

	bool DebugSettings::getShowAggregation() const
	{
		return Render::AggregateChunk::randomColors;
	}

	bool DebugSettings::getShowUnalignedParts() const
	{
		return PartInstance::showUnalignedParts;
	}

	bool DebugSettings::getHighlightSleepParts() const
	{
		return PartInstance::highlightSleepParts;
	}

	bool DebugSettings::getHighlightAwakeParts() const
	{
		return PartInstance::highlightAwakeParts;
	}

	bool DebugSettings::getShowPartCoordinateFrames() const
	{
		return PartInstance::showPartCoord;
	}

	bool DebugSettings::getShowModelCoordinateFrames() const
	{
		return ModelInstance::showModelCoord;
	}

	bool DebugSettings::getShowWorldCoordinateFrames() const
	{
		return Workspace::showWorldCoord;
	}

	bool DebugSettings::getDisableSleep() const
	{
		return Primitive::disableSleep;
	}

	bool DebugSettings::getDisableEnvironmentalThrottle() const
	{
		return World::disableEnvironmentalThrottle;
	}

	bool DebugSettings::getShowSpanningTree() const
	{
		return PartInstance::showSpanningTree;
	}

	void DebugSettings::setShowAnchoredParts(bool value)
	{
		if (value != PartInstance::showAnchoredParts)
		{
			PartInstance::showAnchoredParts = value;
			raisePropertyChanged(prop_AnchoredParts);
		}
	}

	void DebugSettings::setShowAggregation(bool value)
	{
		if (value != Render::AggregateChunk::randomColors)
		{
			Render::AggregateChunk::randomColors = value;
			raisePropertyChanged(prop_PartCoordinateFrames);
		}
	}

	void DebugSettings::setShowUnalignedParts(bool value)
	{
		if (value != PartInstance::showUnalignedParts)
		{
			PartInstance::showUnalignedParts = value;
			raisePropertyChanged(prop_PartCoordinateFrames);
		}
	}

	void DebugSettings::setHighlightSleepParts(bool value)
	{
		if (value != PartInstance::highlightSleepParts)
		{
			PartInstance::highlightSleepParts = value;
			raisePropertyChanged(prop_PartCoordinateFrames);
		}
	}

	void DebugSettings::setHighlightAwakeParts(bool value)
	{
		if (value != PartInstance::highlightAwakeParts)
		{
			PartInstance::highlightAwakeParts = value;
			raisePropertyChanged(prop_PartCoordinateFrames);
		}
	}

	void DebugSettings::setShowPartCoordinateFrames(bool value)
	{
		if (value != PartInstance::showPartCoord)
		{
			PartInstance::showPartCoord = value;
			raisePropertyChanged(prop_PartCoordinateFrames);
		}
	}

	void DebugSettings::setShowModelCoordinateFrames(bool value)
	{
		if (value != ModelInstance::showModelCoord)
		{
			ModelInstance::showModelCoord = value;
			raisePropertyChanged(prop_ModelCoordinateFrames);
		}
	}

	void DebugSettings::setShowWorldCoordinateFrames(bool value)
	{
		if (value != Workspace::showWorldCoord)
		{
			Workspace::showWorldCoord = value;
			raisePropertyChanged(prop_WorldCoordinateFrames);
		}
	}

	void DebugSettings::setDisableSleep(bool value)
	{
		if (value != Primitive::disableSleep)
		{
			Primitive::disableSleep = value;
			raisePropertyChanged(prop_DisableSleep);
		}
	}

	void DebugSettings::setDisableEnvironmentalThrottle(bool value)
	{
		if (value != World::disableEnvironmentalThrottle)
		{
			World::disableEnvironmentalThrottle = value;
			raisePropertyChanged(prop_DisableEnvironmentalThrottle);
		}
	}

	void DebugSettings::setShowSpanningTree(bool value)
	{
		if (value != P
## A sibling native source (style example)
// DebugSettings.cpp
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNATIVE_DEBUGSETTINGS_PENDING /GS-
// 2008-06 native RBX::DebugSettings (inactive); evidence in native-headers/v8datamodel/DebugSettings.h.
// Verified by tests/record_native_settings_items.py (unit profile: document-swap flags). Bodies that need World::EThrottle
// stay guarded by NATIVE_DEBUGSETTINGS_PENDING and are checked only against a generated header copy (pending-build-only,
// not counted). Remaining blocker: native v8world/World2008.h now declares EThrottle / environmentalThrottle, but this
// unit needs PartInstance::showAnchoredParts etc. and v8datamodel/PartInstance.h includes the donor v8world/World.h
// (class RBX::World redefinition, C2011, when World2008.h is also included); PartInstance.h only needs `class World;`.
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h" // showModelCoord for setShowModelCoordinateFrames (same include as DebugSettingsCoordinateGetters.cpp)
#include "reflection/enumconverter.h"
#include <G3D/format.h>
#include <stdexcept>

#include "../native-headers/AppUnit500/RenderSpecData.h"

namespace RBX
{
	const char sDebugSettings[] = "DebugSettings"; // 0082dfb8

	// Template members the shared headers only declare (same definitions as native-classes/NetworkSettings.cpp).
	template<class C, class D, const char* N>
	FactoryProduct<C, D, N>::FactoryProduct() : D() {}

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::className() { return Name::declare<N>(); }

	template<class C, class D, const char* N>
	const Name& FactoryProduct<C, D, N>::getClassName() const { return className(); }

	template<class C, class D, const char* N>
	DescribedCreatable<C, D, N>::DescribedCreatable()
		: Reflection::Described<C, N, FactoryProduct<C, D, N> >() {}

	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>* GlobalSettingsItem<Class, ClassName>::sing = NULL; // 0096c318

	// 005655b0: the 2008 item names itself after its class and refuses a second instance.
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::GlobalSettingsItem()
	{
		setName(ClassName);
		if (sing)
			throw std::runtime_error(G3D::format("singleton %s already exists", ClassName));
		sing = this;
	}

	// 005640a0 (deleting 00565bd0).
	template<typename Class, const char* ClassName>
	GlobalSettingsItem<Class, ClassName>::~GlobalSettingsItem()
	{
		sing = NULL;
	}

	Reflection::EnumDesc<DebugSettings::ErrorReporting>::EnumDesc()         // 00564a60
		: EnumDescriptor("ErrorReporting", typeid(DebugSettings::ErrorReporting))
	{
		addPair(DebugSettings::DontReport, "DontReport");
		addPair(DebugSettings::Prompt, "Prompt");
		addPair(DebugSettings::Report, "Report");
	}

#ifdef NATIVE_DEBUGSETTINGS_PENDING
	Reflection::EnumDesc<World::EThrottle>::EnumDesc()                      // 00564be0
		: EnumDescriptor("EnviromentalPhysicsThrottle", typeid(World::EThrottle))
	{
		addPair(World::DefaultAuto, "DefaultAuto");
		addPair(World::Disabled, "Disabled");
		addPair(World::Random, "Random");
		addPair(World::Always, "Always");
	}
#endif

	Reflection::EnumDesc<Debugable::AssertAction>::EnumDesc()               // 00564d70
		: EnumDescriptor("AssertAction", typeid(Debugable::AssertAction))
	{
		addPair(Debugable::CrashOnAssert, "CrashOnAssert");
		addPair(Debugable::IgnoreAssert, "IgnoreAssert");
	}

	// Dynamic initializers 007f2c30..007f3200
