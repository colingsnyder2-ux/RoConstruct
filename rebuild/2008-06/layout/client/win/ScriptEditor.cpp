// ScriptEditor.cpp
// CScriptEditor Scintilla Lua editor view and CScriptDoc.
// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
#include "reflection/Metadata.h"
#include "RobloxResource.h"
#include "CObjectBrowser.h"
#include "AuthoringSettings.h"
#include "CClassImages.h"
#include "CRobloxReportView.h"
#include "v8datamodel/DataModel.h"
#include "v8datamodel/Stats.h"
#include "CRobloxDoc.h"
#include "v8tree/ServiceFind.h"
#include "CSecureHtmlView.h"
#include <mshtmdid.h>
#include <atlutil.h>
#include "util/Http.h"
#include "v8xml/XmlSerializer.h"
#include "util/LDrawEntities.h"
#include "CScriptEditor.h"
#include "script/Script.h"
#include "util/ContentProvider.h"
#include <boost/iostreams/copy.hpp>


namespace RBX
{
	// INFERRED: inline copies of the PropertyChanged argument.
	inline Reflection::Property::Property(const Property& other) : ConstProperty(other) {}

	inline PropertyChanged::PropertyChanged(const PropertyChanged& other)
	    : property(Reflection::Property(other.property.getDescriptor(), other.property.getInstance()))
	{
	}
}

#define WM_SCRIPT_RELOAD (WM_USER + 0x65)

IMPLEMENT_DYNCREATE(CScriptEditor, Scintilla::CScintillaView)

BEGIN_MESSAGE_MAP(CScriptEditor, Scintilla::CScintillaView)
ON_WM_CREATE()
ON_COMMAND(ID_SCRIPT_ADDMARKER, &CScriptEditor::OnAddBookmark)
ON_COMMAND(ID_SCRIPT_DELETEMARKER, &CScriptEditor::OnRemoveBookmark)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_DELETEMARKER, &CScriptEditor::OnUpdateRemoveBookmark)
ON_COMMAND(ID_SCRIPT_NEXTMARKER, &CScriptEditor::OnNextBookmark)
ON_COMMAND(ID_SCRIPT_PREVIOUSMARKER, &CScriptEditor::OnPreviousBookmark)
ON_COMMAND(ID_SCRIPT_FOLDINGMARGIN, &CScriptEditor::OnToggleFoldMargin)
ON_COMMAND(ID_SCRIPT_SELECTIONMARGIN, &CScriptEditor::OnToggleSelectionMargin)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_SELECTIONMARGIN, &CScriptEditor::OnUpdateToggleSelectionMargin)
ON_COMMAND(ID_SCRIPT_LINENUMBERS, &CScriptEditor::OnToggleLineNumbers)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_LINENUMBERS, &CScriptEditor::OnUpdateToggleLineNumbers)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_ADDMARKER, &CScriptEditor::OnUpdateAddBookmark)
ON_UPDATE_COMMAND_UI(ID_SCRIPT_FOLDINGMARGIN, &CScriptEditor::OnUpdateToggleFoldMargin)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_LINE, &CScriptEditor::OnUpdateLine)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_STYLE, &CScriptEditor::OnUpdateStyle)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_FOLD, &CScriptEditor::OnUpdateFold)
ON_UPDATE_COMMAND_UI(ID_INDICATOR_OVR, &CScriptEditor::OnUpdateInsert)
ON_WM_ACTIVATE()
ON_MESSAGE(WM_SCRIPT_RELOAD, &CScriptEditor::OnReload)
END_MESSAGE_MAP()

int CScriptEditor::instanceCount;
HMODULE CScriptEditor::sciLexer;

CScriptEditor::CScriptEditor() : frame(NULL), loading(false), running(false), embedded(false) {}

CScriptEditor::~CScriptEditor()
{
	setScript(boost::shared_ptr<RBX::Script>());
}

