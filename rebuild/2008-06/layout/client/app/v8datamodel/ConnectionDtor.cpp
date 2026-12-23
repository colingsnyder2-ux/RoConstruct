// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <intrin.h>
#define Connection Connection_00595370
#define SharedCount SharedCount_00595370
#define CountBase CountBase_00595370

struct CountBase
{
	virtual void unused();
	virtual void dispose();
	virtual void destroy();
	long use_count;
	long weak_count;
};

struct SharedCount
{
	CountBase* pi;

	~SharedCount()
	{
		CountBase* p = pi;
		if (p)
		{
			if (_InterlockedDecrement(&p->use_count) == 0)
			{
				p->dispose();
				if (_InterlockedDecrement(&p->weak_count) == 0)
					p->destroy();
			}
		}
	}
};

struct Connection
{
	int reserved[2]; // INFERRED: 8 bytes before the count (offset of count is 8 in the exe)
	SharedCount count;
	bool controlling;
	void disconnect();
	~Connection();
};

Connection::~Connection()
{
	if (controlling)
		disconnect();
}
