// RobloxDoc.cpp
// MFC document for a place: loading, saving, menu commands, test play and script execution.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <XTToolkitPro.h>
#include "RobloxResource.h"
#include <boost/iostreams/copy.hpp>
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "v8xml/SerializerV2.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "StandardVerbs.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "Network/Players.h"
#include "CUploadPlaceDialog.h"
#include "util/LDrawParser.h"
#include "ActiveDocView.h"
#include "LogReports.h"
#include "ActiveDocument.h"
#include "ApplicationBaseUrl.h"
#include "v8tree/ServiceFind.h"
#include "LogManager.h"
#include "NativeExitCommand.h"
#include "NativeCameraCommands.h"
#include "ClipboardVerbs.h"
#include "InsertDecal.h"
#include "InsertObject.h"

IMPLEMENT_DYNCREATE(CRobloxDoc, CDocument)

// INFERRED: handler names follow the command's menu or toolbar text.
BEGIN_MESSAGE_MAP(CRobloxDoc, CDocument)
ON_COMMAND(ID_FILE_SAVESELECTIONASMODEL, OnFileSaveSelectionAsModel)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVESELECTIONASMODEL, OnUpdateHasSelection)
ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, OnUpdateEditRedo)
ON_COMMAND(ID_FILE_PUBLISHASPLACE, OnFilePublishAsPlace)
ON_UPDATE_COMMAND_UI(ID_FILE_PUBLISHASPLACE, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_FILE_PUBLISHSELECTION, OnUpdateHasSelection)
ON_COMMAND(ID_FILE_PUBLISHSELECTION, OnFilePublishSelectionToRoblox)
ON_NOTIFY(0x64, ID_COMMANDLINE, OnExecuteCommandLine)
ON_UPDATE_COMMAND_UI(ID_COMMANDLINE, OnUpdateAlwaysEnable)
ON_COMMAND(ID_RUN_PAUSE, OnRunPause)
ON_UPDATE_COMMAND_UI(ID_RUN_PAUSE, OnUpdateRunPause)
ON_COMMAND(ID_RUN_RESET, OnRunReset)
ON_UPDATE_COMMAND_UI(ID_RUN_RESET, OnUpdateRunReset)
ON_COMMAND(ID_RUN_RUN, OnRunRun)
ON_UPDATE_COMMAND_UI(ID_RUN_RUN, OnUpdateRunRun)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_GAMETIME, OnUpdateIndicatorGameTime)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_FPS, OnUpdateIndicatorFps)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_DUTYCYCLE, OnUpdateIndicatorDutyCycle)
ON_UPDATE_COMMAND_UI(ID_TOOLS_GC, OnUpdateToolsGc)
ON_COMMAND(ID_TOOLS_GC, OnToolsGc)
ON_UPDATE_COMMAND_UI(ID_SCRIPTTHREADS, OnUpdateScriptThreads)
ON_UPDATE_COMMAND_UI(ID_SCRIPTMEMORY, OnUpdateScriptMemory)
ON_COMMAND(ID_TOOLS_EXECUTESCRIPT, OnToolsExecuteScript)
ON_UPDATE_COMMAND_UI(ID_TOOLS_EXECUTESCRIPT, OnUpdateAlwaysEnable)
ON_COMMAND(ID_INSERT_LDRAWFILE, OnInsertLDrawFile)
ON_UPDATE_COMMAND_UI(ID_INSERT_LDRAWFILE, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_INSERT_INTOFROMFILE, OnUpdateAlwaysEnable)
ON_COMMAND(ID_INSERT_INTOFROMFILE, OnInsertIntoFromFile)
ON_COMMAND(ID_TOOLS_REPORTABUSE, OnToolsReportAbuse)
ON_UPDATE_COMMAND_UI(ID_TOOLS_REPORTABUSE, OnUpdateToolsReportAbuse)
ON_COMMAND(ID_TEST_PLAYSOLO, OnToolsTestPlaySolo)
ON_UPDATE_COMMAND_UI(ID_TEST_PLAYSOLO, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(ID_TEST_STARTSERVER, OnUpdateAlwaysEnable)
ON_COMMAND(ID_TEST_STARTSERVER, OnToolsTestStartServer)
ON_COMMAND(ID_TEST_STARTPLAYER, OnToolsTestStartPlayer)
ON_UPDATE_COMMAND_UI(ID_TEST_STARTPLAYER, OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

// Saves the place to a temporary test file and returns its path.
static CString copyDocument(CRobloxDoc* doc, const char* suffix)
{
	CString result;
	GetShortPathNameA(
	    RBX::FileSystem::getUserAppDataDirectory(true, "Test").c_str(), result.GetBuffer(MAX_PATH), MAX_PATH);
	result.ReleaseBuffer();
	result += suffix;
	result += ".rbxl";
	if (doc->workspace->SaveToFile(ATL::CComBSTR(result)) != S_OK)
		throw std::runtime_error("Failed to copy document");
	return result;
}

// Starts another copy of the program on a file with extra arguments.
static void launch(const char* first, const char* second)
{
	CString folder;
	if (SHGetFolderPathA(NULL, CSIDL_COMMON_DOCUMENTS, NULL, 0, folder.GetBuffer(MAX_PATH)) != S_OK)
		throw std::runtime_error("Unable to get common document folder");
	folder.ReleaseBuffer();
	CString executable;
	CWinApp* app = afxCurrentWinApp;
	AfxGetModuleShortFileName(app->m_hInstance, executable);
	CString args;
	if (first)
		args += first;
	if (second)
		args += second;
	CWinThread* thread = AfxGetThread();
	CWnd* main = thread ? thread->GetMainWnd() : NULL;
	if ((UINT_PTR)ShellExecuteA(main->m_hWnd, "open", executable, args, folder, SW_SHOW) <= 32)
		throw std::runtime_error("ShellExecute failed");
}

// False on a network client that is not also the server.
inline bool canSaveDocument(RBX::DataModel* model)
{
	if (RBX::Network::Players::clientIsPresent(model, true) && !RBX::Network::Players::serverIsPresent(model, true))
		return false;
	return true;
}

CRobloxDoc::CRobloxDoc() : workspace(0) {}

// DeleteContents owns the workspace/verb cleanup before destruction.
CRobloxDoc::~CRobloxDoc()
{
}

// Returns the workspace's data model, or null.
boost::shared_ptr<RBX::DataModel> CRobloxDoc::getDataModel()
{
	if (workspace)
		return workspace->getDataModel();
	return boost::shared_ptr<RBX::DataModel>();
}

inline RBX::VerbContainer* workspaceVerbs(RBX::Workspace* root)
{
	return root;
}

RBX::VerbContainer* CRobloxDoc::getVerbContainer()
{
	return workspaceVerbs(getDataModel()->getWorkspace());
}

// Common update handler used by several document commands.
void CRobloxDoc::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

inline RBX::RunService* documentRunService(const boost::shared_ptr<RBX::DataModel>& model)
{
	return model ? model->create<RBX::RunService>() : 0;
}

// Invoke undo under the document model lock.
void CRobloxDoc::OnEditUndo()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->unplay();
}

// Redo the next recorded change.
void CRobloxDoc::OnEditRedo()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->play();
}

