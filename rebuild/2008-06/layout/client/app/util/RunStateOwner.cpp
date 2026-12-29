// RunStateOwner.cpp
// RunService: the simulation thread, run/pause state, heartbeat and view synchronization.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "util/RunStateOwner.h"
#include "v8datamodel/DataModel.h"
namespace RBX
{
	double getRealTime();
}
#include "GlobalSettingsValues.h"
#include "reflection/signal.inl"
#include <boost/thread/xtime.hpp>

#include "util/IRenderable.h"
#include "v8world/SpatialHash.h"
#include "util/standardout.h"
#include "util/Log.h"
#include <G3D/format.h>
#include "script/LuaEnumBridge.h"
#include "util/Utilities.h"
#include <boost/lexical_cast.hpp>
#include <atlpath.h>
#include "util/FileSystem.h"
#include "v8tree/Instance.h"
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
#include "util/Math.h"
#include "util/Debug.h"
#include "util/Quaternion.h"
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

	void Debugable::dump(std::ostream& stream)
	{
		const std::type_info& type = typeid(*this);
		stream << type.name();
	}

	Debugable::AssertAction Debugable::assertAction = Debugable::IgnoreAssert; // 0094627c (.data, initial 1)
	bool Debugable::validatingDebug = false;                                   // 00974ac0 (.bss)
	Log::Severity Log::aggregateWorstSeverity = Log::Information; // INFERRED: address unknown, zero-initialised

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

#define LODWORD(x) (*(DWORD*)(&x))

namespace RBX
{
	bool Math::isDenormal(float f)
	{
		return (LODWORD(f) & 0x7F800000) == 0 && (LODWORD(f) & 0x7FFFFF) != 0;
	}

	bool Math::isNanInfDenorm(float f)
	{
		return f == std::numeric_limits<float>::infinity() || f == -std::numeric_limits<float>::infinity() ||
		    f == std::numeric_limits<float>::quiet_NaN() || f == std::numeric_limits<float>::signaling_NaN();
	}

	bool Math::isNanInfDenormVector3(const G3D::Vector3& v)
	{
		return Math::isNanInfDenorm(v.x) || Math::isNanInfDenorm(v.y) || Math::isNanInfDenorm(v.z);
	}

	static bool isInvalid(float f)
	{
		return Math::isNanInfDenorm(f) || Math::isDenormal(f);
	}

	bool Math::isInvalidVector3(const G3D::Vector3& v)
	{
		return isInvalid(v.x) || isInvalid(v.y) || isInvalid(v.z);
	}

	// Zeroes any denormal components and reports whether it changed anything.
	bool Math::fixDenorm(G3D::Vector3& v)
	{
		bool fixed = false;

		float x = v.x;
		if (Math::isDenormal(x))
		{
			v.x = 0;
			fixed = true;
		}

		float y = v.y;
		if (Math::isDenormal(y))
		{
			v.y = 0;
			fixed = true;
		}

		float z = v.z;
		if (Math::isDenormal(z))
		{
			v.z = 0;
			fixed = true;
		}

		return fixed;
	}

	// True if the camera frame's rotation and position values are within sane limits.
	bool Math::legalCameraCoord(const G3D::CoordinateFrame& c)
	{
		int i = 0;
		const float* transMatArr = (const float*)c.translation;
		const float* rotMatArr = (const float*)c.rotation;
		for (; i < 3; i++, transMatArr++, rotMatArr += 4)
		{
			float rotValue = *rotMatArr;
			for (int j = 0; j < 3; j++)
			{
				if (!(rotValue > -1.2f && rotValue < 1.2f))
					return false;
			}
			float transValue = *transMatArr;
			if (!(transValue > -1000000.0f && transValue < 1000000.0f))
				return false;
		}
		return true;
	}

	const float& segSizeRadians()
	{
		static float ssr = Math::twoPi() / 256;
		return ssr;
	}

