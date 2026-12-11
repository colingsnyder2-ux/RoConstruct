You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_005be120 at 0x005be120   (demangled: ?)
Target ABI from its own code: __cdecl (plain ret; caller pops)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
005be120 push -1
005be122 push 0x7d3ec6
005be127 mov eax, dword ptr fs:[0]
005be12d push eax
005be12e mov dword ptr fs:[0], esp
005be135 sub esp, 0xa0
005be13b push 1
005be13d push 3
005be13f lea ecx, [esp + 0x20]
005be143 call dword ptr [0x802428] ; MSVCP90!??0?$basic_stringstream@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@H@Z
005be149 mov eax, dword ptr [esp + 0x18]
005be14d mov eax, dword ptr [eax + 4]
005be150 and dword ptr [esp + eax + 0x28], 0xfffffffe
005be155 mov ecx, dword ptr [esp + 0x18]
005be159 lea eax, [esp + eax + 0x18]
005be15d mov eax, dword ptr [ecx + 4]
005be160 lea eax, [esp + eax + 0x18]
005be164 mov dword ptr [eax + 0x14], 0xa
005be16b mov edx, dword ptr [esp + 0xb0]
005be172 push edx
005be173 lea eax, [esp + 0x24]
005be177 push eax
005be178 mov dword ptr [esp + 0xb0], 0
005be183 call dword ptr [0x802384] ; MSVCP90!??$?6DU?$char_traits@D@std@@V?$allocator@D@1@@std@@YAAAV?$basic_ostream@DU?$char_traits@D@std@@@0@AAV10@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@@Z
005be189 mov ecx, dword ptr [eax]
005be18b mov edx, dword ptr [ecx + 4]
005be18e mov eax, dword ptr [edx + eax + 8]
005be192 add esp, 8
005be195 test al, 6
005be197 jne 0x5be1ff
005be199 lea eax, [esp]
005be19c push eax
005be19d lea ecx, [esp + 0x1c]
005be1a1 call dword ptr [0x802488] ; MSVCP90!??5?$basic_istream@DU?$char_traits@D@std@@@std@@QAEAAV01@AAH@Z
005be1a7 mov ecx, dword ptr [eax]
005be1a9 mov ecx, dword ptr [ecx + 4]
005be1ac mov edx, dword ptr [ecx + eax + 8]
005be1b0 add ecx, eax
005be1b2 and dl, 6
005be1b5 movsx eax, dl
005be1b8 neg eax
005be1ba sbb eax, eax
005be1bc not eax
005be1be test ecx, eax
005be1c0 je 0x5be1ff
005be1c2 lea ecx, [esp + 0x18]
005be1c6 call dword ptr [0x802510] ; MSVCP90!?get@?$basic_istream@DU?$char_traits@D@std@@@std@@QAEHXZ
005be1cc cmp eax, -1
005be1cf jne 0x5be1ff
005be1d1 push esi
005be1d2 mov esi, dword ptr [esp + 4]
005be1d6 lea ecx, [esp + 0x1c]
005be1da mov dword ptr [esp + 0xac], eax
005be1e1 call dword ptr [0x80242c] ; MSVCP90!??_D?$basic_stringstream@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEXXZ
005be1e7 mov ecx, dword ptr [esp + 0xa4]
005be1ee mov eax, esi
005be1f0 pop esi
005be1f1 mov dword ptr fs:[0], ecx
005be1f8 add esp, 0xac
005be1fe ret
005be1ff push 0x80ba34 ; 'bad cast'
005be204 lea ecx, [esp + 8]
005be208 call dword ptr [0x802864] ; MSVCR90!??0bad_cast@std@@QAE@PBD@Z
005be20e mov dword ptr [esp + 4], 0x827224
005be216 mov dword ptr [esp + 0x10], 0x92bef8
005be21e mov dword ptr [esp + 0x14], 0x92bed0
005be226 lea ecx, [esp + 4]
005be22a push ecx
005be22b mov byte ptr [esp + 0xac], 1
005be233 call 0x501890 ; ??$throw_exception@Vbad_lexical_cast@boost@@@boost@@YAXABVbad_lexical_cast@0@@Z
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Callees that already have native C++ definitions (call these real functions through their headers instead of declaring fn_ externs for them)
none
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

