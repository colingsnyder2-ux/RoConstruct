// IMoving.cpp
// Tracks moving objects and puts them to sleep after they stop.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "v8world/IMoving.h"

namespace RBX
{
	IMovingManager::~IMovingManager() {}

	IMoving::IMoving() : iMovingManager(NULL), stepsToSleep(0) {}

	// makeMoving and moved have no out-of-line copy in the image; inlined into notifyMoved / setMovingManager.
	void IMovingManager::moved(IMoving* iMoving)
	{
		moving.insert(iMoving);
	}

	// Ends aggregation and tells the manager the object moved.
	void IMoving::makeMoving()
	{
		onCanAggregateChanged(false);
		if (iMovingManager)
			iMovingManager->moved(this);
	}

	// Wakes a sleeping object and adds it to the moving set.
	void IMoving::notifyMoved(void)
	{
		if (stepsToSleep == 0)
		{
			stepsToSleep = 30;
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				iMovingManager->moving.insert(this);
			}
		}
	}

	IMovingManager::IMovingManager()
	{
		current = moving.end();
	}

	// Removes an object from the moving set while keeping the iterator valid.
	void IMovingManager::remove(IMoving* iMoving)
	{
		if (current != moving.end() && *current == iMoving)
			current = moving.erase(current);
		else
			moving.erase(iMoving);
	}

	// Counts down each moving object and removes those that reached sleep.
	void IMovingManager::onMovingHeartbeat()
	{
		current = moving.begin();
		while (current != moving.end())
		{
			IMoving* iMoving = *current;
			if (iMoving->stepsToSleep > 1)
			{
				iMoving->stepsToSleep--;
				++current;
			}
			else
			{
				iMoving->stepsToSleep = 0;
				iMoving->onCanAggregateChanged(true);
				remove(iMoving);
			}
		}
	}

	// Moves the object from one moving manager to another.
	void IMoving::setMovingManager(IMovingManager* _iMovingManager)
	{
		if (iMovingManager != 0)
		{
			iMovingManager->remove(this);
		}
		iMovingManager = _iMovingManager;
		if (_iMovingManager != 0 && stepsToSleep > 0)
		{
			onCanAggregateChanged(false);
			if (iMovingManager != 0)
			{
				IMoving* m = this;
				iMovingManager->moving.insert(m);
			}
		}
	}
}
