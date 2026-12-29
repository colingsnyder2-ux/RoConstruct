// RunStateOwner.cpp
// RunService: the simulation thread, run/pause state, heartbeat and view synchronization.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
#include "util/RealTime.h"
#include "GlobalSettingsValues.h"
#include "reflection/signal.inl"
#include <boost/thread/xtime.hpp>

namespace RBX
{
	extern const char sRunService[] = "RunService";

	boost::function0<void> background_function(
	    const boost::function0<void>& threadfunc, const char* name, int priority);

	// Starts the run thread for the data model.
	void RunService::start()
	{
		boost::shared_ptr<DataModel> dataModel = shared_from(dynamic_cast<DataModel*>(getParent()));
		runThread.reset(new boost::thread(
		    background_function(boost::bind(&RunService::runProc, shared_from(this), dataModel), "rbx_runProc", -1)));
	}

	RunService::RunService()
	    : framePeriod(1.0f / 30.0f),
	      runState(RS_NORMAL),
	      elapsedGameTime(0.0),
	      physicsTime(0.0),
	      renderTime(0.0),
	      uiTime(0.0),
	      pendingUiTime(0.0),
	      invalidRunViewCount(0),
	      stopRequested(false)
	{
		setName("Run Service");
		stopwatch.tick();
	}

	RunService::~RunService()
	{
		stopwatch.tock();
	}

	void RunService::enqueueTask(boost::function<void()> task)
	{
		boost::mutex::scoped_lock lock(taskMutex);
		tasks.push_back(task);
	}

	// Runs queued tasks until the queue is empty.
	void RunService::drainTasks()
	{
		while (true)
		{
			boost::function<void()> item;
			{
				boost::mutex::scoped_lock lock(taskMutex);
				if (tasks.empty())
					return;
				item = tasks.front();
				tasks.pop_front();
			}
			try
			{
				item();
			}
			catch (std::exception& e)
			{
				StandardOut::singleton()->print(MESSAGE_ERROR, "%s", e.what());
			}
		}
	}

	// Asks the run thread to stop when the service leaves the tree.
	void RunService::onAncestorChanged(const AncestorChanged&)
	{
		if (!getParent())
		{
			stopRequested = true;
			stateChangedCondition.notify_all();
		}
	}

	// Changes run state, allowing only valid transitions.
	__declspec(noinline) void RunService::setRunState(RunState next)
	{
		if (next == RS_RUNNING)
		{
			if (runState != RS_NORMAL && runState != RS_PAUSED)
				return;
		}
		else if (next == RS_PAUSED)
		{
			if (runState != RS_RUNNING)
				return;
		}
		else if (next == RS_NORMAL)
		{
			elapsedGameTime = 0.0;
		}
		RunState old = runState;
		if (old != next)
		{
			runState = next;
			Notifier<RunService, RunState>::raise(next);
			Notifier<RunService, RunTransition>::raise(RunTransition(old, next));
		}
	}

