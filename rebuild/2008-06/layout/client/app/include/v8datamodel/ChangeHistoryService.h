// ChangeHistoryService.h
// Declares ChangeHistoryService.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include "v8tree/Service.h"
#include <boost/signals/connection.hpp>
#include <list>
#include <string>
namespace RBX
{
class HistoryRecord;
namespace Reflection { struct Tuple; }
extern char sChangeHistoryService[];
class ChangeHistoryService : public DescribedCreatable<ChangeHistoryService, Instance, sChangeHistoryService>,
                             public Service {
public:
	Instance* context; // 0058c620: recorded event source; ownership unverified.
	HistoryRecord* current;
	std::list<HistoryRecord*> history;
	std::list<HistoryRecord*>::iterator forward;
	std::list<HistoryRecord*>::iterator backward;
	bool playing;
	bool enabled;
	boost::signals::scoped_connection connectionAdded;
	boost::signals::scoped_connection connectionRemoved;
	boost::signals::scoped_connection connectionChanged;
	ChangeHistoryService();
	virtual ~ChangeHistoryService();
	virtual void onServiceProvider(const ServiceProvider*, const ServiceProvider*);
	virtual void onHistoryAdded(boost::shared_ptr<Instance>);
	virtual void onHistoryRemoving(boost::shared_ptr<Instance>);
	virtual void onHistoryChanged(boost::shared_ptr<Instance>, const Reflection::PropertyDescriptor*);
	void setEnabled(bool);
	void start();
	void commit(const char*);
	void prepare();
	void mergeFirst();
	void reset();
	void unplay();
	void play();
	bool queryUnplay(std::string&, int);
	bool queryPlay(std::string&, int);
	void initializeBase();
	public:
		void setWaypoint(std::string name);   // INFERRED: name from the function's behavior (0058c540)
		// INFERRED: 00589d60, BoundFuncDesc N=0 registration at 007f40b0 pushes string "GetCanUndo" (0x8319a0); result Tuple (reflection.h; RTTI .?AUTuple@Reflection@RBX@@)
		Reflection::Tuple getCanUndo();
		// INFERRED: 00589ed0, BoundFuncDesc N=0 registration at 007f40e0 pushes string "GetCanRedo" (0x8319ac); result Tuple (reflection.h)
		Reflection::Tuple getCanRedo();
};
}
