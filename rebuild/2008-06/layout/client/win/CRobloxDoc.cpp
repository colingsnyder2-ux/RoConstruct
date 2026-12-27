// CRobloxDoc.cpp
// MFC document for a place: loading, saving, menu commands, test play and script execution.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <XTToolkitPro.h>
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
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "ActiveDocView.h"

extern template void boost::iostreams::detail::basic_buffer<char>::resize(int);

IMPLEMENT_DYNCREATE(CRobloxDoc, CDocument)

// INFERRED: handler names follow the command's menu or toolbar text.
BEGIN_MESSAGE_MAP(CRobloxDoc, CDocument)
ON_COMMAND(0x8025, OnFileSaveSelectionAsModel)
ON_UPDATE_COMMAND_UI(0x8025, OnUpdateHasSelection)
ON_COMMAND(ID_EDIT_UNDO, OnEditUndo)
ON_UPDATE_COMMAND_UI(ID_EDIT_UNDO, OnUpdateEditUndo)
ON_COMMAND(ID_EDIT_REDO, OnEditRedo)
ON_UPDATE_COMMAND_UI(ID_EDIT_REDO, OnUpdateEditRedo)
ON_COMMAND(0x80b6, OnFilePublishAsPlace)
ON_UPDATE_COMMAND_UI(0x80b6, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x80b7, OnUpdateHasSelection)
ON_COMMAND(0x80b7, OnFilePublishSelectionToRoblox)
ON_NOTIFY(0x64, 0x80c3, OnExecuteCommandLine)
ON_UPDATE_COMMAND_UI(0x80c3, OnUpdateAlwaysEnable)
ON_COMMAND(0x80c7, OnRunPause)
ON_UPDATE_COMMAND_UI(0x80c7, OnUpdateRunPause)
ON_COMMAND(0x80c8, OnRunReset)
ON_UPDATE_COMMAND_UI(0x80c8, OnUpdateRunReset)
ON_COMMAND(0x80c6, OnRunRun)
ON_UPDATE_COMMAND_UI(0x80c6, OnUpdateRunRun)
ON_UPDATE_COMMAND_UI(0xbb, OnUpdateIndicatorGameTime)
ON_UPDATE_COMMAND_UI(0xbe, OnUpdateIndicatorFps)
ON_UPDATE_COMMAND_UI(0xd1, OnUpdateIndicatorDutyCycle)
ON_UPDATE_COMMAND_UI(0x80da, OnUpdateToolsGc)
ON_COMMAND(0x80da, OnToolsGc)
ON_UPDATE_COMMAND_UI(0x80f6, OnUpdateScriptThreads)
ON_UPDATE_COMMAND_UI(0x80db, OnUpdateScriptMemory)
ON_COMMAND(0x80f1, OnToolsExecuteScript)
ON_UPDATE_COMMAND_UI(0x80f1, OnUpdateAlwaysEnable)
ON_COMMAND(0x80f8, OnInsertLDrawFile)
ON_UPDATE_COMMAND_UI(0x80f8, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x8021, OnUpdateAlwaysEnable)
ON_COMMAND(0x8021, OnInsertIntoFromFile)
ON_COMMAND(0x8100, OnToolsReportAbuse)
ON_UPDATE_COMMAND_UI(0x8100, OnUpdateToolsReportAbuse)
ON_COMMAND(0x8104, OnToolsTestPlaySolo)
ON_UPDATE_COMMAND_UI(0x8104, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x8108, OnUpdateAlwaysEnable)
ON_COMMAND(0x8108, OnToolsTestStartServer)
ON_COMMAND(0x8109, OnToolsTestStartPlayer)
ON_UPDATE_COMMAND_UI(0x8109, OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

void reportDocumentException(const std::exception&);
CString applicationBaseUrl();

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

void AFXAPI AfxGetModuleShortFileName(HINSTANCE, CString&);

// Starts another copy of the program on a file with extra arguments.
static __declspec(noinline) void launch(const char* first, const char* second)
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

extern CRobloxDoc* currentDocument;
void setCurrentDocument(bool, CRobloxDoc*);

// Native predicates 00495e60/00495e70 resolve to NetworkClient/NetworkServer lookups.

// False on a network client that is not also the server.
inline bool canSaveDocument(RBX::DataModel* model)
{
	if (RBX::Network::Client::clientIsPresent(model, true) && !RBX::Network::Server::serverIsPresent(model, true))
		return false;
	return true;
}

CRobloxDoc::CRobloxDoc() : standardVerbs(0), workspace(0) {}

// 00451940: DeleteContents owns the workspace/verb cleanup before destruction.
CRobloxDoc::~CRobloxDoc()
{
	delete standardVerbs;
}

// Returns the workspace's data model, or null.
boost::shared_ptr<RBX::DataModel> CRobloxDoc::getDataModel()
{
	if (workspace)
		return workspace->getDataModel();
	return boost::shared_ptr<RBX::DataModel>();
}

// 00450890
inline RBX::VerbContainer* workspaceVerbs(RBX::Workspace* root)
{
	return root;
}

RBX::VerbContainer* CRobloxDoc::getVerbContainer()
{
	return workspaceVerbs(getDataModel()->getWorkspace());
}

// 0042e550: common update handler used by several document commands.
void CRobloxDoc::OnUpdateAlwaysEnable(CCmdUI* ui)
{
	ui->Enable(TRUE);
}

inline RBX::RunService* documentRunService(const boost::shared_ptr<RBX::DataModel>& model)
{
	return model ? model->create<RBX::RunService>() : 0;
}

// 00453670: invoke undo under the document model lock.
void CRobloxDoc::OnEditUndo()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->unplay();
}