	// Marks all views as needing a redraw.
	void RunService::invalidateRunViews()
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount != 0)
			return;
		invalidRunViewCount = views.size();
		if (invalidRunViewCount > 0)
		{
			for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			{
				it->first->InvalidateRunView();
				it->second = false;
			}
			runViewsDoneCondition.notify_all();
		}
	}

	// Records that a view has redrawn and wakes the run thread when all have.
	void RunService::runViewValid(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		if (invalidRunViewCount == 0)
			return;
		std::map<IRunView*, bool>::iterator it = views.find(view);
		if (it != views.end())
		{
			if (!(*it).second)
			{
				--invalidRunViewCount;
				it->second = true;
			}
		}
		if (invalidRunViewCount == 0)
			runViewsDoneCondition.notify_all();
	}

	void RunService::addRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		views[view] = true;
	}

	// Counts the view as done, then forgets it.
	void RunService::removeRunView(IRunView* view)
	{
		boost::mutex::scoped_lock guard(viewMutex);
		runViewValid(view);
		views.erase(view);
	}

	// Run thread loop: steps the data model, raises events and paces to the frame rate.
	void RunService::runProc(boost::shared_ptr<DataModel> dataModel)
	{
		double throttle = 0.0;
		double desiredTime = getRealTime();
		while (true)
		{
			if (throttleAt30Fps)
				desiredTime = std::max(desiredTime, getRealTime() - framePeriod) + framePeriod;
			else
				desiredTime = getRealTime();
			if (stopRequested)
				return;
			stepDataModel(dataModel);
			if (stopRequested)
				return;
			waitForRunViews();
			if (stopRequested)
				return;
			throttle = (desiredTime - getRealTime() + throttle) * 0.5;
			adjustThrottle(throttle);
			if (throttle > 0.0)
				sleepFor(throttle);
			if (stopRequested)
				return;
			stopwatch.tock();
			stopwatch.tick();
			uiTime = pendingUiTime;
			pendingUiTime = 0.0;
		}
	}

	// RunService::adjustThrottle (INFERRED name, no original symbol).
	void RunService::adjustThrottle(double throttle)
	{
		boost::mutex::scoped_lock lock(viewMutex);
		for (std::map<IRunView*, bool>::iterator it = views.begin(); it != views.end(); ++it)
			it->first->AdjustThrottle(throttle);
	}

	// Runs queued tasks and raises Heartbeat.
	void RunService::raiseHeartbeat(float step)
	{
		drainTasks();
		Notifier<RunService, Heartbeat>::raise(Heartbeat(gameTime(), step));
		event_Heartbeat.fire(this, step);
	}

	// Steps the data model under its lock and times the physics.
	void RunService::stepDataModel(boost::shared_ptr<DataModel> dataModel)
	{
		double start = getRealTime();
		DataModel::Lock lock(dataModel);
		dataModel->step(framePeriod);
		physicsTime = getRealTime() - start;
	}

	// Waits up to a second for all views to redraw.
	bool RunService::waitForRunViews()
	{
		double start = getRealTime();
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.sec += 1;
		bool result = false;
		boost::mutex::scoped_lock lock(runMutex);
		if (invalidRunViewCount == 0 || runViewsDoneCondition.timed_wait(lock, xt))
			result = true;
		renderTime = getRealTime() - start;
		return result;
	}

	// Sleeps for the throttle time, or until the run state changes.
	void RunService::sleepFor(double throttle)
	{
		double zero = 0.0;
		const double& t = (zero > throttle) ? zero : throttle;
		throttle = t;
		boost::xtime xt;
		boost::xtime_get(&xt, 1);
		xt.nsec += (int)(throttle * 1000000000.0); // INFERRED: scale from the 00554e10 asm
		boost::mutex::scoped_lock lock(runMutex);
		stateChangedCondition.timed_wait(lock, xt);
	}

	double RunService::getPhysicsCpuPercent() const
	{
		return (1.0 / framePeriod) * physicsTime * 100.0;
	}

	double RunService::getRenderCpuPercent() const
	{
		return (1.0 / framePeriod) * renderTime * 100.0;
	}

	double RunService::getUiCpuPercent() const
	{
		return (1.0 / framePeriod) * uiTime * 100.0;
	}

	// Advances game time and raises Stepped.
	void RunService::raiseStepped(float step)
	{
		float time = static_cast<float>(elapsedGameTime += step);
		Notifier<RunService, Stepped>::raise(Stepped(time, step));
		event_Stepped.fire(this, time, step);
	}

	void RunService::requestStop()
	{
		stopRequested = true;
		stateChangedCondition.notify_all();
	}

	void RunService::stop()
	{
		if (runThread)
			runThread->join();
	}

	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Run(
	    &RunService::run, "Run", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Pause(
	    &RunService::pause, "Pause", Reflection::FunctionDescriptor::AnyCaller);
	static Reflection::BoundFuncDesc<RunService, void(), 0> func_Reset(
	    &RunService::reset, "Reset", Reflection::FunctionDescriptor::AnyCaller);
	// INFERRED: 0x7f2830 is the RunStateOwner.cpp initializer of the single exported RunService::event_Heartbeat
	// (object 00973b40, ctor 00556960,
	Reflection::SignalDesc<RunService, void(float)> RunService::event_Heartbeat("Heartbeat", "interval");
	Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");
}