	float Math::rotationFromByte(unsigned char byteAngle)
	{
		float byteAngleFloat = byteAngle;
		return byteAngleFloat * segSizeRadians() - pi();
	}

	// Shifts an inertia tensor from the centre of mass to another point.
	G3D::Matrix3 Math::getIWorldAtPoint(
	    const G3D::Vector3& cofmPos, const G3D::Vector3& worldPos, const G3D::Matrix3& iWorldAtCofm, float mass)
	{
		G3D::Vector3 delta = worldPos - cofmPos;
		float deltaXSquared = delta.x * delta.x;
		float deltaYSquared = delta.y * delta.y;
		float deltaZSquared = delta.z * delta.z;
		float deltaYX = delta.y * delta.x;
		float deltaZX = delta.z * delta.x;
		float deltaZY = delta.z * delta.y;

		return iWorldAtCofm +
		    mass *
		    G3D::Matrix3(deltaZSquared + deltaYSquared, -deltaYX, -deltaZX, -deltaYX, deltaZSquared + deltaXSquared,
		        -deltaZY, -deltaZX, -deltaZY, deltaYSquared + deltaXSquared);
	}

	G3D::Matrix3 Math::momentToObjectSpace(const G3D::Matrix3& iWorld, const G3D::Matrix3& bodyRotation)
	{
		return bodyRotation.transpose() * iWorld * bodyRotation;
	}

	G3D::Matrix3 Math::momentToWorldSpace(const G3D::Matrix3& iBody, const G3D::Matrix3& bodyRotation)
	{
		return (bodyRotation * iBody) * bodyRotation.transpose();
	}

	G3D::Vector3 Math::toDiagonal(const G3D::Matrix3& m)
	{
		return G3D::Vector3(m[0][0], m[1][1], m[2][2]);
	}

	G3D::Matrix3 Math::fromDiagonal(const G3D::Vector3& v)
	{
		return G3D::Matrix3(v.x, 0, 0, 0, v.y, 0, 0, 0, v.z);
	}

	// True if every matrix entry is 0, 1 or -1.
	bool Math::isAxisAligned(const G3D::Matrix3& matrix)
	{
		for (int i = 0; i < 3; ++i)
		{
			for (int j = 0; j < 3; ++j)
			{
				float f = matrix[i][j];
				if (f != 0 && f != 1 && f != -1)
					return false;
			}
		}

		return true;
	}

	int Math::getOrientId(const G3D::Matrix3& matrix)
	{
		NormalId ColumnNormId = Vector3ToNormalId(matrix.getColumn(0));
		return Vector3ToNormalId(matrix.getColumn(1)) + 6 * ColumnNormId;
	}

	// Builds an axis-aligned rotation matrix from an orientation id.
	void Math::idToMatrix3(int orientId, G3D::Matrix3& matrix)
	{
		NormalId norm1 = intToNormalId(orientId / 6);
		NormalId norm2 = intToNormalId(orientId % 6);
		G3D::Vector3 norm1Vec3 = normalIdToVector3(norm1);
		G3D::Vector3 norm2Vec3 = normalIdToVector3(norm2);
		G3D::Vector3 cross = norm1Vec3.cross(norm2Vec3);
		matrix.setColumn(0, norm1Vec3);
		matrix.setColumn(1, norm2Vec3);
		matrix.setColumn(2, cross);
	}

	// Turns a frame slightly about its vertical axis.
	void Math::rotateAboutYLocal(G3D::CoordinateFrame& frame, float amount)
	{
		G3D::Vector3 look = frame.lookVector();
		G3D::Vector3 side(look.z, look.y, -look.x);
		frame.lookAt(frame.translation + (look + amount * side));
	}

	void Math::rotateAboutYGlobal(G3D::CoordinateFrame& frame, float radians)
	{
		G3D::Matrix3 rotation = G3D::Matrix3::fromAxisAngle(G3D::Vector3::unitY(), radians);
		frame.rotation = rotation * frame.rotation;
	}