// Original undo/redo command captions and availability.
void CRobloxDoc::OnUpdateEditUndo(CCmdUI* ui)
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	RBX::ChangeHistoryService* history = model->create<RBX::ChangeHistoryService>();
	std::string name;
	ui->Enable(history->queryUnplay(name, 0));
	CString caption;
	caption.Format(IDS_UNDO_FORMAT, name.c_str());
	ui->SetText(caption);
}

// Enables Redo and puts the action's name in its caption.
void CRobloxDoc::OnUpdateEditRedo(CCmdUI* ui)
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	RBX::ChangeHistoryService* history = model->create<RBX::ChangeHistoryService>();
	std::string name;
	ui->Enable(history->queryPlay(name, 0));
	CString caption;
	caption.Format(IDS_REDO_FORMAT, name.c_str());
	ui->SetText(caption);
}

// Enable command when selection has entries.
void CRobloxDoc::OnUpdateHasSelection(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::Selection* selected = RBX::ServiceProvider::create<RBX::Selection>(workspace->getDataModel().get());
	ui->Enable(selected->selection->size() > 0);
}

// Pause is available while simulation runs.
void CRobloxDoc::OnUpdateRunPause(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_RUNNING);
}

// Stop is available for local simulation without a local player.
void CRobloxDoc::OnUpdateRunReset(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunState state = getDataModel()->create<RBX::RunService>()->getRunState();
	bool player = RBX::Network::Players::findLocalPlayer(getDataModel().get()) != 0;
	ui->Enable(state && !player);
}

// Run is unavailable for remote clients or an active simulation.
void CRobloxDoc::OnUpdateRunRun(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunService* state = getDataModel()->create<RBX::RunService>();
	bool client = RBX::Network::Players::clientIsPresent(getDataModel().get(), true);
	ui->Enable(!client && state->getRunState() != RBX::RS_RUNNING);
}