// INFERRED: VS2008 rejects an explicit ctor instantiation (C2770); this unreferenced helper instantiates it implicitly.

#include "util/IRenderable.h"
#include "v8world/SpatialHash.h"

void RBX::SpatialHash::doStats() const {}

namespace RBX
{
	// Asserts the object was removed from its bucket before destruction.
	IRenderable::~IRenderable()
	{
		RBXASSERT(index2d == -1);
		RBXASSERT(index3d == -1);
		RBXASSERT(bucket == NULL);
	}

	void IRenderable::shouldRenderSetDirty()
	{
		if (bucket)
			bucket->recomputeShouldRender(this);
	}

	IRenderableBucket::~IRenderableBucket()
	{
		RBXASSERT(renderable2ds.empty());
		RBXASSERT(renderable3ds.empty());
	}

	// Attaches the object to this bucket and files it in the draw lists.
	void IRenderableBucket::onAdded(IRenderable* iR)
	{
		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
		RBXASSERT(iR->bucket == NULL);

		iR->bucket = this;
		recomputeShouldRender(iR);
	}

	// Removes the object from the draw lists and detaches it from the bucket.
	void IRenderableBucket::onRemoving(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->index2d >= 0)
			renderable2ds.fastRemove(iR);

		if (iR->index3d >= 0)
			renderable3ds.fastRemove(iR);

		iR->bucket = NULL;

		RBXASSERT(iR->index2d == -1);
		RBXASSERT(iR->index3d == -1);
	}

	// Adds or removes the object from the 2D and 3D lists to match what it wants drawn.
	void IRenderableBucket::recomputeShouldRender(IRenderable* iR)
	{
		RBXASSERT(iR->bucket == this);

		if (iR->shouldRender2d())
		{
			if (iR->index2d < 0)
				renderable2ds.fastAppend(iR);
		}
		else if (iR->index2d >= 0)
		{
			renderable2ds.fastRemove(iR);
		}

		if (iR->shouldRender3dAdorn())
		{
			if (iR->index3d < 0)
				renderable3ds.fastAppend(iR);
		}
		else if (iR->index3d >= 0)
		{
			renderable3ds.fastRemove(iR);
		}
	}

	void IRenderableBucket::render2dItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable2ds.size(); ++i)
			renderable2ds[i]->render2d(adorn);
	}

	void IRenderableBucket::render3dAdornItems(Adorn* adorn)
	{
		for (int i = 0; i < renderable3ds.size(); ++i)
			renderable3ds[i]->render3dAdorn(adorn);
	}
}

#include "util/standardout.h"
#include "util/Log.h"
#include <G3D/format.h>

namespace RBX
{
	void StandardOut::print(MessageType type, const std::exception& exp)
	{
		print(type, exp.what());
	}

	// Runs a function and logs any standard exception, optionally rethrowing it.
	void StandardOut::print_exception(const boost::function0<void>& f, MessageType type, bool rethrow)
	{
		try
		{
			f();
		}
		catch (std::exception& ex)
		{
			singleton()->print(type, ex);

			if (rethrow)
				throw;
		}
	}

	boost::shared_ptr<StandardOut> StandardOut::singleton()
	{
		static boost::shared_ptr<StandardOut> standardOut(new StandardOut());
		return standardOut;
	}

	StandardOut::StandardOut() {}

	// Formats a message and writes it to the log at the matching severity.
	void StandardOut::print(MessageType type, const char* format, ...)
	{
		va_list argsList;
		va_start(argsList, format);
		std::string message = G3D::vformat(format, argsList);
		va_end(argsList);

		if (Log::current())
		{
			if (type == MESSAGE_ERROR)
				Log::current()->writeEntry(Log::Error, message.c_str());
			else if (type == MESSAGE_WARNING)
				Log::current()->writeEntry(Log::Warning, message.c_str());
			else if (type == MESSAGE_INFO)
				Log::current()->writeEntry(Log::Information, message.c_str());
		}

		if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
		{
			boost::mutex::scoped_lock lock(sync);
			if (Notifier<StandardOut, StandardOutMessage>::hasListeners())
				Notifier<StandardOut, StandardOutMessage>::raise(StandardOutMessage(type, message.c_str()));
		}
	}
}

