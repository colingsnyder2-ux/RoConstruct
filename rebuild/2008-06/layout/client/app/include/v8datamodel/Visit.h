// Visit.h
// Declares Visit.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)

#pragma once
#include "v8tree/Instance.h"
#include "v8tree/Service.h"
#include "util/boost.hpp"   // worker_thread (pingThread, ping)

namespace RBX
{
	extern char sVisit[];

	class Visit : public DescribedCreatable<Visit, Instance, sVisit>, public Service
	{
	private:
		std::string uploadUrl;
		boost::scoped_ptr<worker_thread> pingThread;

	public:
		Visit();
		virtual ~Visit();
		void setPing(std::string url, int interval);

		void setUploadUrl(std::string value)
		{
			uploadUrl = value;
		}

		std::string getUploadUrl()
		{
			return uploadUrl;
		}

		virtual XmlElement* write()
		{
			return NULL;
		}

	public:
		static worker_thread::work_result ping(std::string url, int interval);
	};
}
