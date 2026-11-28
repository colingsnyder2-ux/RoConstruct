You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?AddRef@CXTDropSource@@UAGKXZ at 0x0040faf0   (demangled: public: virtual unsigned long __stdcall CXTDropSource::AddRef(void))
Target ABI from its own code: __stdcall, 1 argument dword(s) (ret 4)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0040faf0 mov eax, dword ptr [esp + 4]
0040faf4 inc dword ptr [eax + 4]
0040faf7 mov eax, dword ptr [eax + 4]
0040fafa ret 4
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## LIBRARY FUNCTION: this target is vendor code from xtp-11.2.2 Source/Controls/XTDropSource.cpp, real name ?AddRef@CXTDropSource@@UAGKXZ. Reproduce that vendor implementation (same statements, same inlining) as this function.
```cpp

	*ppReturn = 0;
	if (IsEqualGUID(riid, IID_IUnknown))
	{
		*ppReturn = this;
	}
	else if (IsEqualGUID(riid, IID_IDropSource))
	{
		*ppReturn = (IDropSource*)this;
	}
	if (*ppReturn)
	{
		(*(LPUNKNOWN*)ppReturn)->AddRef();
		return ((HRESULT)0L);
	}
	return ((HRESULT)0x80004002L);
}
ULONG __stdcall CXTDropSource::AddRef()
{
	return ++m_uiRefCount;
}
ULONG __stdcall CXTDropSource::Release()
{
	if (--m_uiRefCount == 0)
	{
		delete this;
		return 0;
	}
	return m_uiRefCount;
}
HRESULT __stdcall CXTDropSource::QueryContinueDrag(BOOL bEsc, DWORD dwKeyState)
{
	if (bEsc)
	{
		return ((HRESULT)0x00040101L);
	}
	if ((dwKeyState & 0x0001) == 0x0000)
	{
		return ((HRESULT)0x00040100L);
	}
	return ((HRESULT)0L);
}
HRESULT __stdcall CXTDropSource::GiveFeedback(DWORD)
{
	return ((HRESULT)0x00040102L);
}
```
## START FROM THIS: server-verified 100%% byte-exact 2008 codegen analog of THIS function
Its statements, local variables, types/sizes, inline expansions and control flow are what make the bytes match: keep them exactly. Its helper functions, globals and structs are INVENTED names: replace each called helper with the callee at the same position in the disassembly call order (its real C++ name when the disassembly comment names it, else fn_<8 hex address> with the convention shown below), each global with its real native name or extern g_<8 hex address>, and keep struct member offsets. Do not restructure anything else.
```cpp
// from server: 100% by auto
// roc 2008-06 0040faf0  unit: VCWorkspace::?$CComAggObject  size: 13 bytes
// Make this compile to the exact bytes below, then: roc check 2008-06 0040faf0
//
// 0040faf0  8b442404             mov eax, dword ptr [esp + 4]
// 0040faf4  ff4004               inc dword ptr [eax + 4]
// 0040faf7  8b4004               mov eax, dword ptr [eax + 4]
// 0040fafa  c20400               ret 4
// library xtp-11.2.2/Source\Controls\XTDropSource.cpp (function ?AddRef@CXTDropSource@@UAGKXZ)

// roc-lang: cpp
// roc-cl: 30729
// roc-flags: /O2 /GS- /MD
// roc-lib: xtp-11.2.2 Source/Controls/XTDropSource.cpp

```
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

