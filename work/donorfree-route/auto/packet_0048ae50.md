You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0048ae50 at 0x0048ae50   (demangled: ?)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0048ae50 sub    esp, 0x10                    
0048ae53 push   edi                          
0048ae54 mov    edi, ecx                     
0048ae56 mov    eax, dword ptr [edi + 4]     
0048ae59 cmp    eax, dword ptr [edi + 8]     
0048ae5c jge    0x48ae89                     
0048ae5e shl    eax, 4                       
0048ae61 add    eax, dword ptr [edi]         
0048ae63 je     0x48ae7f                     
0048ae65 mov    ecx, dword ptr [esp + 0x18]  
0048ae69 fld    dword ptr [ecx]              
0048ae6b fstp   dword ptr [eax]              
0048ae6d fld    dword ptr [ecx + 4]          
0048ae70 fstp   dword ptr [eax + 4]          
0048ae73 fld    dword ptr [ecx + 8]          
0048ae76 fstp   dword ptr [eax + 8]          
0048ae79 fld    dword ptr [ecx + 0xc]        
0048ae7c fstp   dword ptr [eax + 0xc]        
0048ae7f inc    dword ptr [edi + 4]          
0048ae82 pop    edi                          
0048ae83 add    esp, 0x10                    
0048ae86 ret    4                            
0048ae89 mov    ecx, dword ptr [edi]         
0048ae8b push   esi                          
0048ae8c mov    esi, dword ptr [esp + 0x1c]  
0048ae90 cmp    esi, ecx                     
0048ae92 jb     0x48aece                     
0048ae94 mov    edx, eax                     
0048ae96 shl    edx, 4                       
0048ae99 add    edx, ecx                     
0048ae9b cmp    esi, edx                     
0048ae9d jae    0x48aece                     
0048ae9f fld    dword ptr [esi]              
0048aea1 lea    eax, [esp + 8]               
0048aea5 fstp   dword ptr [esp + 8]          
0048aea9 push   eax                          
0048aeaa fld    dword ptr [esi + 4]          
0048aead mov    ecx, edi                     
0048aeaf fstp   dword ptr [esp + 0x10]       
0048aeb3 fld    dword ptr [esi + 8]          
0048aeb6 fstp   dword ptr [esp + 0x14]       
0048aeba fld    dword ptr [esi + 0xc]        
0048aebd fstp   dword ptr [esp + 0x18]       
0048aec1 call   0x48ae50                     ; func_0048ae50
0048aec6 pop    esi                          
0048aec7 pop    edi                          
0048aec8 add    esp, 0x10                    
0048aecb ret    4                            
0048aece push   0                            
0048aed0 inc    eax                          
0048aed1 push   eax                          
0048aed2 mov    ecx, edi                     
0048aed4 call   0x48a7c0                     ; func_0048a7c0
0048aed9 fld    dword ptr [esi]              
0048aedb mov    ecx, dword ptr [edi + 4]     
0048aede mov    edx, dword ptr [edi]         
0048aee0 shl    ecx, 4                       
0048aee3 fstp   dword ptr [ecx + edx - 0x10] 
0048aee7 lea    eax, [ecx + edx - 0x10]      
0048aeeb fld    dword ptr [esi + 4]          
0048aeee fstp   dword ptr [eax + 4]          
0048aef1 fld    dword ptr [esi + 8]          
0048aef4 fstp   dword ptr [eax + 8]          
0048aef7 fld    dword ptr [esi + 0xc]        
0048aefa pop    esi                          
0048aefb fstp   dword ptr [eax + 0xc]        
0048aefe pop    edi                          
0048aeff add    esp, 0x10                    
0048af02 ret    4                            
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

