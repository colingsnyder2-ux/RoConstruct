You are recovering ONE function of the 2008 Roblox client (MSVC 2008, /O2) as native C++ source, matching the original machine code.
Target: ?setDataModel@CRobloxWnd@@QAEXPAX@Z at 0x0045f7b0   (demangled: public: void __thiscall CRobloxWnd::setDataModel(void *))
Rules: output ONE C++ source file in a single ```cpp fenced block, nothing else. First line exactly: // native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
Define ONLY this function (plus file-local helpers it needs). Use only the native headers shown / under rebuild/2008-06/native-headers (include paths relative to native-headers, e.g. "v8datamodel/DataModel.h"); do NOT include tools/rbxgs or native-donor-2007 headers. Never use __emit, byte blobs or inline asm. Mark guesses with a comment starting "// INFERRED:". Match the disassembly's call order, member accesses and control flow; callees are named in the disassembly comments after ';'. Unknown callees (func_XXXXXXXX) and, when the target itself is unnamed (func_XXXXXXXX), the target: use ONE fixed naming convention so separately drafted files link: extern "C" linkage and the name fn_<8 hex digit address> (for example extern "C" void fn_0045b3a0(CRobloxWnd* self);). C linkage makes the symbol independent of the parameter list. For a __thiscall member helper declare it __fastcall with the object pointer first and a dummy int second (ecx, edx): extern "C" int __fastcall fn_0045b3a0(CRobloxWnd* self, int unusedEdx, int arg);. Plain cdecl/stdcall helpers keep their own convention. Never invent other names for unknown callees. A named target (mangled name given above) is defined with its real class-member name instead.
## Annotated 2008 disassembly of the target
0045f7b0 push   -1                           
0045f7b2 mov    eax, dword ptr fs:[0]        
0045f7b8 push   0x7c302c                     
0045f7bd push   eax                          
0045f7be mov    dword ptr fs:[0], esp        
0045f7c5 sub    esp, 0x34                    
0045f7c8 push   ebx                          
0045f7c9 mov    ebx, dword ptr [esp + 0x48]  
0045f7cd push   ebp                          
0045f7ce push   esi                          
0045f7cf mov    esi, ecx                     
0045f7d1 mov    eax, dword ptr [esi + 0x6c]  
0045f7d4 push   edi                          
0045f7d5 cmp    ebx, eax                     
0045f7d7 je     0x45fbb5                     
0045f7dd cmp    dword ptr [esi + 0x70], 0    
0045f7e1 lea    ebp, [esi + 0x70]            
0045f7e4 je     0x45f8d5                     
0045f7ea mov    eax, dword ptr [ebp]         
0045f7ed sub    esp, 8                       
0045f7f0 mov    ecx, esp                     
0045f7f2 mov    dword ptr [ecx], eax         
0045f7f4 mov    eax, dword ptr [ebp + 4]     
0045f7f7 mov    dword ptr [esp + 0x5c], esp  
0045f7fb mov    dword ptr [ecx + 4], eax     
0045f7fe test   eax, eax                     
0045f800 je     0x45f80e                     
0045f802 add    eax, 4                       
0045f805 mov    ecx, 1                       
0045f80a lock xadd dword ptr [eax], ecx         
0045f80e lea    ecx, [esp + 0x18]            
0045f812 call   0x411b40                     ; ??0Lock@DataModel@RBX@@QAE@V?$shared_ptr@$$CBVDataModel@RBX@@@boost@@@Z
0045f817 mov    ecx, dword ptr [esi + 0x64]  
0045f81a lea    edi, [esi + 0x64]            
0045f81d mov    dword ptr [esp + 0x4c], 0    
0045f825 test   ecx, ecx                     
0045f827 je     0x45f837                     
0045f829 push   0                            
0045f82b call   0x55a8f0                     ; ?setParent@Instance@RBX@@QAEXPAV12@@Z
0045f830 mov    ecx, edi                     
0045f832 call   0x456e80                     ; ?reset@?$shared_ptr@VInstance@RBX@@@boost@@QAEXXZ
0045f837 mov    ecx, dword ptr [ebp]         
0045f83a test   ecx, ecx                     
0045f83c je     0x45f851                     
0045f83e call   0x45dce0                     ; func_0045dce0
0045f843 test   eax, eax                     
0045f845 je     0x45f851                     
0045f847 mov    dword ptr [eax + 0x130], 0   
0045f851 mov    edi, dword ptr [esi + 0xa4]  
0045f857 cmp    dword ptr [0x96eff4], edi    
0045f85d je     0x45f871                     
0045f85f mov    edx, dword ptr [edi]         
0045f861 mov    eax, dword ptr [edx + 0x98]  
0045f867 mov    ecx, edi                     
0045f869 call   eax                          
0045f86b mov    dword ptr [0x96eff4], edi    
0045f871 mov    ecx, dword ptr [esi + 0xb0]  
0045f877 test   ecx, ecx                     
0045f879 je     0x45f883                     
0045f87b mov    edx, dword ptr [ecx]         
0045f87d mov    eax, dword ptr [edx]         
0045f87f push   1                            
0045f881 call   eax                          
0045f883 lea    eax, [esi + 0x54]            
0045f886 mov    dword ptr [esi + 0xb0], 0    
0045f890 mov    ecx, dword ptr [esi + 0x78]  
0045f893 lea    edi, [esi + 0x78]            
0045f896 push   eax                          
0045f897 call   0x555830                     ; ?removeRunView@RunService@RBX@@QAEXPAVIRunView@2@@Z
0045f89c mov    eax, dword ptr [esi + 0x84]  
0045f8a2 mov    dword ptr [esi + 0x84], 0    
0045f8ac test   eax, eax                     
0045f8ae je     0x45f8bd                     
0045f8b0 mov    edx, dword ptr [eax + 0x28]  
0045f8b3 lea    ecx, [eax + 0x28]            
0045f8b6 mov    eax, dword ptr [edx + 4]     
0045f8b9 push   1                            
0045f8bb call   eax                          
0045f8bd mov    ecx, edi                     
0045f8bf call   0x456e80                     ; ?reset@?$shared_ptr@VInstance@RBX@@@boost@@QAEXXZ
0045f8c4 lea    ecx, [esp + 0x10]            
0045f8c8 mov    dword ptr [esp + 0x4c], 0xffffffff 
0045f8d0 call   0x5773c0                     ; ??1Lock@DataModel@RBX@@QAE@XZ
0045f8d5 cmp    dword ptr [esi + 0x6c], ebx  
0045f8d8 je     0x45f8f8                     
0045f8da test   ebx, ebx                     
0045f8dc je     0x45f8e6                     
0045f8de mov    ecx, dword ptr [ebx]         
0045f8e0 mov    edx, dword ptr [ecx + 4]     
0045f8e3 push   ebx                          
0045f8e4 call   edx                          
0045f8e6 mov    eax, dword ptr [esi + 0x6c]  
0045f8e9 test   eax, eax                     
0045f8eb je     0x45f8f5                     
0045f8ed mov    ecx, dword ptr [eax]         
0045f8ef mov    edx, dword ptr [ecx + 8]     
0045f8f2 push   eax                          
0045f8f3 call   edx                          
0045f8f5 mov    dword ptr [esi + 0x6c], ebx  
0045f8f8 test   ebx, ebx                     
0045f8fa je     0x45f95f                     
0045f8fc lea    eax, [esp + 0x10]            
0045f900 push   eax                          
0045f901 mov    ecx, ebx                     
0045f903 call   0x46a940                     ; ?getDataModel@CWorkspace@@QAE?AV?$shared_ptr@VDataModel@RBX@@@boost@@XZ
0045f908 mov    ecx, dword ptr [eax]         
0045f90a add    eax, 4                       
0045f90d mov    dword ptr [ebp], ecx         
0045f910 push   eax                          
0045f911 lea    ecx, [ebp + 4]               
0045f914 mov    dword ptr [esp + 0x50], 1    
0045f91c call   0x4025b0                     ; ??4shared_count@detail@boost@@QAEAAV012@ABV012@@Z
0045f921 mov    eax, dword ptr [esp + 0x14]  
0045f925 mov    dword ptr [esp + 0x4c], 0xffffffff 
0045f92d test   eax, eax                     
0045f92f je     0x45f966                     
0045f931 mov    edi, eax                     
0045f933 add    eax, 4                       
0045f936 or     edx, 0xffffffff              
0045f939 lock xadd dword ptr [eax], edx         
0045f93d jne    0x45f966                     
0045f93f mov    eax, dword ptr [edi]         
0045f941 mov    edx, dword ptr [eax + 4]     
0045f944 mov    ecx, edi                     
0045f946 call   edx                          
0045f948 lea    eax, [edi + 8]               
0045f94b or     ecx, 0xffffffff              
0045f94e lock xadd dword ptr [eax], ecx         
0045f952 jne    0x45f966                     
0045f954 mov    edx, dword ptr [edi]         
0045f956 mov    eax, dword ptr [edx + 8]     
0045f959 mov    ecx, edi                     
0045f95b call   eax                          
0045f95d jmp    0x45f966                     
0045f95f mov    ecx, ebp                     
0045f961 call   0x456e80                     ; ?reset@?$shared_ptr@VInstance@RBX@@@boost@@QAEXXZ
0045f966 cmp    dword ptr [ebp], 0           
0045f96a je     0x45fbb5                     
0045f970 mov    edx, dword ptr [ebp]         
0045f973 sub    esp, 8                       
0045f976 mov    ecx, esp                     
0045f978 mov    dword ptr [ecx], edx         
0045f97a mov    eax, dword ptr [ebp + 4]     
0045f97d mov    dword ptr [esp + 0x5c], esp  
0045f981 mov    dword ptr [ecx + 4], eax     
0045f984 test   eax, eax                     
0045f986 je     0x45f994                     
0045f988 add    eax, 4                       
0045f98b mov    ecx, 1                       
0045f990 lock xadd dword ptr [eax], ecx         
0045f994 lea    ecx, [esp + 0x24]            
0045f998 call   0x411b40                     ; ??0Lock@DataModel@RBX@@QAE@V?$shared_ptr@$$CBVDataModel@RBX@@@boost@@@Z
0045f99d cmp    byte ptr [esi + 0x9c], 0     
0045f9a4 mov    ebx, 2                       
0045f9a9 mov    dword ptr [esp + 0x4c], ebx  
0045f9ad jne    0x45f9fb                     
0045f9af push   0x194                        
0045f9b4 call   0x6a0920                     ; func_006a0920
0045f9b9 add    esp, 4                       
0045f9bc mov    dword ptr [esp + 0x54], eax  
0045f9c0 mov    byte ptr [esp + 0x4c], 3     
0045f9c5 test   eax, eax                     
0045f9c7 je     0x45f9d7                     
0045f9c9 mov    edx, dword ptr [ebp]         
0045f9cc push   edx                          
0045f9cd push   esi                          
0045f9ce mov    ecx, eax                     
0045f9d0 call   0x4690f0                     ; func_004690f0
0045f9d5 jmp    0x45f9d9                     
0045f9d7 xor    eax, eax                     
0045f9d9 mov    ecx, dword ptr [esi + 0x84]  
0045f9df mov    byte ptr [esp + 0x4c], 2     
0045f9e4 mov    dword ptr [esi + 0x84], eax  
0045f9ea test   ecx, ecx                     
0045f9ec je     0x45f9fb                     
0045f9ee mov    edx, dword ptr [ecx + 0x28]  
0045f9f1 mov    eax, dword ptr [edx + 4]     
0045f9f4 add    ecx, 0x28                    
0045f9f7 push   1                            
0045f9f9 call   eax                          
0045f9fb mov    ecx, dword ptr [ebp]         
0045f9fe test   ecx, ecx                     
0045fa00 je     0x45fa09                     
0045fa02 call   0x4530f0                     ; ??$create@VRunService@RBX@@@ServiceProvider@RBX@@QBEPAVRunService@1@XZ
0045fa07 jmp    0x45fa0b                     
0045fa09 xor    eax, eax                     
0045fa0b push   eax                          
0045fa0c lea    ecx, [esp + 0x14]            
0045fa10 push   ecx                          
0045fa11 call   0x618a40                     ; ??$shared_from@VPartInstance@RBX@@@RBX@@YA?AV?$shared_ptr@VPartInstance@RBX@@@boost@@PAVPa
0045fa16 add    esp, 8                       
0045fa19 mov    edx, dword ptr [eax]         
0045fa1b add    eax, 4                       
0045fa1e push   eax                          
0045fa1f lea    ecx, [esi + 0x7c]            
0045fa22 mov    byte ptr [esp + 0x50], 4     
0045fa27 mov    dword ptr [esi + 0x78], edx  
0045fa2a call   0x4025b0                     ; ??4shared_count@detail@boost@@QAEAAV012@ABV012@@Z
0045fa2f mov    eax, dword ptr [esp + 0x14]  
0045fa33 mov    byte ptr [esp + 0x4c], 2     
0045fa38 test   eax, eax                     
0045fa3a je     0x45fa68                     
0045fa3c mov    edi, eax                     
0045fa3e add    eax, 4                       
0045fa41 or     ecx, 0xffffffff              
0045fa44 lock xadd dword ptr [eax], ecx         
0045fa48 jne    0x45fa68                     
0045fa4a mov    edx, dword ptr [edi]         
0045fa4c mov    eax, dword ptr [edx + 4]     
0045fa4f mov    ecx, edi                     
0045fa51 call   eax                          
0045fa53 lea    ecx, [edi + 8]               
0045fa56 or     edx, 0xffffffff              
0045fa59 lock xadd dword ptr [ecx], edx         
0045fa5d jne    0x45fa68                     
0045fa5f mov    eax, dword ptr [edi]         
0045fa61 mov    edx, dword ptr [eax + 8]     
0045fa64 mov    ecx, edi                     
0045fa66 call   edx                          
0045fa68 push   0                            
0045fa6a call   0x412d50                     ; ?singleton@?$GlobalSettingsItem@VCRenderSettings@@$1?sRenderSettings@@3PADA@RBX@@SAAAVCRen
0045fa6f mov    ecx, eax                     
0045fa71 call   0x4492d0                     ; func_004492d0
0045fa76 mov    ecx, esi                     
0045fa78 cmp    dword ptr [esi + 0x5c], ebx  
0045fa7b jne    0x45fa84                     
0045fa7d call   0x45d850                     ; func_0045d850
0045fa82 jmp    0x45fa89                     
0045fa84 call   0x45b3a0                     ; func_0045b3a0
0045fa89 mov    eax, dword ptr [esi + 0xb4]  
0045fa8f mov    ecx, dword ptr [esi + 0x84]  
0045fa95 push   eax                          
0045fa96 call   0x5cea00                     ; ?init@UserInputBase@RBX@@QAEXPAVAdorn@2@@Z
0045fa9b fldz                                
0045fa9d mov    eax, dword ptr [esi + 0x54]  
0045faa0 mov    edx, dword ptr [eax + 4]     
0045faa3 lea    edi, [esi + 0x54]            
0045faa6 sub    esp, 8                       
0045faa9 mov    ecx, edi                     
0045faab fstp   qword ptr [esp]              
0045faae call   edx                          
0045fab0 mov    ecx, esi                     
0045fab2 call   0x45c890                     ; func_0045c890
0045fab7 mov    ecx, dword ptr [ebp]         
0045faba test   ecx, ecx                     
0045fabc je     0x45fac5                     
0045fabe call   0x45de20                     ; func_0045de20
0045fac3 jmp    0x45fac7                     
0045fac5 xor    eax, eax                     
0045fac7 mov    ecx, dword ptr [esi + 0x84]  
0045facd mov    dword ptr [eax + 0x130], ecx 
0045fad3 mov    ecx, dword ptr [ebp]         
0045fad6 test   ecx, ecx                     
0045fad8 je     0x45fae3                     
0045fada call   0x458610                     ; func_00458610
0045fadf mov    ebx, eax                     
0045fae1 jmp    0x45fae5                     
0045fae3 xor    ebx, ebx                     
0045fae5 mov    ecx, dword ptr [esi + 0xb0]  
0045faeb mov    eax, dword ptr [ecx]         
0045faed mov    edx, dword ptr [eax + 0x1c]  
0045faf0 call   edx                          
0045faf2 push   eax                          
0045faf3 lea    eax, [esp + 0x14]            
0045faf7 push   eax                          
0045faf8 call   0x45f730                     ; func_0045f730
0045fafd add    esp, 8                       
0045fb00 mov    ecx, dword ptr [eax]         
0045fb02 add    eax, 4                       
0045fb05 mov    dword ptr [esi + 0x64], ecx  
0045fb08 push   eax                          
0045fb09 lea    ecx, [esi + 0x68]            
0045fb0c mov    byte ptr [esp + 0x50], 5     
0045fb11 call   0x4025b0                     ; ??4shared_count@detail@boost@@QAEAAV012@ABV012@@Z
0045fb16 mov    eax, dword ptr [esp + 0x14]  
0045fb1a mov    byte ptr [esp + 0x4c], 2     
0045fb1f test   eax, eax                     
0045fb21 je     0x45fb51                     
0045fb23 mov    ebp, eax                     
0045fb25 add    eax, 4                
## Callee conventions inferred from the disassembly (use these declarations verbatim; change the return/arg types to what the code needs, never the convention or name)
fn_0045dce0: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0045dce0(void* self, int unusedEdx);
fn_006a0920: cdecl (caller pops), 1 arg(s): extern "C" int fn_006a0920(int a1);
fn_004690f0: __thiscall member helper (ecx = object) taking 2 stack arg(s): extern "C" int __fastcall fn_004690f0(void* self, int unusedEdx, int a1, int a2);
fn_004492d0: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_004492d0(void* self, int unusedEdx, int a1);
fn_0045d850: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0045d850(void* self, int unusedEdx);
fn_0045b3a0: cdecl (caller pops), 0 arg(s): extern "C" int fn_0045b3a0(void);
fn_0045c890: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0045c890(void* self, int unusedEdx);
fn_0045de20: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_0045de20(void* self, int unusedEdx);
fn_00458610: __thiscall member helper (ecx = object) taking 0 stack arg(s): extern "C" int __fastcall fn_00458610(void* self, int unusedEdx);
fn_0045f730: cdecl (caller pops), 2 arg(s): extern "C" int fn_0045f730(int a1, int a2);
fn_005ca240: __thiscall member helper (ecx = object) taking 1 stack arg(s): extern "C" int __fastcall fn_005ca240(void* self, int unusedEdx, int a1);
## Class header excerpt (CRobloxView.h)
rom 0045ead0 (finishAttach): dataModel at 0x6c (set by
// setDataModel), gWindow at 0x70 (ServiceProvider this-pointer), adorn at 0xa4
// (virtual method called in finishAttach).
__declspec(align(8)) class CRobloxWnd : public CWnd, public RBX::IRunView, public RBX::IMetric {
public:
    int mode_5c;          // 0045cbf0 selects renderer mode here (3 = RbxGfx)
    int retries_60;       // incremented once after a renderer failure
    void* slots_64_6b[2]; // zeroed by the constructor (0x64 through 0x6b)
    void* dataModel;      // 0x6c, set by setDataModel(void*)
    // INFERRED: 0x70/0x74 is a boost::shared_ptr pair: run (0045bc80) copies both words and bumps the control
    // block count at +4 with lock xadd; finishAttach/handle only test the pointer word.
    boost::shared_ptr<RBX::DataModel> dataModelPtr;   // 0x70
    void* slot_78;        // 0x78, zeroed by the constructor; run/doRender test it and call 005555e0(this+0x54)
    void* slot_7c;        // 0x7c, zeroed by the constructor
    bool flag_80;         // set to 1
    RBX::DxUserInput* userInput;   // 0x84, 0045b5d0 calls setKeyboardWanted(true) (00468050), 0045cba0 updateMouse (00468b20)
    bool flags_88_8b[4];  // 0x88 depends on startup context, 0x8b set to 1
    unsigned unaccessed_8c;    // no constructor write and no read in 53 mined CRobloxWnd methods; size from CRuntimeClass 0xc0
    double pendingThrottle;    // 0x90, ctor loads it from 008199d0, written by AdjustThrottle 0045ba60
    void* source_98;      // 005c43a0 CodeProfiler result
    bool flag_9c;
    void* slot_a0;        // 0xa0
    G3D::GWindow* adorn;  // 0xa4, makeCurrent (vtable +0x98) and deleting dtor (vtable +0x9c) in 0045bde0
    bool flag_a8;
    G3D::RenderDevice* renderDevice;   // 0xac, cleanup 0047c3e0 / ~RenderDevice 0047bec0 in 0045bde0
    void* slot_b0;
    void* slot_b4;
    Ogre::VisualEngine* visualEngine;  // 0xb8, new(0x808) in CRobloxView 0045cc9c (VisualEngine2008.h)
    unsigned unaccessed_bc;    // same evidence as unaccessed_8c
    explicit CRobloxWnd(int);
    void finishAttach();       // 0045ead0
    void windowCommand();      // 0045bf90
    void setDataModel(void*); // 0045f7b0, argument is compared with +0x6c
    // Window message handlers (message map not recovered; names inferred from MFC signatures at the bodies).
    afx_msg void OnSize(UINT, int, int);   // 0045b010, INFERRED name (registry: resize)
    virtual BOOL PreCreateWindow(CREATESTRUCT&);   // 0045b330
    afx_msg void OnSetFocus(CWnd*);        // 0045b5d0, INFERRED name (registry: f(int))
    void handle(int);                      // 0045cba0, 0 = run 0045beb0 then 0045c890, 1 = update the mouse; always ends in CWnd::Default
    void sub_0045beb0();                   // INFERRED placeholder name: restores the window state when flags_88_8b[2] (0x8a) is set; body not recovered
    void sub_0045c890();                   // INFERRED placeholder name: applies pendingThrottle under the shared lock; body not recovered
    void shutdownGraphics();               // 0045bde0, INFERRED name (registry: f(void)): releases renderDevice (0xac) and adorn (0xa4)
    __declspec(noinline) void setActive(bool); // 0070bdf0, shared empty stub (ret 4); called from 004591e0/004593b0
    virtual ~CRobloxWnd(); // 0045fbe0, called out of line from 00459ba0
    // Interface overrides; bodies not recovered here. IRunView vtable 008199e8, IMetric 008199dc.
    virtual void InvalidateRunView();
    virtual void AdjustThrottle(double);
    virtual std::string getMetric(const std::string&) const;
};

// 00432e30 constructs this at View+0x180: one CWnd-derived member, field at +0x54.
class CReflectorWnd : public CWnd {
public:
    void* target_54;
    CReflectorWnd();
    void create(CWnd* parent, const RBX::DataModel* model); // 00432e60
};

class CRobloxView : public VerbBinder<CRobloxView, CView>,
                    public RBX::VerbContainer,
                    public RBX::Listener<RBX::ServiceProvider, RBX::ServiceAdded>,
                    public RBX::Listener<RBX::ServiceProvider, RBX::ServiceRemoving>,
                    public RBX::Listener<RBX::Network::Players, RBX::SuperSafeChanged> {
    DECLARE_DYNCREATE(CRobloxView)
public:
    CRobloxWnd window;        // +0xb0
    boost::shared_ptr<const RBX::DataModel> owner_170;  // pointer and control block, zeroed by its constructor
    CMenu popupMenu;          // +0x178, menu resource 0x67 loaded at construction
    CReflectorWnd reflector;  // +0x180
    CWebToolbox* slot_1d8;    // toolbox pane (RTTI CWebToolbox); not destroyed by 00459ba0, so not owned
    boost::scoped_ptr<RBX::Verb> slot_1dc;       // states 5-9 in 00459ba0, destroyed in reverse order
    boost::scoped_ptr<RBX::Verb> slot_1e0;
    boost::scoped_ptr<RBX::Verb> slot_1e4;
    boost::scoped_ptr<RBX::Verb> slot_1e8;
    boost::scoped_ptr<RBX::Verb> slot_1ec;

    CRobloxView();
    virtual ~CRobloxView(); // 00459ba0, scalar deleting wrapper 00459fb0
    virtual void OnInitialUpdate(); // 0045a4a0
    void bindExisting(UINT, RBX::Verb*);
    void bindName(UINT, const RBX::Name&);
    class CRobloxDoc* RobloxDocument() const { return reinterpret_cast<class CRobloxDoc*>(m_pDocument
## Analog source from the 2007 client/donor (evidence only; the 2008 code differs)
none found
## A sibling native source (style example)
// CRobloxWndActive.cpp
#include "CRobloxView.h"

// Original 0070bdf0 is a shared empty implementation.
void CRobloxWnd::setActive(bool)
{
}

