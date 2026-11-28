You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00554ed0 at 0x00554ed0   (demangled: ?)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00554ed0 push   -1                           
00554ed2 push   0x7cdd58                     
00554ed7 mov    eax, dword ptr fs:[0]        
00554edd push   eax                          
00554ede mov    dword ptr fs:[0], esp        
00554ee5 sub    esp, 0x20                    
00554ee8 push   ebx                          
00554ee9 push   esi                          
00554eea push   edi                          
00554eeb mov    esi, ecx                     
00554eed call   0x5f2000                     ; ?getRealTime@RBX@@YANXZ
00554ef2 fstp   qword ptr [esp + 0x14]       
00554ef6 lea    eax, [esp + 0x1c]            
00554efa push   1                            
00554efc push   eax                          
00554efd call   0x5a6b40                     ; ?xtime_get@boost@@YAHPAUxtime@1@H@Z
00554f02 add    esp, 8                       
00554f05 add    dword ptr [esp + 0x1c], 1    
00554f0a lea    edi, [esi + 0x240]           
00554f10 mov    ebx, 0                       
00554f15 adc    dword ptr [esp + 0x20], ebx  
00554f19 mov    ecx, edi                     
00554f1b mov    dword ptr [esp + 0xc], edi   
00554f1f call   0x594ce0                     ; ?do_lock@mutex@boost@@AAEXXZ
00554f24 mov    byte ptr [esp + 0x10], 1     
00554f29 mov    dword ptr [esp + 0x34], ebx  
00554f2d cmp    dword ptr [esi + 0x2a8], ebx 
00554f33 je     0x554f4e                     
00554f35 lea    ecx, [esp + 0x1c]            
00554f39 push   ecx                          
00554f3a lea    edx, [esp + 0x10]            
00554f3e push   edx                          
00554f3f lea    ecx, [esi + 0x24c]           
00554f45 call   0x554c30                     ; ??$timed_wait@V?$scoped_lock@Vmutex@boost@@@thread@detail@boost@@@condition@boost@@QAE_NAA
00554f4a test   al, al                       
00554f4c je     0x554f50                     
00554f4e mov    bl, 1                        
00554f50 call   0x5f2000                     ; ?getRealTime@RBX@@YANXZ
00554f55 fsub   qword ptr [esp + 0x14]       
00554f59 mov    ecx, edi                     
00554f5b mov    dword ptr [esp + 0x34], 0xffffffff 
00554f63 fstp   qword ptr [esi + 0x1d0]      
00554f69 call   0x594d00                     ; ?do_unlock@mutex@boost@@AAEXXZ
00554f6e mov    ecx, dword ptr [esp + 0x2c]  
00554f72 pop    edi                          
00554f73 pop    esi                          
00554f74 mov    al, bl                       
00554f76 pop    ebx                          
00554f77 mov    dword ptr fs:[0], ecx        
00554f7e add    esp, 0x2c                    
00554f81 ret                                 
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
none (all callees are named)
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

