// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// INFERRED: HumanoidState has two polymorphic bases (vptrs at +0 and +4); evidence: dtor stores both vptrs.
// INFERRED: ~HumanoidState is out-of-line (0x6435c0), called directly from RunningBase's dtor.
namespace RBX { namespace HUMAN {

struct StateBase0
{
    virtual void f0() {}
};

struct StateBase1
{
    virtual void f1() {}
};

struct HumanoidState : StateBase0, StateBase1
{
    virtual ~HumanoidState();
};

struct RunningBase : HumanoidState
{
    virtual ~RunningBase();
};

RunningBase::~RunningBase()
{
}

}}