BOOL CScriptEditor::PreCreateWindow(CREATESTRUCT& cs)
{
	return CScintillaView::PreCreateWindow(cs) != FALSE;
}

// Unloads the Scintilla DLL when the last editor closes.
void CScriptEditor::PostNcDestroy()
{
	if (--instanceCount == 0)
		FreeLibrary(sciLexer);
	CScintillaView::PostNcDestroy();
}

// Loads the Scintilla DLL for the first editor, then creates the view.
int CScriptEditor::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (instanceCount == 0)
	{
		sciLexer = LoadLibrary("SciLexer.dll");
		if (sciLexer == NULL)
			return -1;
	}
	++instanceCount;
	if (CScintillaView::OnCreate(lpCreateStruct) == -1)
		return -1;
	return 0;
}

// Hides any call tip when the window loses focus.
void CScriptEditor::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CScintillaView::OnActivate(nState, pWndOther, bMinimized);
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (nState == WA_INACTIVE && ctrl.CallTipActive())
		ctrl.CallTipCancel();
}

// Hides the call tip when the mouse moves on.
void CScriptEditor::OnDwellEnd(Scintilla::SCNotification*)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.CallTipActive())
		ctrl.CallTipCancel();
}

void CScriptEditor::OnKillFocus()
{
	saveScript();
}

void CScriptEditor::OnUpdate(CView*, LPARAM lHint, CObject*)
{
	if (lHint == 1)
		setScript(static_cast<CScriptDoc*>(GetDocument())->script);
}

// Closes the editor when its script is removed from the tree.
void CScriptEditor::onEvent(const RBX::Instance*, RBX::AncestorChanged event)
{
	if (event.newParent == NULL)
	{
		setScript(boost::shared_ptr<RBX::Script>());
		::PostMessage(frame->m_hWnd, WM_CLOSE, 0, 0);
	}
}

void CScriptEditor::onMarshaledEvent(const RBX::RunService*, RBX::RunState state)
{
	running = state != RBX::RS_NORMAL;
	GetCtrl().SetReadOnly(running || !embedded);
}

// Binds the editor to a script, moving the change listeners.
void CScriptEditor::setScript(boost::shared_ptr<RBX::Script> value)
{
	if (script)
	{
		boost::recursive_mutex::scoped_lock lock(*mutex);
		RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::disconnect(script, this);
		RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::disconnect(script, this);
		RBX::Notifier<RBX::RunService, RBX::RunState>::disconnect(runService, this);
		script.reset();
		runService.reset();
		mutex.reset();
	}
	if (value)
	{
		mutex = RBX::DataModel::getMutex(value.get());
		script = value;
		boost::recursive_mutex::scoped_lock lock(*mutex);
		runService = RBX::shared_from(RBX::ServiceProvider::find<RBX::RunService>(value.get()));
		RBX::Notifier<RBX::RunService, RBX::RunState>::connect(runService, this);
		RBX::Notifier<RBX::Instance, RBX::PropertyChanged>::connect(script, this);
		RBX::Notifier<RBX::Instance, RBX::AncestorChanged>::connect(script, this);
	}
	if (m_hWnd)
		::PostMessage(m_hWnd, WM_SCRIPT_RELOAD, 0, 0);
}

// Reloads on source changes and updates the title on rename.
void CScriptEditor::onMarshaledEvent(const RBX::Instance*, RBX::PropertyChanged event)
{
	if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
		reload();
	else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
		updateTitle();
}

// Bookmarks the current line.
void CScriptEditor::OnAddBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	ctrl.MarkerAdd(line, 0);
}

// Enables adding a bookmark when the line has none.
void CScriptEditor::OnUpdateAddBookmark(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int markers = ctrl.MarkerGet(line);
	pCmdUI->Enable((markers & 1) == 0);
}

// Removes the current line's bookmark.
void CScriptEditor::OnRemoveBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	ctrl.MarkerDelete(line, 0);
}