#include "script/LuaEnumBridge.h"

namespace RBX
{
	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised
}

#include "util/Utilities.h"
#include <boost/lexical_cast.hpp>

namespace RBX
{
	template<>
	std::string StringConverter<bool>::convertToString(const bool& value)
	{
		return value ? "true" : "false";
	}

	// Parses true or false in the common capitalisations.
	template<>
	bool StringConverter<bool>::convertToValue(const std::string& text, bool& value)
	{
		if (text == "true" || text == "True" || text == "TRUE")
		{
			value = true;
			return true;
		}
		if (text == "false" || text == "False" || text == "FALSE")
		{
			value = false;
			return true;
		}
		return false;
	}

	// Formats an int as text.
	template<>
	std::string StringConverter<int>::convertToString(const int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%d", value);
		return buffer;
	}

	// Formats an unsigned int as text.
	template<>
	std::string StringConverter<unsigned int>::convertToString(const unsigned int& value)
	{
		char buffer[16];
		_snprintf(buffer, 16, "%u", value);
		return buffer;
	}

	// Parses an unsigned int, returning false on bad input.
	template<>
	bool StringConverter<unsigned int>::convertToValue(const std::string& text, unsigned int& value)
	{
		unsigned length = text.size();
		if (length)
		{
			try
			{
				value = boost::lexical_cast<unsigned int>(text);
				return true;
			}
			catch (...)
			{
			}
		}
		return false;
	}

	// Formats a double, spelling out infinity and NaN.
	template<>
	std::string StringConverter<double>::convertToString(const double& value)
	{
		char buffer[64];
		if (value == std::numeric_limits<double>::infinity())
			return "INF";
		if (-std::numeric_limits<double>::infinity() == value)
			return "-INF";
		if (!(value < 0.0 || value >= 0.0))
			return "NAN";
		_snprintf(buffer, 64, "%.20g", value);
		return buffer;
	}
}

#include <atlpath.h>
#include "util/FileSystem.h"

namespace RBX
{
	VistaAPIs::~VistaAPIs()
	{
		if (gShell32DLLInst)
			FreeLibrary(gShell32DLLInst);
	}

	// Reports the process integrity level on Vista and later, or zero on older Windows.
	HRESULT VistaAPIs::GetIntegrity(PUCHAR pVal)
	{
		*pVal = 0;

		OSVERSIONINFOA osvi;
		ZeroMemory((char*)&osvi + sizeof(DWORD), sizeof(OSVERSIONINFOA) - sizeof(DWORD));
		osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);

		GetVersionExA(&osvi);

		if (osvi.dwMajorVersion < 6) // anything earlier than Windows Vista
			return S_OK;

		HANDLE hToken;
		HANDLE hProcess = GetCurrentProcess();
		if (!OpenProcessToken(hProcess, TOKEN_QUERY | TOKEN_QUERY_SOURCE, &hToken))
			return S_OK;

		DWORD dwLengthNeeded;
		if (!GetTokenInformation(hToken, TokenIntegrityLevel, NULL, 0L, &dwLengthNeeded))
		{
			if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
			{
				PTOKEN_MANDATORY_LABEL pTIL = (PTOKEN_MANDATORY_LABEL)LocalAlloc(LMEM_FIXED, dwLengthNeeded);

				if (pTIL)
				{
					if (GetTokenInformation(hToken, TokenIntegrityLevel, pTIL, dwLengthNeeded, &dwLengthNeeded))
					{
						DWORD dwIntegrityLevel = *GetSidSubAuthority(
						    pTIL->Label.Sid, (DWORD)(UCHAR)(*GetSidSubAuthorityCount(pTIL->Label.Sid) - 1));

						if (dwIntegrityLevel < SECURITY_MANDATORY_MEDIUM_RID)
							*pVal = 1;
						else if (dwIntegrityLevel < SECURITY_MANDATORY_HIGH_RID)
							*pVal = 2;
						else
							*pVal = 3;
					}

					LocalFree(pTIL);
				}
			}
		}