// Original status bar game-time and frame-rate updates.
void CRobloxDoc::OnUpdateIndicatorGameTime(CCmdUI* ui)
{
	if (getDataModel())
	{
		char text[32];
		{
			RBX::DataModel::Lock lock(workspace->getDataModel());
			sprintf(text, "t %.4g", getDataModel()->getGameTime());
		}
		ui->SetText(text);
	}
}

// Shows the frame rate in the status bar.
void CRobloxDoc::OnUpdateIndicatorFps(CCmdUI* ui)
{
	if (getDataModel())
	{
		char text[32];
		RBX::DataModel::Lock lock(workspace->getDataModel());
		sprintf(text, "%.3gfps", getDataModel()->getFrameRate());
		ui->SetText(text);
	}
}

inline bool RBX::ScriptContext::hasState() const
{
	return globalState != 0;
}

// Enable script operations when a Lua state exists.
void CRobloxDoc::OnUpdateToolsGc(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	ui->Enable(context && context->hasState());
}

// Display active script thread count.
void CRobloxDoc::OnUpdateScriptThreads(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		char text[32];
		sprintf(text, "%d threads", context->getThreadCount());
		ui->SetText(text);
		ui->Enable(TRUE);
	}
	else
	{
		ui->SetText("");
		ui->Enable(FALSE);
	}
}

// Display simulation duty cycle.
void CRobloxDoc::OnUpdateIndicatorDutyCycle(CCmdUI* ui)
{
	if (getDataModel())
	{
		RBX::DataModel::Lock lock(workspace->getDataModel());
		double value = getDataModel()->getDutyCycle() * 100.0;
		char text[32];
		sprintf(text, "%.3g%%", value);
		ui->SetText(text);
	}
}

// Display script allocator heap usage.
void CRobloxDoc::OnUpdateScriptMemory(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		size_t bytes, blocks;
		context->allocator->getHeapStats(bytes, blocks);
		std::string text = RBX::Log::formatMem(bytes);
		ui->SetText(text.c_str());
		ui->Enable(TRUE);
	}
	else
	{
		ui->SetText("");
		ui->Enable(FALSE);
	}
}

// Collect Lua garbage and report allocator and thread totals.
void CRobloxDoc::OnToolsGc()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	if (context && context->allocator)
	{
		context->gc();
		size_t bytes, blocks;
		context->allocator->getHeapStats(bytes, blocks);
		std::string heap = RBX::Log::formatMem(bytes);
		unsigned int threads = context->getThreadCount();
		RBX::StandardOut::singleton()->print(
		    RBX::MESSAGE_INFO, "Script heap %s (%d blocks), %d threads", heap.c_str(), blocks, threads);
	}
}

// Enable abuse reporting when the players service supports it.
void CRobloxDoc::OnUpdateToolsReportAbuse(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::Network::Players>()->canReportAbuse() != 0);
}

// Save selected instances to a model file.
void CRobloxDoc::OnFileSaveSelectionAsModel()
{
	CString filter;
	filter.LoadString(IDS_MODELFILTER);
	CFileDialog dialog(FALSE, "rbxm", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		ATL::CComBSTR filename((LPCSTR)dialog.GetPathName());
		workspace->SaveSelectionToFile(filename);
	}
}

// Open native publish dialogs.
void CRobloxDoc::OnFilePublishAsPlace()
{
	CPublishAsPlaceDialog dialog(workspace, 0);
	dialog.DoModal();
}

void CRobloxDoc::OnFilePublishSelectionToRoblox()
{
	CSaveModelToRobloxDialog dialog(workspace, 0);
	dialog.DoModal();
}

// Show the in-game abuse report dialog.
void CRobloxDoc::OnToolsReportAbuse()
{
	CRobloxDHtmlDialog dialog(0x7b, applicationBaseUrl() + "/AbuseReport/InGameChat.aspx", 0);
	dialog.SetExternalDispatch(workspace);
	dialog.DoModal();
}