// Enables removing a bookmark when the line has one.
void CScriptEditor::OnUpdateRemoveBookmark(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int markers = ctrl.MarkerGet(line);
	pCmdUI->Enable(markers & 1);
}

// Jumps to the next bookmark or beeps.
void CScriptEditor::OnNextBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int current = ctrl.LineFromPosition(position);
	int line = ctrl.MarkerNext(current + 1, 1);
	if (line >= 0)
		ctrl.GotoLine(line);
	else
		MessageBeep(MB_ICONHAND);
}

// Jumps to the previous bookmark or beeps.
void CScriptEditor::OnPreviousBookmark()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int current = ctrl.LineFromPosition(position);
	int line = ctrl.MarkerPrevious(current - 1, 1);
	if (line >= 0)
		ctrl.GotoLine(line);
	else
		MessageBeep(MB_ICONHAND);
}

// Shows or hides the fold margin.
void CScriptEditor::OnToggleFoldMargin()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(2))
		ctrl.SetMarginWidthN(2, 0);
	else
		ctrl.SetMarginWidthN(2, 16);
}

void CScriptEditor::OnUpdateToggleFoldMargin(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(2) != 0);
}

// Shows or hides the selection margin.
void CScriptEditor::OnToggleSelectionMargin()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(1))
		ctrl.SetMarginWidthN(1, 0);
	else
		ctrl.SetMarginWidthN(1, 16);
}

void CScriptEditor::OnUpdateToggleSelectionMargin(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(1) != 0);
}

// Shows or hides line numbers.
void CScriptEditor::OnToggleLineNumbers()
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	if (ctrl.GetMarginWidthN(0))
		ctrl.SetMarginWidthN(0, 0);
	else
		ctrl.SetMarginWidthN(0, 32);
}

void CScriptEditor::OnUpdateToggleLineNumbers(CCmdUI* pCmdUI)
{
	pCmdUI->SetCheck(GetCtrl().GetMarginWidthN(0) != 0);
}

// Updates the overwrite mode indicator.
void CScriptEditor::OnUpdateInsert(CCmdUI* pCmdUI)
{
	CString text;
	if (GetCtrl().GetOvertype())
		text.LoadString(ID_INDICATOR_OVR);
	pCmdUI->SetText(text);
}

// Shows line, column and position in the status bar.
void CScriptEditor::OnUpdateLine(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int column = ctrl.GetColumn(position);
	CString text;
	text.Format(IDS_SCRIPT_LINEFORMAT, line, column, position);
	pCmdUI->SetText(text);
}

// Shows the current lexer style in the status bar.
void CScriptEditor::OnUpdateStyle(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int style = ctrl.GetStyleAt(position);
	CString text;
	text.Format(IDS_SCRIPT_STYLEFORMAT, style);
	pCmdUI->SetText(text);
}

// Shows the current fold level in the status bar.
void CScriptEditor::OnUpdateFold(CCmdUI* pCmdUI)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long position = ctrl.GetCurrentPos();
	int line = ctrl.LineFromPosition(position);
	int level = (ctrl.GetFoldLevel(line) & SC_FOLDLEVELNUMBERMASK) - SC_FOLDLEVELBASE;
	CString text;
	text.Format(IDS_SCRIPT_FOLDFORMAT, level);
	pCmdUI->SetText(text);
}

// Sets the window title to the script's name.
void CScriptEditor::updateTitle()
{
	if (GetParentFrame())
	{
		if (!script)
			GetParentFrame()->SetWindowText("");
		else
			GetParentFrame()->SetWindowText(script->getName().c_str());
	}
}

// Updates the title and reloads the source.
LRESULT CScriptEditor::OnReload(WPARAM, LPARAM)
{
	updateTitle();
	reload();
	return 0;
}

// Configures the colors, size and font of one text style.
void CScriptEditor::SetAStyle(int style, COLORREF fore, COLORREF back, int size, const char* face)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.StyleSetFore(style, fore);
	ctrl.StyleSetBack(style, back);
	if (size >= 1)
		ctrl.StyleSetSize(style, size);
	if (face)
		ctrl.StyleSetFont(style, face);
}

