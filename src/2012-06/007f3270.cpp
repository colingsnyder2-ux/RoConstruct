// from server: 100% by Xemicl
// roc-cl: 30729
// roc-flags: /O2 /GS- /EHsc /MD
struct ParentPad { char pad[0x1c]; };
struct Inst { int x; };
struct Parent : ParentPad, Inst { };

void rbx_release(char* p);

struct connection
{
    char* p;
    ~connection() { if (p) rbx_release(p + 5); }
    connection& operator=(const connection&);
};

struct __single_inheritance ER;
struct Fn
{
    void (ER::*f)();
    ER* o;
    Fn(void (ER::*f_)(), ER* o_) : f(f_), o(o_) {}
};

struct Signal { connection connect(const Fn& fn); };
struct Desc { Signal* getSignal(Inst* inst); };

struct ER
{
    void* vtbl;
    int pad4;
    Parent* instance;
    Desc* desc;
    int pad10;
    int pad14;
    connection listenerConnection;
    void onEvent();
    void connectSignalListener();
};

void ER::connectSignalListener()
{
    listenerConnection = desc->getSignal(instance)->connect(Fn(&ER::onEvent, this));
}