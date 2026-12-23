// =============================================================================
// JointStage_onPrimitiveAdded.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/JointStage_onPrimitiveAdded.cpp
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

#include <vector>
#include <set>
#include <map>
#include <intrin.h>
namespace RBX
{
	class Primitive;
	struct Edge;
	struct World;
	struct Kernel;
	struct IStage {
		enum StageType {JOINT_STAGE=0,CLUMP_STAGE=1,KERNEL_STAGE=8};
		virtual ~IStage();
		virtual StageType getStageType()=0;
		virtual void stepWorld(int,int,bool);
		virtual Kernel* getKernel();
		IStage* upstream;
		IStage* downstream;
		IStage* getDownstream(){return downstream;}
	};
	struct IWorldStage:IStage {
		virtual void onEdgeAdded(Edge*);
		virtual void onEdgeRemoving(Edge*);
		virtual int getMetric(int);
		World* world;
		IWorldStage* getDownstreamWS(){return static_cast<IWorldStage*>(getDownstream());}
	};
	struct IPipelined {
		virtual ~IPipelined();
		virtual void putInKernel(Kernel*);
		virtual void removeFromKernel();
		IStage* currentStage;
		bool inPipeline()const{return currentStage!=0;}
		void putInPipeline(IStage*);
		bool downstreamOfStage(IStage* s)const{return currentStage->getStageType()>s->getStageType();}
	};
	class Primitive:public IPipelined {};
	struct Edge:IPipelined {
		virtual int getEdgeType()const=0;
		virtual void setPrimitive(int,Primitive*);
		int edgeState;
		Primitive* prim0;
		Primitive* prim1;
		Edge* next0;
		Edge* next1;
		bool inEdgeList;
		Primitive* getPrimitive(int n)const{return (&prim0)[n];}
		Primitive* otherPrimitive(const Primitive*p)const{return p==prim0?prim1:prim0;}
	};
	struct Joint:Edge {};
	struct ClumpStage:IWorldStage {void onPrimitiveAdded(Primitive*);};
	struct JointStage:IWorldStage {
		typedef std::multimap<Primitive*,Joint*> JointMap;
		std::set<Joint*> incompleteJoints;
		JointMap jointMap;
		virtual ~JointStage();
		virtual StageType getStageType(){return JOINT_STAGE;}
		virtual void onEdgeAdded(Edge*);
		virtual void onEdgeRemoving(Edge*);
		ClumpStage* getClumpStage(){return static_cast<ClumpStage*>(getDownstream());}
		void removeFromList(Joint*j){incompleteJoints.erase(j);}
		void removeFromMap(Joint*,Primitive*);
		void moveEdgeToDownstream(Edge*e){getDownstreamWS()->onEdgeAdded(e);}
		bool edgeHasPrimitivesDownstream(Edge*);
		__forceinline bool exAbove(IStage*current){return current->getStageType()>getStageType();}
		void onPrimitiveAdded(Primitive*);
	};
	static __forceinline IStage* exCurrent(IPipelined*p){_ReadWriteBarrier();return p->currentStage;}
	bool JointStage::edgeHasPrimitivesDownstream(Edge*e){
		Primitive* prim0=e->getPrimitive(0);
		Primitive* prim1=e->getPrimitive(1);
		return prim0->inPipeline()&&prim1->inPipeline()&&exAbove(exCurrent(prim0))&&prim1->downstreamOfStage(this);
	}
	void JointStage::onPrimitiveAdded(Primitive* p)
	{
		p->putInPipeline(this);

		getClumpStage()->onPrimitiveAdded(p);

		std::vector<Joint*> jointsToPush;

		JointMap::iterator pos;

		for (pos = jointMap.lower_bound(p); pos != jointMap.upper_bound(p); ++pos) {
			if (edgeHasPrimitivesDownstream(pos->second)) {
				jointsToPush.push_back(pos->second);
			}
		}

		for (unsigned int i = 0; i < jointsToPush.size(); ++i) {
			Joint* j = jointsToPush[i];

			removeFromList(j);
			removeFromMap(j, j->getPrimitive(0));
			removeFromMap(j, j->getPrimitive(1));

			moveEdgeToDownstream(j);
		}
	}

}
