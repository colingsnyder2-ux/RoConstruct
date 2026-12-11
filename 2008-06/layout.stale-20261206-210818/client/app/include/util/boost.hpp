// =============================================================================
// boost.hpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/include/util/boost.hpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#pragma once
#include <boost/shared_ptr.hpp>
#include <boost/noncopyable.hpp>
#include <boost/thread/thread.hpp>
#include <boost/thread/condition.hpp>

namespace RBX
{
	boost::function0<void> background_function(const boost::function0<void>& threadfunc, const char* name);

	class worker_thread : public boost::noncopyable
	{
	public:
		enum work_result
		{
			done,
			more
		};

	private:
		struct data
		{
		public:
			boost::mutex sync;
			boost::condition wakeCondition;
			bool endRequest;

		public:
			//data(const data&);
			data()
				: endRequest(false)
			{
			}
			~data()
			{
			}

		public:
			//data& operator=(const data&);
		};

	private:
		boost::shared_ptr<data> _data;
		boost::thread thread;

	public:
		//worker_thread(const worker_thread&);
		worker_thread(const boost::function0<enum work_result>&, const char*);
	public:
		~worker_thread();

	public:
		void wake();
		void join();
	public:
		//worker_thread& operator=(const worker_thread&);

	private:
		static void threadProc(boost::shared_ptr<data>, const boost::function0<enum work_result>&);
	};
}