// Launches a copy of the place in Play Solo mode.
void CRobloxDoc::OnToolsTestPlaySolo()
{
	try
	{
		launch(
		    copyDocument(this, "Visit"), (" -script \"loadfile('" + applicationBaseUrl() + "/game/visit.ashx')()\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Launches a test server for a copy of the place.
void CRobloxDoc::OnToolsTestStartServer()
{
	try
	{
		launch(copyDocument(this, "Server"),
		    (" -script \"loadfile('" + applicationBaseUrl() + "/game/gameserver.ashx')(0, 53640)\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Launches a test player that joins the local server.
void CRobloxDoc::OnToolsTestStartPlayer()
{
	try
	{
		launch(
		    NULL, (" -script \"loadfile('" + applicationBaseUrl() + "/game/join.ashx?UserID=0&serverPort=53640')()\""));
	}
	catch (std::exception& e)
	{
		AfxMessageBox(e.what(), MB_OK, 0);
	}
}

// Stop simulation, restore the saved place and rebuild joints.
void CRobloxDoc::OnRunReset()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	if (getDataModel()->create<RBX::RunService>()->getRunState() != RBX::RS_NORMAL)
	{
		documentRunService(getDataModel())->setRunState(RBX::RS_NORMAL);
		getDataModel()->clearContents();
		SerializerV2::load(savedState.get(), getDataModel().get());
		getDataModel()->getWorkspace()->joinAllHack();
		savedState.reset();
	}
}

// Insert a model file into the current place.
void CRobloxDoc::OnInsertIntoFromFile()
{
	CString filter;
	filter.LoadString(IDS_MODELFILTER);
	CFileDialog dialog(TRUE, "rbxm", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream input(dialog.GetPathName(), std::ios::in | std::ios::binary);
		RBX::DataModel::Lock lock(workspace->getDataModel());
		workspace->insert(input, true);
	}
}

// Pause the current simulation.
void CRobloxDoc::OnRunPause()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	documentRunService(getDataModel())->setRunState(RBX::RS_PAUSED);
}

// Snapshot before entering play, then start simulation.
void CRobloxDoc::OnRunRun()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	if (getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_NORMAL)
	{
		savedState.reset(SerializerV2::newRootElement());
		getDataModel()->writeChildren(savedState.get());
	}
	documentRunService(getDataModel())->setRunState(RBX::RS_RUNNING);
}

// Preserve original save guard before calling MFC.
BOOL CRobloxDoc::DoSave(LPCTSTR path, BOOL replace)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	return CDocument::DoSave(path, replace);
}

// Save through the native COM workspace.
BOOL CRobloxDoc::OnSaveDocument(LPCTSTR path)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	if (workspace->SaveToFile(ATL::CComBSTR(path)) != 0)
		return FALSE;
	SetModifiedFlag(FALSE);
	return TRUE;
}

// Reject cached paths, then load and enable history.
BOOL CRobloxDoc::OnOpenDocument(LPCTSTR path)
{
	{
		char folder[MAX_PATH];
		if (SHGetFolderPathA(0, CSIDL_INTERNET_CACHE, 0, 0, folder) == S_OK)
		{
			CString relative;
			char* buffer = relative.GetBuffer(MAX_PATH);
			BOOL result = PathRelativePathToA(buffer, folder, FILE_ATTRIBUTE_DIRECTORY, path, 0);
			relative.ReleaseBuffer();
			if (result)
			{
				bool inCache = relative.Left(2).Compare(".\\") == 0;
				if (inCache)
					return FALSE;
			}
		}
	}
	DeleteContents();
	initializeCommands();
	SetModifiedFlag(TRUE);
	try
	{
		std::ifstream input(path, std::ios::in | std::ios::binary);
		workspace->load(input);
		SetModifiedFlag(FALSE);
		RBX::DataModel::Lock lock(workspace->getDataModel());
		RBX::ChangeHistoryService* history = workspace->getDataModel()->create<RBX::ChangeHistoryService>();
		history->setEnabled(true);
		return TRUE;
	}
	catch (const std::exception& error)
	{
		LogManager::ReportException(error);
		ReportSaveLoadException(path, 0, FALSE, 0xf101);
		return FALSE;
	}
}

// Keep document and DataModel titles in sync.
void CRobloxDoc::SetTitle(LPCTSTR title)
{
	CDocument::SetTitle(title);
	if (workspace)
	{
		std::string name(title);
		workspace->getDataModel()->setName(name);
	}
}

// Query dirty state while holding the DataModel lock.
BOOL CRobloxDoc::IsModified()
{
	if (getDataModel())
	{
		RBX::DataModel::Lock lock(getDataModel());
		return getDataModel()->isDirty();
	}
	return FALSE;
}

// Synchronize MFC modification flag with native IDataState.
void CRobloxDoc::SetModifiedFlag(BOOL modified)
{
	m_bModified = modified;
	if (workspace)
		workspace->getDataModel()->setDirty(modified == TRUE);
}

void CRobloxDoc::OnCloseDocument()
{
	CDocument::OnCloseDocument();
}

// Deletes the verbs and tears down the data model on document close.
void CRobloxDoc::DeleteContents()
{
	{
		RBX::DataModel::Lock lock(getDataModel());
		std::vector<RBX::Verb*>::iterator it = ownedVerbs.begin();
		std::vector<RBX::Verb*>::iterator last = ownedVerbs.end();
		for (; it != last; ++it)
			delete *it;
		ownedVerbs.erase(ownedVerbs.begin(), ownedVerbs.end());
		standardVerbs.reset();
	}
	if (workspace)
	{
		workspace->cleanup();
		static_cast<IWorkspace*>(workspace)->Release();
		workspace = 0;
	}
	if (activeRobloxDoc == this)
		setActiveDocument(1, this);
	CDocument::DeleteContents();
}

// Creates a new place and its commands, reporting errors.
BOOL CRobloxDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
	try
	{
		initializeCommands();
	}
	catch (std::exception& error)
	{
		LogManager::ReportException(error);
		AfxMessageBox("An error occured while creating the document", MB_ICONEXCLAMATION, 0);
		return FALSE;
	}
	SetModifiedFlag(FALSE);
	return TRUE;
}

inline const RBX::Name& RBX::Verb::getName() const
{
	return name;
}

// External verb ownership stays with its container.
void CRobloxDoc::bindExisting(UINT id, RBX::Verb* verb)
{
	if (verb)
	{
		const RBX::Name* name = &verb->getName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
	else
	{
		const RBX::Name* name = &RBX::Name::getNullName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
}

// Document also tracks the newly owned verb.
void CRobloxDoc::bindOwned(UINT id, RBX::Verb* verb)
{
	if (verb)
	{
		ownedVerbs.push_back(verb);
		commandNames[static_cast<DWORD>(id)] = &verb->getName();
	}
	else
	{
		const RBX::Name* name = &RBX::Name::getNullName();
		commandNames[static_cast<DWORD>(id)] = name;
	}
}

// Route mapped commands through the workspace verb container.
template<>
BOOL VerbBinder<CRobloxDoc, CDocument>::OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info)
{
	if (code == 0 || code == -1)
	{
		std::map<UINT, const RBX::Name*>::iterator it = commandNames.find(id);
		if (it != commandNames.end() && it->second)
		{
			CRobloxDoc* doc = static_cast<CRobloxDoc*>(this);
			boost::shared_ptr<RBX::DataModel> model = doc->getDataModel();
			RBX::DataModel::Lock lock(model);
			const RBX::Name* name = it->second;
			RBX::VerbContainer* verbs = doc->getVerbContainer();
			RBX::Verb* verb = verbs ? verbs->getVerb(*name) : 0;
			if (verb)
			{
				if (code == 0)
				{
					try
					{
						verb->doIt(model ? static_cast<RBX::IDataState*>(model.get()) : 0);
					}
					catch (std::exception& error)
					{
						AfxMessageBox(error.what(), MB_OK, 0);
					}
				}
				else
				{
					CCmdUI* ui = static_cast<CCmdUI*>(extra);
					ui->Enable(verb->isEnabled() ? TRUE : FALSE);
					ui->SetCheck(verb->isChecked() ? 1 : 0);
				}
			}
			return TRUE;
		}
	}
	return CDocument::OnCmdMsg(id, code, extra, info);
}

// Imports an LDraw file by converting it to a Lua script and running it.
void CRobloxDoc::OnInsertLDrawFile()
{
	CString filter;
	filter.LoadString(IDS_LDRAWFILTER);
	CFileDialog dlg(TRUE, "ldr", 0, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter, 0, 0, TRUE);
	if (dlg.DoModal() == IDOK)
	{
		RBX::LDraw2Lua::LDrawParser parser(dlg.GetPathName());
		std::ostringstream stream(std::ios_base::out);
		parser.parse(stream);
		stream.flush();
		try
		{
			RBX::DataModel::Lock request(workspace->getDataModel());
			RBX::Reflection::ValueCollection args;
			std::string script = stream.str();
			getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
			    RBX::Security::LocalGUI, script.c_str(), "LDraw", args);
		}
		catch (std::exception& e)
		{
			AfxMessageBox(e.what(), MB_ICONHAND);
		}
	}
}

static RBX::ContentProvider* contentProvider(RBX::DataModel* model)
{
	return model ? model->create<RBX::ContentProvider>() : NULL;
}

// Reads a local or content URL file and runs its contents.
int CRobloxDoc::loadFile(std::string path)
{
	if (RBX::ContentProvider::isUrl(path.c_str()))
		path = contentProvider(getDataModel().get())->getFile(RBX::ContentId(path.c_str()));
	CString contents;
	{
		CFile file(path.c_str(), CFile::modeRead);
		char buffer[0x1000];
		unsigned count;
		do
		{
			count = file.Read(buffer, 0xfff);
			buffer[count] = 0;
			contents += buffer;
		} while (count);
	}
	return loadFromString(std::string((const char*)contents));
}

// Runs a string as a Lua script in the data model.
int CRobloxDoc::loadFromString(std::string text)
{
	RBX::DataModel::Lock lock(getDataModel());
	RBX::Reflection::ValueCollection args;
	try
	{
		getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
		    RBX::Security::LocalGUI, text.c_str(), "Doc script", args);
		return 1;
	}
	catch (std::exception&)
	{
		return 0;
	}
}

// Runs the command bar text and keeps a ten-entry history.
void CRobloxDoc::OnExecuteCommandLine(NMHDR* header, LRESULT* result)
{
	CXTPControlComboBox* combo = static_cast<CXTPControlComboBox*>(reinterpret_cast<NMXTPCONTROL*>(header)->pControl);
	if (combo->GetType() != xtpControlComboBox)
		return;
	std::string script(combo->GetEditText());
	if (combo->FindString(-1, script.c_str()) == -1)
	{
		combo->InsertString(0, script.c_str());
		if (combo->GetCount() > 10)
			combo->DeleteItem(combo->GetCount() - 1);
	}
	combo->SetEnabled(FALSE);
	RBX::StandardOut::singleton()->print(RBX::MESSAGE_OUTPUT, "> %s", script.c_str());
	try
	{
		if (RBX::ContentProvider::isUrl(script))
		{
			std::auto_ptr<std::istream> stream(RBX::ServiceProvider::create<RBX::ContentProvider>(getDataModel().get())
			        ->getContent(RBX::ContentId(script)));
			std::ostringstream buffer;
			boost::iostreams::copy(*stream, buffer, 4096);
			script = buffer.str();
		}
		RBX::DataModel::Lock lock(getDataModel());
		workspace->getDataModel()->create<RBX::ScriptContext>()->executeInNewThread(
		    RBX::Security::CmdLine, script.c_str(), "Cmd");
	}
	catch (std::exception&)
	{
	}
	combo->SetEnabled(TRUE);
	combo->GetEditCtrl()->SetSel(0, -1);
	combo->GetEditCtrl()->SetFocus();
	*result = 1;
}

// Pauses the game and asks whether to save a modified place.
BOOL CRobloxDoc::SaveModified()
{
	if (!workspace || !workspace->getDataModel())
		return TRUE;
	if (!IsModified())
		return TRUE;
	RBX::DataModel::Lock request(getDataModel());
	bool wasRunning =
	    RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->getRunState() == RBX::RS_RUNNING;
	RBX::ServiceProvider::create<RBX::RunService>(getDataModel().get())->setRunState(RBX::RS_PAUSED);
	RBX::Visit* visit = RBX::ServiceProvider::find<RBX::Visit>(getDataModel().get());
	if (!visit || visit->getUploadUrl() == "NoVisit")
	{
		SetForegroundWindow(AfxGetMainWnd()->m_hWnd);
		return CDocument::SaveModified();
	}
	if (visit->getUploadUrl().size() == 0)
		return TRUE;
	FlashWindow(AfxGetMainWnd()->m_hWnd, FALSE);
	CUploadPlaceDialog dlg(workspace, 0);
	int result = dlg.DoModal() == IDOK;
	if (!result && wasRunning)
		RBX::ServiceProvider::create<RBX::RunService>(workspace->getDataModel().get())->setRunState(RBX::RS_RUNNING);
	return result;
}

CPublishAsPlaceDialog::CPublishAsPlaceDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/IDE/Upload.aspx", parent)
{
}

CSaveModelToRobloxDialog::CSaveModelToRobloxDialog(IDispatch* dispatch, CWnd* parent)
    : CSaveToRobloxDialog(dispatch, applicationBaseUrl() + "/UI/Save.aspx?type=Model", parent)
{
}

ActiveDocView::ActiveDocView()
{
	activeDocViews.insert(this);
}

ActiveDocView::~ActiveDocView()
{
	activeDocViews.erase(this);
}

CRobloxDoc* activeRobloxDoc = 0;
std::set<ActiveDocView*> activeDocViews;
boost::shared_ptr<RBX::DataModel> activeDocDataModel;

// Records or clears the active document and its data model.
void setActiveDocument(bool active, CRobloxDoc* document)
{
	boost::shared_ptr<RBX::DataModel> previous(activeDocDataModel);
	if (active)
	{
		activeRobloxDoc = document;
		activeDocDataModel = document->getDataModel();
	}
	else
	{
		if (document == activeRobloxDoc)
			activeRobloxDoc = NULL;
		if (document->getDataModel() == activeDocDataModel)
			activeDocDataModel.reset();
	}
	if (activeDocDataModel != previous)
	{
		for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
			(*it)->update(activeDocDataModel, previous);
	}
}

// Picks a Lua file and runs it.
void CRobloxDoc::OnToolsExecuteScript()
{
	CString filter;
	filter.LoadString(IDS_SCRIPTFILTER);
	CFileDialog dialog(TRUE, "lua", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter);
	if (dialog.DoModal() == IDOK)
		loadFile((const char*)dialog.GetPathName());
}

RBX::StandardVerbs::~StandardVerbs() {}

using namespace RBX;

class ReportAbuseVerb : public Verb
{
	CRobloxDoc* doc;

public:
	ReportAbuseVerb(CRobloxDoc* doc, VerbContainer* container) : Verb(container, "ReportAbuse"), doc(doc)
	{
	}

	virtual bool isEnabled() const;
	virtual void doIt(IDataState*);
};

void ReportAbuseVerb::doIt(IDataState*)
{
	::PostMessage(AfxGetApp()->m_pMainWnd->m_hWnd, WM_COMMAND, ID_TOOLS_REPORTABUSE, 0);
}

bool ReportAbuseVerb::isEnabled() const
{
	DataModel::Lock lock(doc->getDataModel());
	return doc->getDataModel()->create<Network::Players>()->canReportAbuse();
}

// Creates the COM workspace and registers all of the document's commands.
void CRobloxDoc::initializeCommands()
{
	HRESULT hr =
	    ATL::CComObject<CWorkspace>::CreateInstance(reinterpret_cast<ATL::CComObject<CWorkspace>**>(&workspace));
	if (hr == S_OK)
	{
	}
	else
		throw std::runtime_error("Unable to create CWorkspace");
	workspace->AddRef();
	boost::shared_ptr<DataModel> dm = workspace->getDataModel();
	DataModel::Lock lock(dm);
	{
		std::string documentName(m_strTitle);
		dm->setName(documentName);
	}
	standardVerbs.reset(new StandardVerbs(dm.get()));
	ownedVerbs.push_back(new ReportAbuseVerb(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new ExitCommand(this, static_cast<VerbContainer*>(dm.get())));
	ownedVerbs.push_back(new FixedCameraCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanLeftCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraPanRightCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltUpCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraTiltDownCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomInCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomOutCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraCenterCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraZoomExtentsCommand(workspace->getWorkspace()));
	ownedVerbs.push_back(new CameraModelViewCommand(workspace->getWorkspace()));
	bindExisting(ID_EDIT_CLEAR, &standardVerbs->deleteSelection);
	bindExisting(ID_EDIT_SELECT_ALL, &standardVerbs->selectAll);
	bindExisting(ID_EDIT_DUPLICATE, &standardVerbs->duplicate);
	bindExisting(ID_EDIT_UNLOCKALL, &standardVerbs->allCanSelect);
	bindExisting(ID_EDIT_LOCK, &standardVerbs->canNotSelect);
	bindExisting(ID_TOOLS_JOINSELECTEDBRICKS, &standardVerbs->join);
	bindExisting(ID_TOOLS_FORCEASSERTION, &standardVerbs->forceAssertion);
	bindExisting(ID_TOOLS_ENGINESTATS, &standardVerbs->engineStats);
	{
		const Name& name = Name::lookup("Group");
		commandNames[ID_FORMAT_GROUP] = &name;
	}
	{
		const Name& name = Name::lookup("UnGroup");
		commandNames[ID_FORMAT_UNGROUP] = &name;
	}
	{
		const Name& name = Name::lookup("WeldSelection");
		commandNames[ID_FORMAT_GLUETOWELDS] = &name;
	}
	{
		const Name& name = Name::lookup("SnapSelection");
		commandNames[ID_FORMAT_WELDTOSNAPS] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionRotate");
		commandNames[ID_FORMAT_ROTATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionTilt");
		commandNames[ID_FORMAT_TILT] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpBrick");
		commandNames[ID_SELECTION_UPBRICK] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionUpPlate");
		commandNames[ID_SELECTION_UPPLATE] = &name;
	}
	{
		const Name& name = Name::lookup("SelectionDown");
		commandNames[ID_SELECTION_DOWN] = &name;
	}
	bindExisting(ID_FORMAT_SETMODELFRONT, &standardVerbs->toolModelSetFront);
	bindExisting(ID_FORMAT_SETMODELPRIMARYPART, &standardVerbs->toolModelSetPrimaryPart);
	bindOwned(ID_EDIT_CUT, new CutVerb(dm.get()));
	bindOwned(ID_EDIT_COPY, new CopyVerb(dm.get()));
	bindOwned(ID_EDIT_PASTE, new PasteVerb(dm.get(), false));
	bindOwned(ID_EDIT_PASTEINTO, new PasteVerb(dm.get(), true));
	bindOwned(ID_INSERT_DECAL, new InsertDecal(dm.get(), "InsertDecal"));
	bindOwned(ID_INSERT_TEXTURE, new InsertTexture(dm.get()));
	bindOwned(ID_INSERT_OBJECT, new InsertObject(dm.get()));
	bindOwned(ID_INSERT_SERVICE, new InsertService(dm.get()));
	bindExisting(ID_INSERT_CLEARSTARTERPACK, &standardVerbs->clearStarterpack);
	bindExisting(ID_INSERT_CLEARBACKPACK, &standardVerbs->clearBackpack);
	{
		const Name& name = Name::lookup("FillTool");
		commandNames[ID_TOOL_FILLCOLOR] = &name;
	}
	const Name& name = Name::lookup("DropperTool");
	commandNames[ID_TOOL_PICKCOLOR] = &name;
	bindExisting(ID_TOOL_DRAG, &standardVerbs->toolArrow);
	bindExisting(ID_TOOL_RESIZE, &standardVerbs->toolResize);
	bindExisting(ID_TOOL_MOVE, &standardVerbs->toolAxisMove);
	bindExisting(ID_TOOL_LOCK, &standardVerbs->toolLock);
	bindExisting(ID_TOOL_ANCHOR, &standardVerbs->toolAnchor);
	bindExisting(ID_TOOL_GLUESURFACE, &standardVerbs->toolGlue);
	bindExisting(ID_TOOL_SMOOTHSURFACE, &standardVerbs->toolFlat);
	bindExisting(ID_TOOL_WELDSURFACE, &standardVerbs->toolWeld);
	bindExisting(ID_TOOL_STUDS, &standardVerbs->toolStuds);
	bindExisting(ID_TOOL_INLET, &standardVerbs->toolInlet);
	bindExisting(ID_TOOL_MOTORSURFACE, &standardVerbs->toolRightMotor);
	bindExisting(ID_TOOL_HINGESURFACE, &standardVerbs->toolHinge);
}

#include "CBrowserFrameWnd.h"
#include "CBrowserDoc.h"

IMPLEMENT_DYNCREATE(CBrowserFrameWnd, CXTPFrameWnd)

BEGIN_MESSAGE_MAP(CBrowserFrameWnd, CFrameWnd)
ON_WM_DESTROY()
ON_WM_CREATE()
ON_WM_NCDESTROY()
END_MESSAGE_MAP()

// drop the frame's menu and give the pane a clean (borderless, no client edge) look.
int CBrowserFrameWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;
	CMenu* menu = GetMenu();
	if (menu && ::IsMenu(menu->m_hMenu))
	{
		menu->DestroyMenu();
		SetMenu(NULL);
	}
	CWnd* pane = GetDescendantWindow(m_hWnd, AFX_IDW_PANE_FIRST, TRUE);
	pane->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	pane->ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}

inline CNullDoc::CNullDoc() {}

IMPLEMENT_DYNCREATE(CNullDoc, CDocument)

void CNullDoc::OnUpdateDisabledCommand(CCmdUI* command)
{
	command->Enable(FALSE);
}

BOOL CNullDoc::IsModified()
{
	return FALSE;
}

BOOL CNullDoc::SaveModified()
{
	return TRUE;
}

BEGIN_MESSAGE_MAP(CNullDoc, CDocument)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(ID_FILE_SAVE_AS, OnUpdateDisabledCommand)
ON_UPDATE_COMMAND_UI(32950, OnUpdateDisabledCommand)
END_MESSAGE_MAP()
