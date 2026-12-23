// =============================================================================
// WorkspaceStatsNativeUnit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/WorkspaceStatsNativeUnit.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "v8datamodel/Stats.h"
#include "util/Profiling.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
namespace RBX
{
	template<class T> struct statsPtr { T* px; T& operator*() const { return *px; } };
	struct StatsSleepView { char pad[0x1e0]; statsPtr<Profiling::Profiler> p1e0, p1e4, p1e8; };
	template<class T> const T& statsField(const void* p,unsigned offset) {
		return *reinterpret_cast<const T*>(static_cast<const char*>(p)+offset);
	}
	// Receiver views, never allocated. Native inheritance supplies the observed
	// Boost bind closures: World/RunService16B, Workspace24B, Kernel8B.
	class StatsKernelView {public:
		int solverIterations()const;int matrixSize()const;int numBodies()const;int numConnectors()const;int numPoints()const;
		char kpad[0x20]; statsPtr<Profiling::Profiler> profiler;
	};
	struct Heartbeat;struct Stepped;struct RunTransition;enum RunState {StatsRunStatePlaceholder};
	class StatsRunView : public Instance, public Service,
	public Notifier<StatsRunView,Heartbeat>,public Notifier<StatsRunView,Stepped>,
	public Notifier<StatsRunView,RunTransition>,public Notifier<StatsRunView,RunState> {public:
		double physicsCPU()const;double renderCPU()const;double uiCPU()const;double idleCPU()const;
	};
	struct AutoJoin;struct AutoDestroy;
	class StatsWorldView : public Notifier<StatsWorldView,AutoJoin>, public Notifier<StatsWorldView,AutoDestroy> {public:
		float environmentSpeed()const;
		int numPrimitives()const;int numJoints()const;int numContacts()const;
		int getMetric(int)const;int numLinkCalls()const;int numHashNodes()const;int maxBucketSize()const;
		const StatsSleepView* getSleepStage()const;
		const StatsKernelView& getKernel()const;
	};
	class PartInstance;
	class IControllable {public:virtual ~IControllable(){};virtual bool isControllable()const=0;};
	class IPrimaryPart {public:virtual PartInstance* getPrimaryPart()=0;virtual const PartInstance* getPrimaryPartConst()const=0;};
	// The genuine PVInstance base prefix fixes vbptr at134, exactly as the
	// target Workspace callback invoker005a23f0. No complete Workspace layout
	// or object size is claimed; no objects of this view are constructed.
	class StatsWorkspaceView : public Instance,public IControllable,public virtual IPrimaryPart {public:
		double fileTimeTotal()const;double syncHttpTime()const;double xmlTime()const;double joinTime()const;
	};
	double statsFPS(Profiling::CodeProfiler*);
	class WorkspaceStatsItem : public Stats::Item {public:
		WorkspaceStatsItem(const StatsWorkspaceView*,const StatsWorldView*,const StatsRunView*);
	};
	WorkspaceStatsItem::WorkspaceStatsItem(const StatsWorkspaceView* workspace,const StatsWorldView* world,const StatsRunView* runService) {
		setName("Workspace");
		createChildItem<double>("FPS",boost::bind(&statsFPS,statsField<Profiling::CodeProfiler*>(workspace,0x428)));
		createChildItem<float>("Environment Speed %",boost::bind(&StatsWorldView::environmentSpeed,world));
		createChildItem<double>("Physics CPU %",boost::bind(&StatsRunView::physicsCPU,runService));
		createChildItem<double>("Render CPU %",boost::bind(&StatsRunView::renderCPU,runService));
		createChildItem<double>("Ui CPU %",boost::bind(&StatsRunView::uiCPU,runService));
		createChildItem<double>("Idle CPU %",boost::bind(&StatsRunView::idleCPU,runService));
		Stats::Item* pDataModelStep=createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(workspace,0x428));
		Stats::Item* pWorkspaceStep=pDataModelStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(workspace,0x42c));
		Stats::Item* pWorldStep=pWorkspaceStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(world,0xfc));
		pWorldStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(world,0x104));
		pWorldStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(world,0x108));
		pWorldStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(world,0x110));
		pWorldStep->createBoundChildItem(*world->getSleepStage()->p1e4);
		pWorldStep->createBoundChildItem(*world->getSleepStage()->p1e0);
		pWorldStep->createBoundChildItem(*world->getSleepStage()->p1e8);
		pWorldStep->createBoundChildItem(*world->getKernel().profiler);
		pDataModelStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(workspace,0x430));
		pDataModelStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(workspace,0x434));
		pDataModelStep->createBoundChildItem(*statsField<statsPtr<Profiling::Profiler> >(workspace,0x438));
		Stats::Item* w=createChildItem("World");
		w->createChildItem<int>("Primitives",boost::bind(&StatsWorldView::numPrimitives,world));
		w->createChildItem<int>("Joints",boost::bind(&StatsWorldView::numJoints,world));
		w->createChildItem<int>("Contacts",boost::bind(&StatsWorldView::numContacts,world));
		Stats::Item* contacts=createChildItem("Contacts");
		contacts->createChildItem<int>("CtctStageCtcts",boost::bind(&StatsWorldView::getMetric,world,0));
		contacts->createChildItem<int>("SteppingCtcts",boost::bind(&StatsWorldView::getMetric,world,1));
		contacts->createChildItem<int>("TouchingCtcts",boost::bind(&StatsWorldView::getMetric,world,2));
		contacts->createChildItem<int>("MaxTreeDepth",boost::bind(&StatsWorldView::getMetric,world,3));
		contacts->createChildItem<int>("# link(p)",boost::bind(&StatsWorldView::numLinkCalls,world));
		contacts->createChildItem<int>("Hash Nodes Out",boost::bind(&StatsWorldView::numHashNodes,world));
		contacts->createChildItem<int>("Max Bucket Size",boost::bind(&StatsWorldView::maxBucketSize,world));
		Stats::Item* kernelItem=createChildItem("Kernel");
		const StatsKernelView* kernel=&world->getKernel();
		kernelItem->createChildItem<int>("SolverIterations",boost::bind(&StatsKernelView::solverIterations,kernel));
		kernelItem->createChildItem<int>("MatrixSize",boost::bind(&StatsKernelView::matrixSize,kernel));
		kernelItem->createChildItem<int>("Bodies",boost::bind(&StatsKernelView::numBodies,kernel));
		kernelItem->createChildItem<int>("Constraints",boost::bind(&StatsKernelView::numConnectors,kernel));
		kernelItem->createChildItem<int>("Points",boost::bind(&StatsKernelView::numPoints,kernel));
		Stats::Item* file=createChildItem("File Operations");
		file->createChildItem<double>("Total Load Time",boost::bind(&StatsWorkspaceView::fileTimeTotal,workspace));
		file->createChildItem<double>("SyncHttpGet Time",boost::bind(&StatsWorkspaceView::syncHttpTime,workspace));
		file->createChildItem<double>("XML Load Time",boost::bind(&StatsWorkspaceView::xmlTime,workspace));
		file->createChildItem<double>("Join All Time",boost::bind(&StatsWorkspaceView::joinTime,workspace));
	}
	typedef char stats_function_size[sizeof(boost::function0<double>)==32?1:-1];
	typedef char stats_world_pmf[sizeof(int (StatsWorldView::*)()const)==8?1:-1];
	typedef char stats_workspace_pmf[sizeof(double (StatsWorkspaceView::*)()const)==12?1:-1];
}