// Defines a margin marker and its colors.
void CScriptEditor::DefineMarker(int marker, int markerType, COLORREF fore, COLORREF back)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.MarkerDefine(marker, markerType);
	ctrl.MarkerSetFore(marker, fore);
	ctrl.MarkerSetBack(marker, back);
}

// Sets up Lua highlighting, styles, margins and folding.
void CScriptEditor::OnInitialUpdate()
{
	CScintillaView::OnInitialUpdate();
	CFrameWnd* parentFrame = GetParentFrame();
	ENSURE(parentFrame != NULL);
	frame = parentFrame;

	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	ctrl.SetLexer(SCLEX_LUA);
	ctrl.SetKeyWords(0,
	    "and break do else elseif end false for function if in local nil not or repeat return then true until while");

	SetAStyle(STYLE_DEFAULT, RGB(0, 0, 0), RGB(0xff, 0xff, 0xff), 9, "Verdana");
	ctrl.StyleClearAll();
	SetAStyle(SCE_LUA_DEFAULT, RGB(0, 0, 0));
	SetAStyle(SCE_LUA_COMMENT, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_COMMENTLINE, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_COMMENTDOC, RGB(0, 0x80, 0));
	SetAStyle(SCE_LUA_NUMBER, RGB(0, 0x80, 0x80));
	SetAStyle(SCE_LUA_WORD, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD2, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD3, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD4, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD5, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD6, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD7, RGB(0, 0, 0x80));
	SetAStyle(SCE_LUA_WORD8, RGB(0, 0, 0x80));
	ctrl.StyleSetBold(SCE_LUA_WORD, 1);
	SetAStyle(SCE_LUA_STRING, RGB(0x80, 0, 0x80));
	SetAStyle(SCE_LUA_IDENTIFIER, RGB(0, 0, 0));
	SetAStyle(SCE_LUA_PREPROCESSOR, RGB(0x80, 0, 0));
	SetAStyle(SCE_LUA_OPERATOR, RGB(0x80, 0x80, 0));

	ctrl.SetMarginWidthN(2, 16);
	ctrl.SetMarginSensitiveN(2, TRUE);
	ctrl.SetMarginTypeN(2, SC_MARGIN_SYMBOL);
	ctrl.SetMarginMaskN(2, SC_MASK_FOLDERS);
	ctrl.SetProperty("fold", "1");

	DefineMarker(SC_MARKNUM_FOLDEROPEN, SC_MARK_MINUS, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0xff));
	DefineMarker(SC_MARKNUM_FOLDER, SC_MARK_PLUS, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERSUB, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERTAIL, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDEREND, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDEROPENMID, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));
	DefineMarker(SC_MARKNUM_FOLDERMIDTAIL, SC_MARK_EMPTY, RGB(0xff, 0xff, 0xff), RGB(0, 0, 0));

	ctrl.AutoCSetSeparator(10);
	ctrl.SetMouseDwellTime(1000);
	ctrl.SetMarginWidthN(0, 32);
}

// Shows a demo autocomplete list after "scintilla is" is typed.
void CScriptEditor::OnCharAdded(Scintilla::SCNotification*)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	long start = ctrl.GetSelectionStart();
	long end = ctrl.GetSelectionEnd();
	if (start == end && start > 12)
	{
		Scintilla::TextRange range;
		range.chrg.cpMin = start - 13;
		range.chrg.cpMax = end - 1;
		char text[14];
		range.lpstrText = text;
		ctrl.GetTextRange(&range);
		if (_stricmp(text, "scintilla is") == 0)
			ctrl.AutoCShow(0, "very cool\neasy to use\nway cool!!");
	}
}

