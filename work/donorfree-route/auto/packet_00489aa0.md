You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_00489aa0 at 0x00489aa0   (demangled: ?)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
00489aa0 push   ecx                          
00489aa1 push   ebx                          
00489aa2 push   ebp                          
00489aa3 push   esi                          
00489aa4 push   edi                          
00489aa5 mov    edi, ecx                     
00489aa7 mov    eax, dword ptr [edi + 8]     
00489aaa mov    ebp, dword ptr [edi]         
00489aac shl    eax, 4                       
00489aaf push   0x10                         
00489ab1 push   eax                          
00489ab2 mov    dword ptr [esp + 0x18], ebp  
00489ab6 call   0x508580                     ; ?alignedMalloc@System@G3D@@SAPAXII@Z
00489abb mov    esi, eax                     
00489abd mov    eax, dword ptr [esp + 0x20]  
00489ac1 mov    dword ptr [edi], esi         
00489ac3 mov    edi, dword ptr [edi + 8]     
00489ac6 add    esp, 8                       
00489ac9 cmp    eax, edi                     
00489acb jl     0x489acf                     
00489acd mov    eax, edi                     
00489acf shl    eax, 4                       
00489ad2 add    eax, esi                     
00489ad4 mov    ebx, eax                     
00489ad6 sub    eax, esi                     
00489ad8 add    eax, 0xf                     
00489adb cdq                                 
00489adc and    edx, 0xf                     
00489adf add    eax, edx                     
00489ae1 sar    eax, 4                       
00489ae4 cmp    eax, 4                       
00489ae7 mov    edi, ebp                     
00489ae9 jl     0x489b8c                     
00489aef mov    ecx, edi                     
00489af1 lea    ebp, [ebx - 0x30]            
00489af4 add    ecx, 0x1c                    
00489af7 lea    eax, [esi + 0x2c]            
00489afa lea    ebx, [ebx]                   
00489b00 test   esi, esi                     
00489b02 je     0x489b1a                     
00489b04 fld    dword ptr [edi]              
00489b06 fstp   dword ptr [esi]              
00489b08 fld    dword ptr [ecx - 0x18]       
00489b0b fstp   dword ptr [eax - 0x28]       
00489b0e fld    dword ptr [ecx - 0x14]       
00489b11 fstp   dword ptr [eax - 0x24]       
00489b14 fld    dword ptr [ecx - 0x10]       
00489b17 fstp   dword ptr [eax - 0x20]       
00489b1a lea    edx, [eax - 0x1c]            
00489b1d test   edx, edx                     
00489b1f je     0x489b38                     
00489b21 fld    dword ptr [ecx - 0xc]        
00489b24 fstp   dword ptr [eax - 0x1c]       
00489b27 fld    dword ptr [ecx - 8]          
00489b2a fstp   dword ptr [eax - 0x18]       
00489b2d fld    dword ptr [ecx - 4]          
00489b30 fstp   dword ptr [eax - 0x14]       
00489b33 fld    dword ptr [ecx]              
00489b35 fstp   dword ptr [eax - 0x10]       
00489b38 lea    edx, [eax - 0xc]             
00489b3b test   edx, edx                     
00489b3d je     0x489b56                     
00489b3f fld    dword ptr [ecx + 4]          
00489b42 fstp   dword ptr [eax - 0xc]        
00489b45 fld    dword ptr [ecx + 8]          
00489b48 fstp   dword ptr [eax - 8]          
00489b4b fld    dword ptr [ecx + 0xc]        
00489b4e fstp   dword ptr [eax - 4]          
00489b51 fld    dword ptr [ecx + 0x10]       
00489b54 fstp   dword ptr [eax]              
00489b56 lea    edx, [eax + 4]               
00489b59 test   edx, edx                     
00489b5b je     0x489b74                     
00489b5d fld    dword ptr [ecx + 0x14]       
00489b60 fstp   dword ptr [edx]              
00489b62 fld    dword ptr [ecx + 0x18]       
00489b65 fstp   dword ptr [eax + 8]          
00489b68 fld    dword ptr [ecx + 0x1c]       
00489b6b fstp   dword ptr [eax + 0xc]        
00489b6e fld    dword ptr [ecx + 0x20]       
00489b71 fstp   dword ptr [eax + 0x10]       
00489b74 add    esi, 0x40                    
00489b77 add    edi, 0x40                    
00489b7a add    ecx, 0x40                    
00489b7d add    eax, 0x40                    
00489b80 cmp    esi, ebp                     
00489b82 jl     0x489b00                     
00489b88 mov    ebp, dword ptr [esp + 0x10]  
00489b8c cmp    esi, ebx                     
00489b8e jae    0x489bb4                     
00489b90 test   esi, esi                     
00489b92 je     0x489baa                     
00489b94 fld    dword ptr [edi]              
00489b96 fstp   dword ptr [esi]              
00489b98 fld    dword ptr [edi + 4]          
00489b9b fstp   dword ptr [esi + 4]          
00489b9e fld    dword ptr [edi + 8]          
00489ba1 fstp   dword ptr [esi + 8]          
00489ba4 fld    dword ptr [edi + 0xc]        
00489ba7 fstp   dword ptr [esi + 0xc]        
00489baa add    esi, 0x10                    
00489bad add    edi, 0x10                    
00489bb0 cmp    esi, ebx                     
00489bb2 jb     0x489b90                     
00489bb4 push   ebp                          
00489bb5 call   0x507d20                     ; ?alignedFree@System@G3D@@SAXPAX@Z
00489bba add    esp, 4                       
00489bbd pop    edi                          
00489bbe pop    esi                          
00489bbf pop    ebp                          
00489bc0 pop    ebx                          
00489bc1 pop    ecx                          
00489bc2 ret    4                            
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