		CloseHandle(hToken);
		return S_OK;
	}

	// Loads SHGetKnownFolderPath from Shell32 if the system has it.
	VistaAPIs::VistaAPIs() : getKnownFolderPath(NULL)
	{
		gShell32DLLInst = LoadLibraryA("Shell32.dll");
		if (gShell32DLLInst)
			getKnownFolderPath = (GetKnownFolderPathPtr)GetProcAddress(gShell32DLLInst, "SHGetKnownFolderPath");
	}

	// Calls SHGetKnownFolderPath, or returns not implemented where it is missing.
	HRESULT VistaAPIs::SHGetKnownFolderPath(REFKNOWNFOLDERID folder, DWORD flags, HANDLE token, PWSTR* path)
	{
		if (getKnownFolderPath == NULL)
			return E_NOTIMPL;
		return getKnownFolderPath(folder, flags, token, path);
	}

	// Returns the cache folder, using the low-integrity internet cache when sandboxed.
	std::string FileSystem::getCacheDirectory(bool create)
	{
		VistaAPIs apis;
		UCHAR integrity;
		apis.GetIntegrity(&integrity);
		if (integrity == 1)
		{
			GUID internetCache;
			// FOLDERID_InternetCache. The closing brace is missing in the shipped string too.
			CLSIDFromString(L"{352481E8-33BE-4251-BA85-6007CAEDCF9D", &internetCache);
			PWSTR knownPath = NULL;
			if (apis.SHGetKnownFolderPath(internetCache, KF_FLAG_CREATE, NULL, &knownPath) != E_NOTIMPL)
			{
				ATL::CStringA path(knownPath);
				CoTaskMemFree(knownPath);
				path += "\\Roblox\\";
				if (create && !CreateDirectoryA(path, NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
					return "";
				ATL::CPath cache(path);
				cache.AddBackslash();
				return (LPCSTR)cache;
			}
		}
		char path[MAX_PATH];
		HRESULT result = SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA | (create ? CSIDL_FLAG_CREATE : 0), NULL,
		    SHGFP_TYPE_CURRENT, "Roblox\\Cache", path);
		if (result == S_OK)
			return path;
		else
			return "";
	}

	// Returns a subfolder of the user's app data, choosing the location by integrity level.
	std::string FileSystem::getUserAppDataDirectory(bool create, const char* subDirectory)
	{
		VistaAPIs apis;
		UCHAR integrity;
		apis.GetIntegrity(&integrity);
		if (integrity > 0)
		{
			GUID folder;
			// FOLDERID_LocalAppDataLow when sandboxed, else FOLDERID_LocalAppData.
			if (integrity == 1)
				CLSIDFromString(L"{A520A1A4-1780-4FF6-BD18-167343C5AF16}", &folder);
			else
				CLSIDFromString(L"{F1B32785-6FBA-4FCF-9D55-7B8E7F157091}", &folder);
			PWSTR knownPath = NULL;
			if (apis.SHGetKnownFolderPath(folder, create ? KF_FLAG_CREATE : 0, NULL, &knownPath) != E_NOTIMPL)
			{
				ATL::CStringA path(knownPath);
				CoTaskMemFree(knownPath);
				path += "\\Roblox\\";
				if (create)
				{
					if (!CreateDirectoryA(path, NULL))
					{
						if (GetLastError() != ERROR_ALREADY_EXISTS)
							return "";
					}
				}
				if (subDirectory)
				{
					path += subDirectory;
					if (create)
					{
						if (!CreateDirectoryA(path, NULL))
						{
							if (GetLastError() != ERROR_ALREADY_EXISTS)
								return "";
						}
					}
				}
				ATL::CPath directory(path);
				directory.AddBackslash();
				return (LPCSTR)directory;
			}
		}
		int flags = create ? CSIDL_FLAG_CREATE : 0;
		std::string subPath("Roblox\\");
		if (subDirectory)
			subPath += subDirectory;
		ATL::CPath path;
		HRESULT result = SHGetFolderPathAndSubDirA(
		    NULL, CSIDL_APPDATA | flags, NULL, SHGFP_TYPE_CURRENT, subPath.c_str(), path.m_strPath.GetBuffer(MAX_PATH));
		if (result != S_OK)
			result = SHGetFolderPathAndSubDirA(NULL, CSIDL_COMMON_APPDATA | flags, NULL, SHGFP_TYPE_CURRENT,
			    subPath.c_str(), path.m_strPath.GetBuffer(MAX_PATH));
		if (result == S_OK)
		{
			path.m_strPath.ReleaseBuffer();
			path.AddBackslash();
			return (LPCSTR)path;
		}
		else
			return "";
	}
}

