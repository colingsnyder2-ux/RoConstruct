// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include <afxwin.h>
#include <afxole.h>
#include <afxcmn.h>
#include <afxext.h>
#include <afxmt.h>
#include <XTToolkitPro.h>
#include <sstream>
#include <boost/iostreams/copy.hpp>
#include "util/NativeContentProvider.h"
#include "CRobloxDoc.h"
#include "CWorkspace.h"
#include "v8datamodel/DataModel.h"
#include "script/ScriptContext.h"
#include "util/StandardOut.h"
#include <afxdlgs.h>
#include <afxpriv.h>
#include "v8xml/XmlElement.h"
#include "v8xml/SerializerV2.h"
#include "v8tree/Verb.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/ChangeHistoryService.h"
#include "v8datamodel/Visit.h"
#include "CSaveToRobloxDialog.h"
#include "StandardVerbs.h"
#include "util/RunStateOwner.h"
#include "util/FileSystem.h"
#include "util/Log.h"
#include "Network/Players.h"
#include "CUploadPlaceDialog.h"
#include <exception>
#include <fstream>
#include <shlobj.h>
#include <shlwapi.h>
#include "util/LDrawParser.h"
#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "ActiveDocView.h"

IMPLEMENT_DYNCREATE(CRobloxDoc, CDocument)

BEGIN_MESSAGE_MAP(CRobloxDoc, CDocument)
ON_COMMAND(0x8025, handle_44f7c0)
ON_UPDATE_COMMAND_UI(0x8025, handle_453af0)
ON_COMMAND(0xe12b, handle_453670)
ON_UPDATE_COMMAND_UI(0xe12b, handle_453750)
ON_COMMAND(0xe12c, handle_4538b0)
ON_UPDATE_COMMAND_UI(0xe12c, handle_453990)
ON_COMMAND(0x80b6, handle_44fc50)
ON_UPDATE_COMMAND_UI(0x80b6, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x80b7, handle_453af0)
ON_COMMAND(0x80b7, handle_44fcc0)
ON_NOTIFY(0x64, 0x80c3, handle_453c30)
ON_UPDATE_COMMAND_UI(0x80c3, OnUpdateAlwaysEnable)
ON_COMMAND(0x80c7, handle_455460)
ON_UPDATE_COMMAND_UI(0x80c7, handle_454040)
ON_COMMAND(0x80c8, handle_455580)
ON_UPDATE_COMMAND_UI(0x80c8, handle_454170)
ON_COMMAND(0x80c6, handle_455820)
ON_UPDATE_COMMAND_UI(0x80c6, handle_454300)
ON_UPDATE_COMMAND_UI(0xbb, handle_450a70)
ON_UPDATE_COMMAND_UI(0xbe, handle_450c00)
ON_UPDATE_COMMAND_UI(0xd1, handle_450d90)
ON_UPDATE_COMMAND_UI(0x80da, handle_454490)
ON_COMMAND(0x80da, handle_4545d0)
ON_UPDATE_COMMAND_UI(0x80f6, handle_4547b0)
ON_UPDATE_COMMAND_UI(0x80db, handle_454920)
ON_COMMAND(0x80f1, handle_455c30)
ON_UPDATE_COMMAND_UI(0x80f1, OnUpdateAlwaysEnable)
ON_COMMAND(0x80f8, handle_454c90)
ON_UPDATE_COMMAND_UI(0x80f8, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x8021, OnUpdateAlwaysEnable)
ON_COMMAND(0x8021, handle_450f30)
ON_COMMAND(0x8100, handle_44fd30)
ON_UPDATE_COMMAND_UI(0x8100, handle_454f30)
ON_COMMAND(0x8104, handle_4500d0)
ON_UPDATE_COMMAND_UI(0x8104, OnUpdateAlwaysEnable)
ON_UPDATE_COMMAND_UI(0x8108, OnUpdateAlwaysEnable)
ON_COMMAND(0x8108, handle_4501c0)
ON_COMMAND(0x8109, handle_4502b0)
ON_UPDATE_COMMAND_UI(0x8109, OnUpdateAlwaysEnable)
END_MESSAGE_MAP()

void reportDocumentException(const std::exception&);
CString applicationBaseUrl();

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

boost::shared_ptr<RBX::DataModel> CRobloxDoc::getDataModel()
{
	if (workspace)
		return workspace->getDataModel();
	return boost::shared_ptr<RBX::DataModel>();
}

// 00450890: Workspace RTTI places its VerbContainer at +0x2ec.
inline RBX::VerbContainer* workspaceVerbs(RBX::Workspace* root)
{
	return root ? reinterpret_cast<RBX::VerbContainer*>(reinterpret_cast<char*>(root) + 0x2ec) : 0;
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
void CRobloxDoc::handle_453670()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->unplay();
}

// 004538b0: redo the next recorded change.
void CRobloxDoc::handle_4538b0()
{
	boost::shared_ptr<RBX::DataModel> model = workspace->getDataModel();
	RBX::DataModel::Lock lock(model);
	model->create<RBX::ChangeHistoryService>()->play();
}

// Original undo/redo command captions and availability.
void CRobloxDoc::handle_453750(CCmdUI* ui)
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

void CRobloxDoc::handle_453990(CCmdUI* ui)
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
void CRobloxDoc::handle_453af0(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::Selection* selected = RBX::ServiceProvider::create<RBX::Selection>(workspace->getDataModel().get());
	ui->Enable(selected->selection->size() > 0);
}