// 004538b0: redo the next recorded change.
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
	caption.Format(0x82, name.c_str());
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
	caption.Format(0x83, name.c_str());
	ui->SetText(caption);
}

// 00453af0: enable command when selection has entries.
void CRobloxDoc::OnUpdateHasSelection(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::Selection* selected = RBX::ServiceProvider::create<RBX::Selection>(workspace->getDataModel().get());
	ui->Enable(selected->selection->size() > 0);
}

// 00454040: pause is available while simulation runs.
void CRobloxDoc::OnUpdateRunPause(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_RUNNING);
}

// 00454170: stop is available for local simulation without a local player.
void CRobloxDoc::OnUpdateRunReset(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunState state = getDataModel()->create<RBX::RunService>()->getRunState();
	bool player = RBX::Network::Players::findLocalPlayer(getDataModel().get()) != 0;
	ui->Enable(state && !player);
}

// 00454300: run is unavailable for remote clients or an active simulation.
void CRobloxDoc::OnUpdateRunRun(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunService* state = getDataModel()->create<RBX::RunService>();
	bool client = RBX::Network::Client::clientIsPresent(getDataModel().get(), true);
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
		{
			RBX::DataModel::Lock lock(workspace->getDataModel());
			sprintf(text, "%.3gfps", getDataModel()->getFrameRate());
			ui->SetText(text);
		}
	}
}

inline bool RBX::ScriptContext::hasState() const
{
	return globalState != 0;
}

// 00454490: enable script operations when a Lua state exists.
void CRobloxDoc::OnUpdateToolsGc(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	ui->Enable(context && context->hasState());
}

// 004547b0: display active script thread count.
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

// 00450d90: display simulation duty cycle.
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

// 00454920: display script allocator heap usage.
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

// 004545d0: collect Lua garbage and report allocator and thread totals.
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

// 00454f30: enable abuse reporting when the players service supports it.
void CRobloxDoc::OnUpdateToolsReportAbuse(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::Network::Players>()->canReportAbuse() != 0);
}

// 0044f7c0: save selected instances to a model file.
void CRobloxDoc::OnFileSaveSelectionAsModel()
{
	CString filter;
	filter.LoadString(184);
	CFileDialog dialog(FALSE, "rbxm", NULL, 6, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		ATL::CComBSTR filename((LPCSTR)dialog.GetPathName());
		workspace->SaveSelectionToFile(filename);
	}
}

// 0044fc50 / 0044fcc0: open native publish dialogs.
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

// 0044fd30: show the in-game abuse report dialog.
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
		AfxMessageBox(e.what(), 0, 0);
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
		AfxMessageBox(e.what(), 0, 0);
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
		AfxMessageBox(e.what(), 0, 0);
	}
}

// 00455580: stop simulation, restore the saved place and rebuild joints.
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