#include "v8tree/Instance.h"

const RBX::Name* localScope = NULL;
LONG nextIndex = 0;
void initLocalScope();
boost::once_flag localScopeOnce = BOOST_ONCE_INIT;

namespace RBX
{
	// Creates a Windows GUID and converts it to a narrow string.
	void makeGuidString(std::string& result)
	{
		GUID guid;
		CoCreateGuid(&guid);
		wchar_t wide[64] = {0};
		StringFromGUID2(guid, wide, 64);
		char ansi[64];
		WideCharToMultiByte(CP_ACP, 0, wide, 64, ansi, 64, 0, 0);
		result = ansi;
	}

	// Makes an id of the form RBX followed by the GUID digits without braces or dashes.
	void Guid::generateGUID(std::string& result)
	{
		makeGuidString(result);
		result = "RBX" + result;
		result.erase(40, 1);
		result.erase(27, 1);
		result.erase(22, 1);
		result.erase(17, 1);
		result.erase(12, 1);
		result.erase(3, 1);
	}

	// Returns this process's id scope name, created once.
	const Name& Guid::getLocalScope()
	{
		boost::call_once(initLocalScope, localScopeOnce);
		return *localScope;
	}

	// Assigns the local scope and the next sequence number.
	Guid::Guid()
	{
		boost::call_once(initLocalScope, localScopeOnce);
		data.scope = localScope;
		data.index = InterlockedIncrement(&nextIndex);
	}

	// Orders two unordered pairs of ids, comparing one end of each and then the other.
	int Guid::compare(const Guid* a0, const Guid* a1, const Guid* b0, const Guid* b1)
	{
		int orderA = compare(a0, a1);
		int orderB = compare(b0, b1);
		const Guid* worseA = orderA == 1 ? a0 : a1;
		int order = compare(worseA, orderB == 1 ? b0 : b1);

		if (order != -1)
		{
			if (order != 0)
			{
				return order == 1;
			}

			const Guid* betterA = orderA == 1 ? a1 : a0;

			return compare(betterA, orderB == 1 ? b1 : b0);
		}

		return -1;
	}

	// Orders two ids by scope name, then by index.
	int Guid::compare(const Guid* a, const Guid* b)
	{
		const Name* scopeA = a ? a->data.scope : 0;
		const Name* scopeB = b ? b->data.scope : 0;
		int byScope = Name::compare(*scopeA, *scopeB);
		switch (byScope)
		{
		case -1:
			return -1;
		case 0: {
			int indexA = a ? a->data.index : 0;
			int indexB = b ? b->data.index : 0;
			if (indexA > indexB)
				return 1;
			return indexA < indexB ? -1 : 0;
		}
		default:
			return byScope == 1;
		}
	}

	std::string Guid::readableString(int scopeLength) const
	{
		return this->data.readableString(4);
	}

	// Formats the id as its index, prefixed with part of the scope name when a scope length is given.
	// INFERRED: the scope prefix is name.substr(min(3, size), min(scopeLength, 32)); buffer size from the frame (char
	// buf[64]).
	std::string Guid::Data::readableString(int scopeLength) const
	{
		char buf[64];
		if (scopeLength > 0)
		{
			std::string prefix = scope->name;
			prefix = prefix.substr((std::min<std::string::size_type>)(3, prefix.size()), (std::min)(scopeLength, 32));
			sprintf(buf, "%s_%d", prefix.c_str(), index);
		}
		else
			sprintf(buf, "%d", index);
		return buf;
	}
}