// 00454040: pause is available while simulation runs.
void CRobloxDoc::handle_454040(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::RunService>()->getRunState() == RBX::RS_RUNNING);
}

// 00454170: stop is available for local simulation without a local player.
void CRobloxDoc::handle_454170(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunState state = getDataModel()->create<RBX::RunService>()->getRunState();
	bool player = RBX::Network::Players::findLocalPlayer(getDataModel().get()) != 0;
	ui->Enable(state && !player);
}

// 00454300: run is unavailable for remote clients or an active simulation.
void CRobloxDoc::handle_454300(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::RunService* state = getDataModel()->create<RBX::RunService>();
	bool client = RBX::Network::Client::clientIsPresent(getDataModel().get(), true);
	ui->Enable(!client && state->getRunState() != RBX::RS_RUNNING);
}

// Original status bar game-time and frame-rate updates.
void CRobloxDoc::handle_450a70(CCmdUI* ui)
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

void CRobloxDoc::handle_450c00(CCmdUI* ui)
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
void CRobloxDoc::handle_454490(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	RBX::ScriptContext* context = RBX::ServiceProvider::find<RBX::ScriptContext>(getDataModel().get());
	ui->Enable(context && context->hasState());
}

// 004547b0: display active script thread count.
void CRobloxDoc::handle_4547b0(CCmdUI* ui)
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
void CRobloxDoc::handle_450d90(CCmdUI* ui)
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
void CRobloxDoc::handle_454920(CCmdUI* ui)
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
void CRobloxDoc::handle_4545d0()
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
void CRobloxDoc::handle_454f30(CCmdUI* ui)
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	ui->Enable(getDataModel()->create<RBX::Network::Players>()->canReportAbuse() != 0);
}

// 0044f7c0: save selected instances to a model file.
void CRobloxDoc::handle_44f7c0()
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
void CRobloxDoc::handle_44fc50()
{
	CPublishAsPlaceDialog dialog(workspace, 0);
	dialog.DoModal();
}

void CRobloxDoc::handle_44fcc0()
{
	CSaveModelToRobloxDialog dialog(workspace, 0);
	dialog.DoModal();
}

// 0044fd30: show the in-game abuse report dialog.
void CRobloxDoc::handle_44fd30()
{
	CRobloxDHtmlDialog dialog(0x7b, applicationBaseUrl() + "/AbuseReport/InGameChat.aspx", 0);
	dialog.SetExternalDispatch(workspace);
	dialog.DoModal();
}

void CRobloxDoc::handle_4500d0()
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

void CRobloxDoc::handle_4501c0()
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

void CRobloxDoc::handle_4502b0()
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
void CRobloxDoc::handle_455580()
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
void CRobloxDoc::handle_450f30()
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
void CRobloxDoc::handle_455460()
{
	RBX::DataModel::Lock lock(workspace->getDataModel());
	documentRunService(getDataModel())->setRunState(RBX::RS_PAUSED);
}

// 00455820: snapshot before entering play, then start simulation.
void CRobloxDoc::handle_455820()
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

void CRobloxDoc::handle_454c90()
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

template class ATL::_ATL_SAFE_ALLOCA_IMPL::CAtlSafeAllocBufferManager<ATL::CCRTAllocator>;
template class RBX::Parent<XmlAttribute>;
template class RBX::Parent<XmlElement>;
template class RBX::Sibling<XmlAttribute>;
template class RBX::Sibling<XmlElement>;
template class boost::scoped_ptr<LuaAllocator>;
template class boost::shared_ptr<RBX::DataModel const>;
template class std::_Container_base_aux_alloc_real<std::allocator<RBX::Verb*> >;
template class std::_Container_base_aux_alloc_real<std::allocator<std::pair<unsigned int const, RBX::Name const*> > >;
template class std::_Tmap_traits<unsigned int, RBX::Name const*, std::less<unsigned int>,
    std::allocator<std::pair<unsigned int const, RBX::Name const*> >, 0>;
template class std::_Tree<std::_Tmap_traits<unsigned int, RBX::Name const*, std::less<unsigned int>,
    std::allocator<std::pair<unsigned int const, RBX::Name const*> >, 0> >;
template class std::_Vector_const_iterator<RBX::Verb*, std::allocator<RBX::Verb*> >;
template class std::_Vector_iterator<RBX::Verb*, std::allocator<RBX::Verb*> >;
template class std::allocator<std::_Tree_nod<std::_Tmap_traits<unsigned int, RBX::Name const*, std::less<unsigned int>,
    std::allocator<std::pair<unsigned int const, RBX::Name const*> >, 0> >::_Node*>;
template class std::allocator<std::pair<unsigned int const, RBX::Name const*> >;
template class std::auto_ptr<XmlElement>;
template class std::vector<RBX::Verb*, std::allocator<RBX::Verb*> >;

void CRobloxDoc::handle_453c30(NMHDR* header, LRESULT* result)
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

template class boost::iostreams::detail::basic_buffer<char, std::allocator<char> >;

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

template class std::pair<std::_Tree<std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>,
                             std::allocator<ActiveDocView*>, 0> >::iterator,
    std::_Tree<
        std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>, std::allocator<ActiveDocView*>, 0> >::iterator>;
template class std::_Container_base_aux_alloc_real<std::allocator<ActiveDocView*> >;
template class std::allocator<ActiveDocView*>;
template class std::allocator<std::_Tree_nod<
    std::_Tset_traits<ActiveDocView*, std::less<ActiveDocView*>, std::allocator<ActiveDocView*>, 0> >::_Node*>;