// 00450f30: insert a model file into the current place.
void CRobloxDoc::OnInsertIntoFromFile()
{
	CString filter;
	filter.LoadString(184);
	CFileDialog dialog(TRUE, "rbxm", NULL, 6, filter, NULL, 0, TRUE);
	if (dialog.DoModal() == IDOK)
	{
		std::ifstream input(dialog.GetPathName(), std::ios::in | std::ios::binary);
		RBX::DataModel::Lock lock(workspace->getDataModel());
		workspace->insert(input, true);
	}
}

// 00455460: pause the current simulation.
void CRobloxDoc::OnRunPause()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	documentRunService(getDataModel())->setRunState(RBX::RS_PAUSED);
}

// 00455820: snapshot before entering play, then start simulation.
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

// 0044f8d0: preserve original save guard before calling MFC.
BOOL CRobloxDoc::DoSave(LPCTSTR path, BOOL replace)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	return CDocument::DoSave(path, replace);
}

// 0044f9b0: save through the native COM workspace.
BOOL CRobloxDoc::OnSaveDocument(LPCTSTR path)
{
	if (!canSaveDocument(workspace->getDataModel().get()))
		return FALSE;
	if (workspace->SaveToFile(ATL::CComBSTR(path)) != 0)
		return FALSE;
	SetModifiedFlag(FALSE);
	return TRUE;
}

// 004533f0: reject cached paths, then load and enable history.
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
		reportDocumentException(error);
		ReportSaveLoadException(path, 0, FALSE, 0xf101);
		return FALSE;
	}
}

// 0044fb80: keep document and DataModel titles in sync.
void CRobloxDoc::SetTitle(LPCTSTR title)
{
	CDocument::SetTitle(title);
	if (workspace)
	{
		std::string name(title);
		workspace->getDataModel()->setName(name);
	}
}

// 004508f0: query dirty state while holding the DataModel lock.
BOOL CRobloxDoc::IsModified()
{
	if (getDataModel())
	{
		RBX::DataModel::Lock lock(getDataModel());
		return getDataModel()->isDirty();
	}
	return FALSE;
}

// 0044fad0: synchronize MFC modification flag with native IDataState.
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
		RBX::StandardVerbs* old = standardVerbs;
		standardVerbs = 0;
		delete old;
	}
	if (workspace)
	{
		workspace->cleanup();
		static_cast<IWorkspace*>(workspace)->Release();
		workspace = 0;
	}
	if (currentDocument == this)
		setCurrentDocument(1, this);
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
		reportDocumentException(error);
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

// 00451a10: external verb ownership stays with its container.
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

// 00451a60: document also tracks the newly owned verb.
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

// 00451690: route mapped commands through the workspace verb container.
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
						AfxMessageBox(error.what(), 0, 0);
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
	filter.LoadString(0x8d);
	CFileDialog dlg(TRUE, "ldr", 0, 6, filter, 0, 0, TRUE);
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
	CPublishAsPlaceDialog dlg(workspace, 0);
	int result = dlg.DoModal() == IDOK;
	if (!result && wasRunning)
		RBX::ServiceProvider::create<RBX::RunService>(workspace->getDataModel().get())->setRunState(RBX::RS_RUNNING);
	return result;
}

// Original 004060d0 returns the application-owned base URL CString.
CString applicationBaseUrl();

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

void ActiveDocView::refresh()
{
	update(activeDocDataModel, boost::shared_ptr<RBX::DataModel>());
}

CRobloxDoc* currentDocument = 0;
CRobloxDoc* activeRobloxDoc = 0;
std::set<ActiveDocView*> activeDocViews;
boost::shared_ptr<RBX::DataModel> activeDocDataModel;

// Records or clears the current document and its data model.
void setCurrentDocument(bool makeCurrent, CRobloxDoc* document)
{
	boost::shared_ptr<RBX::DataModel> oldDataModel(activeDocDataModel);
	if (makeCurrent)
	{
		currentDocument = document;
		activeDocDataModel = document->getDataModel();
	}
	else
	{
		if (document == currentDocument)
			currentDocument = 0;
		if (document->getDataModel() == activeDocDataModel)
			activeDocDataModel.reset();
	}
	if (activeDocDataModel != oldDataModel)
		for (std::set<ActiveDocView*>::iterator it = activeDocViews.begin(); it != activeDocViews.end(); ++it)
			(*it)->update(activeDocDataModel, oldDataModel);
}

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
	filter.LoadString(0xd0);
	CFileDialog dialog(TRUE, "lua", NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, filter);
	if (dialog.DoModal() == IDOK)
		loadFile((const char*)dialog.GetPathName());
}