	// Rotates a matrix about the Z axis.
	G3D::Matrix3 Math::rotateAboutZ(const G3D::Matrix3& matrix, float radians)
	{
		G3D::Matrix3 m(G3D::Matrix3::identity());
		float sinR = sin(radians);
		float cosR = cos(radians);

		m.setColumn(0, G3D::Vector3(cosR, sinR, 0));
		m.setColumn(1, G3D::Vector3(-sinR, cosR, 0));

		return matrix * m;
	}

	// Snaps a rotation matrix to the closest set of world axes.
	G3D::Matrix3 Math::snapToAxes(const G3D::Matrix3& align)
	{
		G3D::Matrix3 dots;
		float best = 0.0f;
		int bestRow = -1;
		int bestColumn = -1;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 column = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				float product = G3D::Matrix3::identity().getColumn(j).dot(column);
				dots[i][j] = product;
				if (fabs(product) > fabs(best))
				{
					bestRow = i;
					bestColumn = j;
					best = product;
				}
			}
		}

		G3D::Vector3 bestAxis = G3D::Matrix3::identity().getColumn(bestColumn);
		if (best < 0.0f)
		{
			bestAxis *= -1.0f;
		}

		int secondRow = -1;
		int secondColumn = -1;
		float secondBest = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			if (i != bestRow)
			{
				for (int j = 0; j < 3; j++)
				{
					if (j != bestColumn)
					{
						if (fabs(dots[i][j]) > fabs(secondBest))
						{
							secondBest = dots[i][j];
							secondRow = i;
							secondColumn = j;
						}
					}
				}
			}
		}

		G3D::Vector3 secondAxis = G3D::Matrix3::identity().getColumn(secondColumn);
		if (secondBest < 0.0f)
		{
			secondAxis *= -1.0f;
		}

		int thirdRow = 3 - secondRow - bestRow;
		int thirdColumn = 3 - secondColumn - bestColumn;
		G3D::Vector3 thirdAxis = G3D::Matrix3::identity().getColumn(thirdColumn);
		if (dots[thirdRow][thirdColumn] < 0.0f)
		{
			thirdAxis *= -1.0f;
		}

		G3D::Matrix3 result;
		result.setColumn(bestRow, bestAxis);
		result.setColumn(secondRow, secondAxis);
		result.setColumn(thirdRow, thirdAxis);
		return result;
	}

	G3D::Vector3 Math::iRoundVector3(const G3D::Vector3& point)
	{
		return G3D::Vector3(Math::iRound(point.x), Math::iRound(point.y), Math::iRound(point.z));
	}

	// Returns the angle of a 2D vector from the X axis, from 0 to two pi.
	float Math::angleToE0(const G3D::Vector2& v)
	{
		G3D::Vector2 copy(v);
		copy.unitize();

		float f = acos(copy.x);
		if (copy.y < 0)
			return 2 * pi() - f; // 0x40c90fdb at 0083db44 (2 * pi()), not twoPi() 0x40c90fda
		return f;
	}

	// Returns the angle between two unit vectors, clamped against rounding.
	float Math::angle(const G3D::Vector3& v0, const G3D::Vector3& v1)
	{
		float f = v0.dot(v1);
		if (f >= 1)
			return 0;
		if (f <= -1)
			return pi();
		return acos(f);
	}

	// Returns the elevation of a unit vector, clamped to straight up and down.
	// INFERRED: name of 005de190, chosen from the util/Math.h member whose body fits.
	float Math::elevationAngle(const G3D::Vector3& v)
	{
		if (v.y >= 1)
			return piHalf();
		if (v.y <= -1)
			return -piHalf();
		return asin(v.y);
	}

	// Compares two vectors component by component within a tolerance.
	bool Math::fuzzyEq(const G3D::Vector3& v0, const G3D::Vector3& v1, float epsilon)
	{
		for (int i = 0; i < 3; i++)
		{
			if (!Math::fuzzyEq(v0[i], v1[i], epsilon))
				return false;
		}

		return true;
	}

	// Compares two matrices entry by entry within a tolerance.
	bool Math::fuzzyEq(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float epsilon)
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				if (!Math::fuzzyEq(m0[i][j], m1[i][j], epsilon))
					return false;
			}
		}

		return true;
	}

	// Compares two coordinate frames with separate position and rotation tolerances.
	bool Math::fuzzyEq(const G3D::CoordinateFrame& c0, const G3D::CoordinateFrame& c1, float epsT, float epsR)
	{
		bool tRes = Math::fuzzyEq(c0.translation, c1.translation, epsT);
		if (!tRes)
			return false;

		bool rRes = Math::fuzzyEq(c0.rotation, c1.rotation, epsR);
		return rRes ? true : false;
	}

	// Compares two floats with a tolerance relative to their size.
	bool Math::fuzzyEq(float f0, float f1, float epsilon) // inlined into 005de1d0 / 005de230
	{
		float num1 = fabs(f0) + 1;
		float num2 = fabs(f0 - f1);

		return (f0 == f1 || num2 <= num1 * epsilon);
	}

	// Returns the axis permutation and signs of one rotation that best match a target rotation.
	G3D::Matrix3 Math::alignAxesClosest(const G3D::Matrix3& align, const G3D::Matrix3& target)
	{
		float dots[3][3];
		int maxI = -1, maxJ = -1;
		float maxDot = 0.0f;

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 aAxis = align.getColumn(i);
			for (int j = 0; j < 3; j++)
			{
				G3D::Vector3 tAxis = target.getColumn(j);
				float atDot = aAxis.dot(tAxis);
				dots[i][j] = atDot;

				if (fabs(atDot) > fabs(maxDot))
				{
					maxI = i;
					maxJ = j;
					maxDot = atDot;
				}
			}
		}

		float mult = (maxDot >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 bestV = align.getColumn(maxI) * mult;

		float maxDot1 = 0.0f;
		int maxI1 = -1, maxJ1 = -1;

		for (int i = 0; i < 3; i++)
		{
			if (i != maxI)
				for (int j = 0; j < 3; j++)
				{
					if (j != maxJ && fabs(dots[i][j]) > fabs(maxDot1))
					{
						maxDot1 = dots[i][j];
						maxI1 = i;
						maxJ1 = j;
					}
				}
		}

		float mult1 = (maxDot1 >= 0.0f) ? 1.0f : -1.0f;
		G3D::Vector3 secondV = align.getColumn(maxI1) * mult1;

		int maxI2 = (3 - maxI1) - maxI;
		int maxJ2 = (3 - maxJ1) - maxJ;

		float maxDot2 = dots[maxI2][maxJ2];
		float mult2 = (maxDot2 >= 0.0f) ? 1.0f : -1.0f;

		G3D::Vector3 thirdV = align.getColumn(maxI2) * mult2;

		G3D::Matrix3 result;
		result.setColumn(maxJ, bestV);
		result.setColumn(maxJ1, secondV);
		result.setColumn(maxJ2, thirdV);

		return result;
	}

	// Returns which face of an object points closest to a world direction.
	NormalId Math::getClosestObjectNormalId(const G3D::Vector3& worldV, const G3D::Matrix3& objectR)
	{
		G3D::Vector3 worldObjMul = worldV * objectR;
		float absX = fabs(worldObjMul.x);
		float absY = fabs(worldObjMul.y);
		float absZ = fabs(worldObjMul.z);
		if (absX > absY)
		{
			if (absX > absZ)
			{
				return worldObjMul.x > 0 ? NORM_X : NORM_X_NEG;
			}
			else
			{
				return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
			}
		}
		else if (absY > absZ)
		{
			return worldObjMul.y > 0 ? NORM_Y : NORM_Y_NEG;
		}
		return worldObjMul.z > 0 ? NORM_Z : NORM_Z_NEG;
	}

	G3D::Vector3 Math::vector3Abs(const G3D::Vector3& v)
	{
		return G3D::Vector3(fabs(v.x), fabs(v.y), fabs(v.z));
	}

	float Math::getHeading(const G3D::Vector3& look)
	{
		return atan2(-look.x, -look.z);
	}

	// Returns the pitch angle of a look vector, clamped at straight up and down.
	float Math::getElevation(const G3D::Vector3& look)
	{
		if (look.y >= 1.0f)
			return (float)G3D_HALF_PI;
		if (look.y <= -1.0f)
			return (float)-G3D_HALF_PI;
		return asin(look.y);
	}

	// INFERRED: inlined below without the range checks of getElevation.
	static inline float elevationOf(const G3D::Vector3& look)
	{
		return asin(look.y);
	}

	// Extracts heading and elevation angles from a frame's look vector.
	void Math::getHeadingElevation(const G3D::CoordinateFrame& c, float& heading, float& elevation)
	{
		G3D::Vector3 lookVector = c.getLookVector();

		heading = Math::getHeading(lookVector);
		elevation = elevationOf(lookVector);
	}

	// Aims a frame using heading and elevation angles.
	void Math::setHeadingElevation(G3D::CoordinateFrame& c, float heading, float elevation)
	{
		float Y = sin(elevation);
		float horizontal = sqrtf(1 - Y * Y);
		float X = -(sin(heading) * horizontal);
		float Z = -(horizontal * cos(heading));
		c.lookAt(c.translation + G3D::Vector3(X, Y, Z).direction());
	}

	// Rotates a matrix about Y by a number of quarter turns.
	void Math::rotateMatrixAboutY90(G3D::Matrix3& matrix, int times)
	{
		static G3D::Matrix3 y90(0, 0, 1, 0, 1, 0, -1, 0, 0);

		for (int i = 0; i < times; ++i)
		{
			matrix = y90 * matrix;
		}
	}

	const G3D::Matrix3& Math::matrixRotateY()
	{
		static G3D::Matrix3 rotateY(0, 0, 1, 0, 1, 0, -1, 0, 0);
		return rotateY;
	}

	const G3D::Matrix3& Math::matrixTiltZ()
	{
		static G3D::Matrix3 tiltZ(0, 1, 0, -1, 0, 0, 0, 0, 1);
		return tiltZ;
	}

	const G3D::Matrix3& Math::matrixTiltNegativeZ()
	{
		static G3D::Matrix3 tiltNegativeZ(0, -1, 0, 1, 0, 0, 0, 0, 1);
		return tiltNegativeZ;
	}

	// Quadrants 0 and 2 build the X tilts, 1 and 3 copy the Z tilts, the default is identity.
	const G3D::Matrix3 Math::matrixTiltQuadrant(int quadrant)
	{
		switch (quadrant)
		{
			case 0:
				return G3D::Matrix3(1, 0, 0, 0, 0, -1, 0, 1, 0);
			case 1:
				return matrixTiltZ();
			case 2:
				return G3D::Matrix3(1, 0, 0, 0, 0, 1, 0, -1, 0);
			case 3:
				return matrixTiltNegativeZ();
			default:
				return G3D::Matrix3::identity();
		}
	}

	int Math::toYAxisQuadrant(const G3D::CoordinateFrame& c)
	{
		float heading = getHeading(c.lookVector());
		return (int)floor((heading + 2 * Math::pi() + Math::pi() / 4) * 4 / G3D::twoPi()) % 4;
	}

	// Returns the focus frame levelled so it keeps only its heading.
	G3D::CoordinateFrame Math::getFocusSpace(const G3D::CoordinateFrame& focus)
	{
		G3D::Vector3 look = focus.lookVector();
		float heading = Math::getHeading(look);

		G3D::CoordinateFrame cf(focus);
		Math::setHeadingElevation(cf, heading, 0);
		return cf;
	}

	// Quantises an angle in radians to a single byte.
	G3D::uint8 rotationToByteBase(float angle)
	{
		RBXASSERT(angle <= Math::pi());
		RBXASSERT(angle >= -Math::pi());

		float result = (angle + Math::pi()) / segSizeRadians();
		int resInt = G3D::iRound(result);

		RBXASSERT(resInt >= -1);
		RBXASSERT(resInt <= 256);

		resInt = std::max(0, resInt);
		resInt = std::min(255, resInt);

		G3D::uint8 byte = (G3D::uint8)resInt;

		RBXASSERT(byte <= 255);

		return byte;
	}

	G3D::uint8 Math::rotationToByte(float angle)
	{
		return rotationToByteBase(Math::radWrap(angle));
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, const G3D::Vector3& grid)
	{
		G3D::Vector3 units = v / grid;
		return grid * Math::iRoundVector3(units);
	}

	G3D::Vector3 Math::toGrid(const G3D::Vector3& v, float grid)
	{
		return Math::toGrid(v, G3D::Vector3(grid, grid, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, float grid)
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	G3D::CoordinateFrame Math::snapToGrid(const G3D::CoordinateFrame& snap, const G3D::Vector3& grid)
	{
		return G3D::CoordinateFrame(Math::snapToAxes(snap.rotation), Math::toGrid(snap.translation, grid));
	}

	// True if each axis of one matrix lines up with some axis of the other within a tolerance.
	bool Math::fuzzyAxisAligned(const G3D::Matrix3& m0, const G3D::Matrix3& m1, float radTolerance)
	{
		G3D::Vector3 vectors[3] = {G3D::Vector3(), G3D::Vector3(), G3D::Vector3()};

		for (int i = 0; i < 3; i++)
		{
			vectors[i] = m1.getColumn(i);
		}

		for (int i = 0; i < 3; i++)
		{
			G3D::Vector3 m0Column = m0.getColumn(i);
			G3D::Vector3* vector = vectors;
			int count = 0;
			while (count < 3)
			{
				G3D::Vector3 cross = m0Column.cross(*vector);
				if (sqrtf(cross.z * cross.z + cross.y * cross.y + cross.x * cross.x) < radTolerance)
					break;
				count++;
				vector++;
				if (count >= 3)
					return false;
			}
		}
		return true;
	}

	bool Math::isOrthonormal(const G3D::Matrix3& m)
	{
		return m.isOrthonormal();
	}

	// Re-orthonormalises a matrix only if it has drifted, returning whether it did.
	bool Math::orthonormalizeIfNecessary(G3D::Matrix3& m)
	{
		if (!Math::isOrthonormal(m))
		{
			m.orthonormalize();
			return true;
		}

		return false;
	}

	// Returns the vector's components sorted in ascending order.
	G3D::Vector3 Math::sortVector3(const G3D::Vector3& v)
	{
		G3D::Vector3 result = v;

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		if (result.y < result.x)
		{
			std::swap(result.y, result.x);
		}

		if (result.z < result.y)
		{
			std::swap(result.z, result.y);
		}

		return result;
	}

	float Math::maxAxisLength(const G3D::Vector3& v)
	{
		G3D::Vector3 vAbs = Math::vector3Abs(v);
		return std::max(vAbs.x, std::max(vAbs.y, vAbs.z));
	}

	// Intersects a ray with a plane, returning false and infinity when it misses.
	bool Math::intersectRayPlane(const G3D::Ray& ray, const G3D::Plane& plane, G3D::Vector3& hit)
	{
		float dotProd = ray.direction.dot(plane.normal());
		if (plane.halfSpaceContains(ray.origin))
		{
			if (!(dotProd < 0.0f))
			{
				hit = G3D::Vector3::inf();
				return false;
			}
		}
		else if (!(dotProd > 0.0f))
		{
			hit = G3D::Vector3::inf();
			return false;
		}
		G3D::Line myLine = G3D::Line::fromPointAndDirection(ray.origin, ray.direction);
		hit = myLine.intersection(plane);
		return true;
	}

	// Returns the point on one ray closest to another ray.
	G3D::Vector3 Math::closestPointOnRay(const G3D::Ray& pointOnRay, const G3D::Ray& otherRay)
	{
		G3D::Vector3 pa = pointOnRay.origin;
		G3D::Vector3 pPlane = otherRay.origin;
		G3D::Vector3 ua = pointOnRay.direction;
		G3D::Vector3 ub = otherRay.direction;
		G3D::Vector3 p = pPlane - pa;
		float uaub = ua.dot(ub);
		float q1 = ua.dot(p);
		float q2 = -ub.dot(p);
		float d = 1 - uaub * uaub;
		if (d > 1e-5)
		{
			float alpha = (q1 + uaub * q2) / d;
			return pa + alpha * ua;
		}
		return pa;
	}

	// Returns the fixed rotation matrix for a face id.
	const G3D::Matrix3& Math::getAxisRotationMatrix(int face)
	{
		static G3D::Matrix3 y = G3D::Matrix3::fromEulerAnglesXYZ(0, 0, G3D::halfPi());
		static G3D::Matrix3 z = G3D::Matrix3::fromEulerAnglesXYZ(0, G3D::halfPi(), 0);
		static G3D::Matrix3 y_neg = G3D::Matrix3(y);
		static G3D::Matrix3 z_neg = G3D::Matrix3(z);

		switch (face)
		{
			case NORM_X:
				return G3D::Matrix3::identity();
			case NORM_Y:
				return y;
			case NORM_Z:
				return z;
			case NORM_Y_NEG:
				return y_neg;
			case NORM_Z_NEG:
				return z_neg;
			default:
				return G3D::Matrix3::identity();
		}
	}

	float Math::radWrap(float rad)
	{
		if (rad >= -pi() && rad < pi())
			return rad;

		float rot = 1 / twoPi();
		float f = floor((rad + pi()) * rot);
		return rad - Math::iRound(f) * twoPi();
	}

	// Returns the launch angle needed to hit a target at a distance and height, or 45 degrees.
	float __cdecl ballisticAngle(float speed, float distance, float height, float gravity)
	{
		double g = fabs(gravity);
		double disc = speed * speed * speed * speed - (distance * distance * g + 2.0 * (speed * speed) * height) * g;
		if (disc <= 0.0)
			return (float)(G3D_PI / 4);
		double root = sqrt(disc);
		double speedSquared = speed * speed;
		double upper = atan((root + speedSquared) / (distance * g));
		speed = (float)upper;
		double lower = atan((speedSquared - root) / (g * distance));
		gravity = (float)lower;
		const float* result = lower < upper ? &gravity : &speed;
		return *result;
	}

	// Copies all four quaternion components.
	Quaternion& Quaternion::operator=(const Quaternion& other)
	{
		w = other.w;
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	// Builds a quaternion from a rotation matrix.
	Quaternion::Quaternion(const G3D::Matrix3& rot)
	{
		float fTrace = rot[0][0] + rot[1][1] + rot[2][2];
		float fRoot;

		if (fTrace > 0.0f)
		{
			fRoot = sqrt(fTrace + 1);
			w = 0.5f * fRoot;
			fRoot = 0.5f / fRoot;
			x = (rot[2][1] - rot[1][2]) * fRoot;
			y = (rot[0][2] - rot[2][0]) * fRoot;
			z = (rot[1][0] - rot[0][1]) * fRoot;
		}
		else
		{
			if (rot[0][0] > rot[1][1] && rot[0][0] > rot[2][2])
			{
				fRoot = -sqrt(1.0f + rot[0][0] - rot[1][1] - rot[2][2]);
				x = 0.5f * fRoot;
				fRoot = 0.5f / fRoot;
				y = (rot[1][0] + rot[0][1]) * fRoot;
				z = (rot[2][0] + rot[0][2]) * fRoot;
				w = (rot[2][1] - rot[1][2]) * fRoot;
			}
			else
			{
				if (rot[1][1] > rot[2][2])
				{
					fRoot = -sqrt(1.0f + rot[1][1] - rot[0][0] - rot[2][2]);
					y = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					x = (rot[1][0] + rot[0][1]) * fRoot;
					z = (rot[2][1] + rot[1][2]) * fRoot;
					w = (rot[0][2] - rot[2][0]) * fRoot;
				}
				else
				{
					fRoot = -sqrt(1.0f + rot[2][2] - rot[0][0] - rot[1][1]);
					z = 0.5f * fRoot;
					fRoot = 0.5f / fRoot;
					x = (rot[2][0] + rot[0][2]) * fRoot;
					y = (rot[2][1] + rot[1][2]) * fRoot;
					w = (rot[1][0] - rot[0][1]) * fRoot;
				}
			}
		}
	}

	// Writes the quaternion as a rotation matrix.
	void Quaternion::toRotationMatrix(G3D::Matrix3& rot) const
	{
		float fTx = 2.0f * x;
		float fTy = 2.0f * y;
		float fTz = 2.0f * z;
		float fTxx = fTx * x;
		float fTxy = fTy * x;
		float fTxz = fTz * x;
		float fTwx = fTx * w;
		float fTwy = fTy * w;
		float fTwz = fTz * w;
		float fTyy = fTy * y;
		float fTyz = fTz * y;
		float fTzz = fTz * z;

		rot[0][0] = 1.0 - (fTyy + fTzz);
		rot[0][1] = fTxy - fTwz;
		rot[0][2] = fTxz + fTwy;
		rot[1][0] = fTxy + fTwz;
		rot[1][1] = 1.0 - (fTxx + fTzz);
		rot[1][2] = fTyz - fTwx;
		rot[2][0] = fTxz - fTwy;
		rot[2][1] = fTyz + fTwx;
		rot[2][2] = 1.0 - (fTxx + fTyy);
	}

	// Returns the largest of |x|, |y|, |z|, |w|.
	float Quaternion::maxComponent() const
	{
		return std::max(std::max(fabs(x), fabs(y)), std::max(fabs(z), fabs(w)));
	}
}

#include "gui/ProfanityFilter.h"
#include "util/ContentProvider.h"
#include <fstream>
#include <vector>
#include <boost/algorithm/string.hpp>

namespace RBX
{
	bool WordList::ContainsProfanity(std::string word)
	{
		boost::algorithm::to_lower(word);
		return blacklist.find(word) != blacklist.end();
	}

	WordList::~WordList() {}

	WordList::WordList()
	{
		std::string fileName = LDraw2Lua::resolveMapPath("Fonts\\diogenes.fnt");
		std::ifstream file(fileName.c_str());
		std::string line;

		while (std::getline(file, line, '\n'))
		{
			boost::algorithm::to_lower(line);
			boost::algorithm::trim(line);
			blacklist.insert(line);
		}

		file.close();
	}

	ProfanityFilter::ProfanityFilter() {}

	ProfanityFilter::~ProfanityFilter() {}

	bool ProfanityFilter::ContainsProfanity(std::string text)
	{
		boost::algorithm::to_lower(text);

		std::vector<std::string> words;
		boost::algorithm::split(words, text, boost::algorithm::is_any_of(" !.?,:;><[]{}|\\/@#$%^&*()_-+=\""));

		for (unsigned int i = 0; i < words.size(); i++)
		{
			if (wordList.ContainsProfanity(words[i]))
				return true;
		}

		return false;
	}
}
