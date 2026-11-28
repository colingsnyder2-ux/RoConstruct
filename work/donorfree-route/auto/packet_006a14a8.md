You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?GetTopLevelFrame@CWnd@@QBEPAVCFrameWnd@@XZ at 0x006a14a8   (demangled: public: class CFrameWnd * __thiscall CWnd::GetTopLevelFrame(void)const )
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
006a14a8 jmp    dword ptr [0x803730]         ; mfc90!#4040
006a14ae jmp    dword ptr [0x803734]         ; mfc90!#5304
006a14b4 jmp    dword ptr [0x803738]         ; mfc90!#5654
006a14ba jmp    dword ptr [0x8028c0]         ; MSVCR90!free
006a14c0 jmp    dword ptr [0x8028bc]         ; MSVCR90!__CxxFrameHandler3
006a14c6 mov    edi, edi                     
006a14c8 push   ebp                          
006a14c9 mov    ebp, esp                     
006a14cb test   byte ptr [ebp + 8], 2        
006a14cf push   edi                          
006a14d0 mov    edi, ecx                     
006a14d2 je     0x6a14f9                     
006a14d4 push   esi                          
006a14d5 push   0x6a252e                     
006a14da lea    esi, [edi - 4]               
006a14dd push   dword ptr [esi]              
006a14df push   0xc                          
006a14e1 push   edi                          
006a14e2 call   0x6a165b                     ; ??_M@YGXPAXIHP6EX0@Z@Z
006a14e7 test   byte ptr [ebp + 8], 1        
006a14eb je     0x6a14f4                     
006a14ed push   esi                          
006a14ee call   0x6a067a                     ; ??3@YAXPAX@Z
006a14f3 pop    ecx                          
006a14f4 mov    eax, esi                     
006a14f6 pop    esi                          
006a14f7 jmp    0x6a150d                     
006a14f9 call   0x6a252e                     ; func_006a252e
006a14fe test   byte ptr [ebp + 8], 1        
006a1502 je     0x6a150b                     
006a1504 push   edi                          
006a1505 call   0x6a067a                     ; ??3@YAXPAX@Z
006a150a pop    ecx                          
006a150b mov    eax, edi                     
006a150d pop    edi                          
006a150e pop    ebp                          
006a150f ret    4                            
006a1512 jmp    dword ptr [0x8028a8]         ; MSVCR90!_except_handler3
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_006a252e: stdcall (callee pops 4), 1 arg(s): extern "C" int __stdcall fn_006a252e(int a1);
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