// Declares a freshly generated GUID as the local scope name.
void initLocalScope()
{
	std::string guid;
	RBX::Guid::generateGUID(guid);
	localScope = &RBX::Name::declare(guid.c_str(), -1);
}

namespace RBX
{
	void Guid::assign(Data value)
	{
		data = value;
	}

	// Sorts ids by scope string, then index.
	bool Guid::Data::operator<(const Data& other) const
	{
		const Name* o = other.scope;
		const Name* s = scope;
		switch (s == o ? 0 : s->toString().compare(o->toString()))
		{
		case -1:
			return true;
		case 0:
			return index < other.index;
		default:
			return false;
		}
	}

	InstanceHandle::InstanceHandle(Instance* target) : target(shared_from(target)) {}

	void InstanceHandle::linkTo(boost::shared_ptr<Instance> target)
	{
		this->target = target;
	}

	bool InstanceHandle::operatorLess(const InstanceHandle& other) const
	{
		return this->target < other.target;
	}

	bool InstanceHandle::empty() const
	{
		return !target;
	}
}

#include "v8datamodel/Stats.h"
#include "reflection/Metadata.h"
#include "CRenderSettings.h"
#include "v8datamodel/Backpack.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/DebugSettings.h"
#include "v8datamodel/Feature.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/FlagStand.h"
#include "v8datamodel/FlagStandService.h"
#include "v8datamodel/GameSettings.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Value.h"
#include "v8datamodel/Lighting.h"
#include "util/Name.h"

// The mutex guarding the name dictionary, made on first use.
boost::mutex& moo2()
{
	static boost::mutex m;
	return m;
}

// intentionally outside of the RBX namespace
boost::once_flag flag = BOOST_ONCE_INIT;

void initMoo()
{
	moo2();
}

static const RBX::Name* nullName;

static void initNullName()
{
	nullName = &RBX::Name::declare("", 0);
}

namespace RBX
{
	// seems to be inlined
	boost::mutex& Name::mutex()
	{
		boost::call_once(initMoo, flag);
		return moo2();
	}

	std::map<int, Name*>& Name::dictionary()
	{
		static std::map<int, Name*> d;
		return d;
	}

	std::map<std::string, Name*>& Name::
	    namMap() // owner 12-13 option A: header returns the base (?namMap@Name@RBX@@CAAAV?$map@...)
	{
		static NamMap n;
		return n;
	}

	// Returns the shared empty name, creating it once.
	const Name& Name::getNullName()
	{
		static boost::once_flag nullNameFlag = BOOST_ONCE_INIT;
		boost::call_once(initNullName, nullNameFlag);
		return *nullName;
	}

	// Returns the Name for a string, creating it and recording its dictionary index if needed.
	const Name& Name::declare(const char* sName, int dictionaryIndex)
	{
		if (!sName)
		{
			return getNullName();
		}

		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(std::string(sName));
		if (iter != namMap().end())
		{
			if (dictionaryIndex != -1)
			{
				iter->second->dictionaryIndex = dictionaryIndex;
				dictionary()[dictionaryIndex] = iter->second;
			}
			return *iter->second;
		}
		else
		{
			Name* name = new Name(sName, dictionaryIndex);
			namMap()[sName] = name;
			dictionary()[dictionaryIndex] = name;
			return *name;
		}
	}

	// Returns the existing Name for a string, or the null name.
	const Name& Name::lookup(const std::string& sName)
	{
		;
		boost::mutex::scoped_lock scoped_lock(mutex());

		NamMap::iterator iter = namMap().find(sName);
		if (iter != namMap().end())
		{
			return *iter->second;
		}
		else
		{
			return getNullName();
		}
	}

	// Looks up a C string, mapping a null pointer to the null name.
	const Name& Name::lookup(const char* sName)
	{
		if (!sName)
		{
			return getNullName();
		}

		return lookup(std::string(sName));
	}

// Name::callDoDeclare<sX>() tail-jump thunks for names registered by their owner class; native util/Name.h.

	// Deletes every interned Name.
	Name::NamMap::~NamMap()
	{
		for (std::map<std::string, Name*>::iterator iter = this->begin(); iter != this->end(); iter++)
		{
			delete iter->second;
		}
	}
}
