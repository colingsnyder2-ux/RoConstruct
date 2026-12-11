You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_004adb60 at 0x004adb60   (demangled: ?)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
004adb60 push   -1                           
004adb62 push   0x7d463b                     
004adb67 mov    eax, dword ptr fs:[0]        
004adb6d push   eax                          
004adb6e mov    dword ptr fs:[0], esp        
004adb75 sub    esp, 8                       
004adb78 mov    dword ptr [esp], 0           
004adb7f push   0x2e0                        
004adb84 mov    byte ptr [esp + 4], 0        
004adb89 call   dword ptr [0x8028b0]         ; MSVCR90!malloc
004adb8f add    esp, 4                       
004adb92 mov    dword ptr [esp + 4], eax     
004adb96 mov    dword ptr [esp + 0x10], 0    
004adb9e test   eax, eax                     
004adba0 je     0x4adbab                     
004adba2 mov    ecx, eax                     
004adba4 call   0x5e1a40                     ; ??0Lighting@RBX@@QAE@XZ
004adba9 jmp    0x4adbad                     
004adbab xor    eax, eax                     
004adbad mov    ecx, dword ptr [esp]         
004adbb0 push   esi                          
004adbb1 mov    esi, dword ptr [esp + 0x1c]  
004adbb5 push   ecx                          
004adbb6 push   eax                          
004adbb7 mov    ecx, esi                     
004adbb9 mov    dword ptr [esp + 0x1c], 0xffffffff 
004adbc1 call   0x4ad470                     ; ??$?0VScript@RBX@@VDeleter@?$Creatable@VInstance@RBX@@@1@@?$shared_ptr@VScript@RBX@@@boost
004adbc6 mov    ecx, dword ptr [esp + 0xc]   
004adbca mov    eax, esi                     
004adbcc pop    esi                          
004adbcd mov    dword ptr fs:[0], ecx        
004adbd4 add    esp, 0x14                    
004adbd7 ret                                 
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