// Shows a "PJ Naughter" call tip when the mouse rests on AUTHOR.
void CScriptEditor::OnDwellStart(Scintilla::SCNotification* pSCNotification)
{
	Scintilla::CScintillaCtrl& ctrl = GetCtrl();
	CWnd* focus = GetFocus();
	if (focus && focus->GetSafeHwnd() == ctrl.GetSafeHwnd())
	{
		Scintilla::TextRange range;
		range.chrg.cpMin = std::max(0, pSCNotification->position - 7);
		range.chrg.cpMax = std::min(pSCNotification->position + 7, ctrl.GetLength());
		char text[15];
		range.lpstrText = text;
		ctrl.GetTextRange(&range);
		_strupr(text);
		if (strstr(text, "AUTHOR "))
			ctrl.CallTipShow(pSCNotification->position, "PJ Naughter");
	}
}

// Writes modified editor text back to the script.
void CScriptEditor::saveScript()
{
	if (GetCtrl().GetModify() && !loading)
	{
		if (script)
		{
			boost::recursive_mutex::scoped_lock lock(*mutex);
			int length = GetCtrl().GetTextLength();
			CString text;
			GetCtrl().GetText(length + 1, text.GetBuffer(length + 1));
			text.ReleaseBuffer();
			std::string code(text);
			script->setEmbeddedCode(code);
		}
		GetCtrl().SetSavePoint();
	}
}

// Loads the script's embedded or linked source into the editor.
void CScriptEditor::reload()
{
	if (!m_hWnd)
		return;
	loading = true;
	if (script)
	{
		try
		{
			boost::recursive_mutex::scoped_lock lock(*mutex);
			embedded = script->getScriptId().toString().size() == 0;
			if (embedded)
			{
				GetCtrl().SetText(script->getEmbeddedCode().c_str());
			}
			else
			{
				std::auto_ptr<std::istream> input =
				    RBX::ServiceProvider::create<RBX::ContentProvider>(script.get())->getContent(script->getScriptId());
				std::ostringstream output;
				boost::iostreams::copy(*input, output, 4096);
				GetCtrl().SetText(output.str().c_str());
			}
			GetCtrl().SetReadOnly(running || !embedded);
		}
		catch (std::exception& e)
		{
			CString message;
			message.Format("An error occurred while getting the script\n\n%s", e.what());
			GetCtrl().SetText(message);
			GetCtrl().SetReadOnly(FALSE);
		}
	}
	else
	{
		GetCtrl().SetText("");
	}
	GetCtrl().SetSavePoint();
	loading = false;
}

// Forwards only source and name changes to the UI thread.
void CScriptEditor::marshal(const RBX::Instance* source, RBX::PropertyChanged event) throw()
{
	if (&event.getDescriptor() == &RBX::Script::prop_EmbeddedSourceCode)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
	else if (&event.getDescriptor() == &RBX::Instance::desc_Name)
		RBX::MarshaledListener<RBX::Instance, RBX::PropertyChanged>::marshal(source, event);
}

// CNullDoc::CNullDoc is inline in the original; CBrowserDoc.h declares it without a body, so it is supplied here.
IMPLEMENT_DYNCREATE(CScriptDoc, CNullDoc)

namespace RBX
{
	boost::shared_ptr<boost::recursive_mutex> DataModel::getMutex() const
	{
		return mutex;
	}

	// Returns the lock mutex of the data model that contains an instance, or null.
	boost::shared_ptr<boost::recursive_mutex> __cdecl DataModel::getMutex(Instance* context)
	{
		if (!context)
			return boost::shared_ptr<boost::recursive_mutex>();

		Instance* root = context;
		if (context->getParent())
			root = context->getRootAncestor();

		DataModel* dataModel = dynamic_cast<DataModel*>(root);
		if (!dataModel)
			return boost::shared_ptr<boost::recursive_mutex>();

		return dataModel->getMutex();
	}
}

// Stores the script, sets the title and refreshes the view.
void CScriptDoc::setScript(boost::shared_ptr<RBX::Script> value)
{
	script = value;
	SetTitle(value->getName().c_str());
	UpdateAllViews(NULL, 1, NULL);
}
