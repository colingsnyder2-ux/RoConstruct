You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: func_0048a7c0 at 0x0048a7c0   (demangled: ?)
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0048a7c0 mov    eax, dword ptr [esp + 4]     
0048a7c4 push   ebx                          
0048a7c5 push   ebp                          
0048a7c6 push   esi                          
0048a7c7 mov    esi, ecx                     
0048a7c9 mov    ebx, dword ptr [esi + 4]     
0048a7cc mov    dword ptr [esi + 4], eax     
0048a7cf test   byte ptr [0x96fb94], 1       
0048a7d6 jne    0x48a7ec                     
0048a7d8 or     dword ptr [0x96fb94], 1      
0048a7df mov    ebp, 0xa                     
0048a7e4 mov    dword ptr [0x96fb90], ebp    
0048a7ea jmp    0x48a7f2                     
0048a7ec mov    ebp, dword ptr [0x96fb90]    
0048a7f2 mov    ecx, dword ptr [esi + 8]     
0048a7f5 push   edi                          
0048a7f6 mov    edi, dword ptr [esi + 4]     
0048a7f9 cmp    edi, ecx                     
0048a7fb jle    0x48a862                     
0048a7fd test   ecx, ecx                     
0048a7ff jne    0x48a807                     
0048a801 mov    dword ptr [esi + 8], eax     
0048a804 push   ebx                          
0048a805 jmp    0x48a886                     
0048a807 cmp    edi, ebp                     
0048a809 jge    0x48a811                     
0048a80b mov    dword ptr [esi + 8], ebp     
0048a80e push   ebx                          
0048a80f jmp    0x48a886                     
0048a811 fld    dword ptr [0x81e380]         
0048a817 mov    eax, ecx                     
0048a819 shl    eax, 4                       
0048a81c cmp    eax, 0x61a80                 
0048a821 jbe    0x48a82d                     
0048a823 fstp   st(0)                        
0048a825 fld    dword ptr [0x81e37c]         
0048a82b jmp    0x48a83c                     
0048a82d cmp    eax, 0xfa00                  
0048a832 jbe    0x48a83c                     
0048a834 fstp   st(0)                        
0048a836 fld    dword ptr [0x81c434]         
0048a83c mov    ebp, ecx                     
0048a83e mov    dword ptr [esp + 0x18], ebp  
0048a842 fimul  dword ptr [esp + 0x18]       
0048a846 call   0x6a17f0                     ; __ftol2_sse
0048a84b sub    eax, ebp                     
0048a84d add    eax, edi                     
0048a84f mov    dword ptr [esi + 8], eax     
0048a852 mov    ecx, dword ptr [0x96fb90]    
0048a858 cmp    eax, ecx                     
0048a85a jge    0x48a85f                     
0048a85c mov    dword ptr [esi + 8], ecx     
0048a85f push   ebx                          
0048a860 jmp    0x48a886                     
0048a862 mov    eax, 0x55555556              
0048a867 imul   ecx                          
0048a869 mov    eax, edx                     
0048a86b shr    eax, 0x1f                    
0048a86e add    eax, edx                     
0048a870 cmp    edi, eax                     
0048a872 jg     0x48a88d                     
0048a874 cmp    byte ptr [esp + 0x18], 0     
0048a879 je     0x48a88d                     
0048a87b cmp    edi, ebp                     
0048a87d jle    0x48a88d                     
0048a87f cmp    edi, ebx                     
0048a881 jl     0x48a885                     
0048a883 mov    edi, ebx                     
0048a885 push   edi                          
0048a886 mov    ecx, esi                     
0048a888 call   0x489aa0                     ; func_00489aa0
0048a88d cmp    ebx, dword ptr [esi + 4]     
0048a890 mov    ecx, ebx                     
0048a892 pop    edi                          
0048a893 jge    0x48a8b8                     
0048a895 fldz                                
0048a897 shl    ebx, 4                       
0048a89a mov    edx, ebx                     
0048a89c mov    eax, dword ptr [esi]         
0048a89e add    eax, edx                     
0048a8a0 je     0x48a8ad                     
0048a8a2 fst    dword ptr [eax]              
0048a8a4 fst    dword ptr [eax + 4]          
0048a8a7 fst    dword ptr [eax + 8]          
0048a8aa fst    dword ptr [eax + 0xc]        
0048a8ad inc    ecx                          
0048a8ae add    edx, 0x10                    
0048a8b1 cmp    ecx, dword ptr [esi + 4]     
0048a8b4 jl     0x48a89c                     
0048a8b6 fstp   st(0)                        
0048a8b8 pop    esi                          
0048a8b9 pop    ebp                          
0048a8ba pop    ebx                          
0048a8bb ret    8                            
## Class header excerpt (none found)

## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// none

