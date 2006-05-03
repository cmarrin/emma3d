///////////////////////////////////////////////////////////////////////////////
// Purpose:     Basic implementation of the wxStyledTextCtrl
// Author:      John Labenski, parts taken from wxGuide by Otto Wyss
// Modified by:
// Created:     11/05/2002
// RCS-ID:
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

/*
Updated to SciTE 1.59, 3/14/04

Code below marked with this copyright is under this license.
"Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>"

License for Scintilla and SciTE

Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>

All Rights Reserved

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation.

NEIL HODGSON DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS
SOFTWARE, INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
AND FITNESS, IN NO EVENT SHALL NEIL HODGSON BE LIABLE FOR ANY
SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE
OR PERFORMANCE OF THIS SOFTWARE.
*/

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma implementation "stedit.h"
#endif

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/control.h"
    #include "wx/menu.h"
    #include "wx/spinctrl.h"
#endif // WX_PRECOMP

#include "stedit/stedit.h"
#include "stedit/steprefs.h"
#include "stedit/stedlgs.h"

#include "wx/file.h"
#include "wx/filename.h"
#include "wx/tokenzr.h"

#include "wx/filefn.h"    // for wxStat for filesize check
#include "wx/fdrepdlg.h"  // find/replace dialog
#include "wx/config.h"
#include "wx/docview.h"   // wxFileHistory
#include "wx/module.h"    // wxModule
#include "wx/printdlg.h"  // wxPageSetupDialog
#include "wx/progdlg.h"   // wxProgressDialog
#include "wx/fileconf.h"  // wxFileConfig
#include "wx/artprov.h"   // wxArtProvider
#include "wx/clipbrd.h"

#include <sys/stat.h>     // to get file size
#include <ctype.h>        // for isprint

// Visual C debug memory leak check code
#if defined(__VISUALC__)
    #ifdef _DEBUG
    #define new DEBUG_NEW
    #endif
#endif // __VISUALC__

// Bitmaps used for the toolbar in the StyledTextFrame
#include "bitmaps/new.xpm"
#include "bitmaps/open.xpm"
#include "bitmaps/save.xpm"
#include "bitmaps/saveall.xpm"
#include "bitmaps/saveas.xpm"
#include "bitmaps/print.xpm"
#include "bitmaps/print_preview.xpm"
#include "bitmaps/print_setup.xpm"
#include "bitmaps/print_page_setup.xpm"
#include "bitmaps/x_red.xpm"

#include "bitmaps/cut.xpm"
#include "bitmaps/copy.xpm"
#include "bitmaps/paste.xpm"
#include "bitmaps/find.xpm"
#include "bitmaps/findnext.xpm"
#include "bitmaps/finddown.xpm"
//#include "bitmaps/findup.xpm" 
#include "bitmaps/replace.xpm"
#include "bitmaps/undo.xpm"
#include "bitmaps/redo.xpm"

//-----------------------------------------------------------------------------
#if wxMINOR_VERSION < 5  
// This is copied straight from 2.4.2's wxWidgets/src/generic/numdlgg.cpp 
// Note: it sets the spinctrl value using "%lu" so you must reset it 
class WXDLLEXPORT wxNumberEntryDialog : public wxDialog
{
public:
    wxNumberEntryDialog(wxWindow *parent,
                        const wxString& message,
                        const wxString& prompt,
                        const wxString& caption,
                        long value, long min, long max,
                        const wxPoint& pos);

    long GetValue() const { return m_value; }

    // implementation only
    void OnOK(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);

//protected: make it public to reset value
    wxSpinCtrl *m_spinctrl;

    long m_value, m_min, m_max;

private:
    DECLARE_EVENT_TABLE()
};

#endif // wxMINOR_VERSION < 5  
//-----------------------------------------------------------------------------

// Global data

StyledTextEditorFindReplaceData s_StyledTextEditor_FindData(wxFR_DOWN|STE_FR_WRAPAROUND);
static wxString s_findString; // for sending wxEVT_STE_FIND_CHANGED to update GUI
static long s_findFlags = wxFR_DOWN|STE_FR_WRAPAROUND;

const wxString EOLModeStrings[] = { wxT("CRLF (Dos/MSWindows)"), 
                                    wxT("CR (Mac)"), 
                                    wxT("LF (Unix)") };

// Menu/Toolbar items that need to be updated on the fly
#define STE_MENU_UPDATE_ITEMS_COUNT 9
const int STE_menu_update_items[STE_MENU_UPDATE_ITEMS_COUNT] =
{
    wxID_SAVE,
    ID_STN_SAVE_ALL,
    wxID_CUT,
    wxID_COPY,
    wxID_PASTE,
    wxID_FIND,
    ID_STE_FIND_NEXT,
    wxID_UNDO,
    wxID_REDO
};

// sorting function for strings, after = is the page #, don't sort by that
int wxCMPFUNC_CONV STN_SortNameCompareFunction(const wxString& first, const wxString& second)
{
    return wxStrcmp(first.BeforeLast(wxT('=')), second.BeforeLast(wxT('=')));
}

// global versions of the prefs/styles/langs
extern StyledTextEditorPrefs  s_StyledTextEditorPrefs;
extern StyledTextEditorStyles s_StyledTextEditorStyles;
extern StyledTextEditorLangs  s_StyledTextEditorLangs;

wxString STE_DefaultFileName( wxT("untitled.txt") ); 
wxString STE_DefaultFileExtensions( wxT("Any file (*)|*|") 
                                    wxT("Text file (*.txt)|*.txt|") 
                                    wxT("C/C++ file (*.c;*.cpp;*.cxx)|*.c;*.cpp;*.cxx|") 
                                    wxT("H file (*.h)|*.h|") 
                                    wxT("Html file (*.htm;*.html)|*.htm;*.html|") 
                                    wxT("Lua file (*.lua)|*.lua|") 
                                    wxT("Python file (*.py)|*.py") );

#define STE_MM StyledTextEditorMenuManager
#define ARTBMP(id) wxArtProvider::GetBitmap(id)
#define HasBit(value, bit) (((value) & (bit)) != 0)

//-----------------------------------------------------------------------------
// StyledTextEditorFindReplaceData
//-----------------------------------------------------------------------------
bool StyledTextEditorFindReplaceData::LoadConfig(wxConfigBase &config, 
                                                    const wxString &configRoot,
                                                    const wxString &configGroup)
{
    // maybe it failed, but we tried
    m_loaded_config = TRUE;
    wxString key = configRoot + configGroup + wxT("/");
    long val;
    if (config.Read(key + wxT("Flags"), &val))
    {
        SetFlags(int(val));    
        return TRUE;
    }
    return FALSE;
}

void StyledTextEditorFindReplaceData::SaveConfig(wxConfigBase &config, 
                                                 const wxString &configRoot,
                                              const wxString &configGroup) const
{
    wxString key = configRoot + configGroup + wxT("/");
    config.Write(key + wxT("Flags"), GetFlags());    
}

//-----------------------------------------------------------------------------
// StyledTextEditorOptions
//-----------------------------------------------------------------------------
class StyledTextEditorOptions_RefData : public wxObjectRefData
{
public:
    StyledTextEditorOptions_RefData(long editor_opt,
                                    long splitter_opt,
                                    long notebook_opt,
                                    long frame_opt,
                                    const StyledTextEditorMenuOptions& menuOpt,
                                    const wxString& defaultFileName,
                                    const wxString& defaultFilePath,
                                    const wxString& defaultFileExt ) :
                                    m_editorOptions(editor_opt),
                                    m_splitterOptions(splitter_opt),
                                    m_notebookOptions(notebook_opt),
                                    m_frameOptions(frame_opt),
                                    m_menuOptions(menuOpt),
                                    m_defaultFileName(defaultFileName),
                                    m_defaultFilePath(defaultFilePath),
                                    m_defaultFileExt(defaultFileExt),
                                    m_steMM(NULL),
                                    m_steMM_static(FALSE),
                                    m_menuBar(NULL),
                                    m_toolBar(NULL) {}

    virtual ~StyledTextEditorOptions_RefData()
    {
        if (m_steMM && !m_steMM_static)
            delete m_steMM;
    }

    long m_editorOptions;    // STE_EditorOptionsType
    long m_splitterOptions;  // STE_SplitterOptionsType
    long m_notebookOptions;  // STE_NotebookOptionsType
    long m_frameOptions;     // STE_FrameOptionsType
    
    StyledTextEditorMenuOptions m_menuOptions; // STE_MenuOptionsType
    
    wxString m_defaultFileName;
    wxString m_defaultFilePath;
    wxString m_defaultFileExt;

    StyledTextEditorPrefs  m_prefs;
    StyledTextEditorStyles m_styles;
    StyledTextEditorLangs  m_langs;

    StyledTextEditorMenuManager *m_steMM;
    bool m_steMM_static;
    wxMenuBar *m_menuBar;
    wxToolBar *m_toolBar;
};

#define STEO_REFDATA ((StyledTextEditorOptions_RefData*)m_refData)

StyledTextEditorOptions::StyledTextEditorOptions()
{
    m_refData = new StyledTextEditorOptions_RefData(0, 0, 0, 0, 0, 
                              wxEmptyString, wxEmptyString, wxEmptyString);
}

StyledTextEditorOptions::StyledTextEditorOptions(long editor_opt,
                                                 long splitter_opt,
                                                 long notebook_opt,
                                                 long frame_opt,
                                                 const StyledTextEditorMenuOptions& menuOpt,
                                                const wxString& defaultFileName,
                                                const wxString& defaultFilePath,
                                                const wxString& defaultFileExt )
{
    m_refData = new StyledTextEditorOptions_RefData(editor_opt, splitter_opt,
                                           notebook_opt, frame_opt, menuOpt, 
                              defaultFileName, defaultFilePath, defaultFileExt);
    
    SetUseGlobalPrefsStylesLangs();
    SetMenuManager(new StyledTextEditorMenuManager(), FALSE);  
}

long StyledTextEditorOptions::GetEditorOptions() const   { return STEO_REFDATA->m_editorOptions; }
long StyledTextEditorOptions::GetSplitterOptions() const { return STEO_REFDATA->m_splitterOptions; }
long StyledTextEditorOptions::GetNotebookOptions() const { return STEO_REFDATA->m_notebookOptions; }
long StyledTextEditorOptions::GetFrameOptions() const    { return STEO_REFDATA->m_frameOptions; }
StyledTextEditorMenuOptions& StyledTextEditorOptions::GetMenuOptions()             { return STEO_REFDATA->m_menuOptions; }
const StyledTextEditorMenuOptions& StyledTextEditorOptions::GetMenuOptions() const { return STEO_REFDATA->m_menuOptions; }
wxString StyledTextEditorOptions::GetDefaultFileName() const       { return STEO_REFDATA->m_defaultFileName; }
wxString StyledTextEditorOptions::GetDefaultFilePath() const       { return STEO_REFDATA->m_defaultFilePath; }
wxString StyledTextEditorOptions::GetDefaultFileExtensions() const { return STEO_REFDATA->m_defaultFileExt; }
StyledTextEditorPrefs&  StyledTextEditorOptions::GetEditorPrefs() const  { return STEO_REFDATA->m_prefs; }
StyledTextEditorStyles& StyledTextEditorOptions::GetEditorStyles() const { return STEO_REFDATA->m_styles; }
StyledTextEditorLangs&  StyledTextEditorOptions::GetEditorLangs() const  { return STEO_REFDATA->m_langs; }
StyledTextEditorMenuManager* StyledTextEditorOptions::GetMenuManager() const { return STEO_REFDATA->m_steMM; }
wxMenuBar* StyledTextEditorOptions::GetMenuBar() const { return STEO_REFDATA->m_menuBar; }
wxToolBar* StyledTextEditorOptions::GetToolBar() const { return STEO_REFDATA->m_toolBar; }

void StyledTextEditorOptions::SetEditorOptions( long editOptions )       { STEO_REFDATA->m_editorOptions = editOptions; }
void StyledTextEditorOptions::SetSplitterOptions( long splitterOptions ) { STEO_REFDATA->m_splitterOptions = splitterOptions; }
void StyledTextEditorOptions::SetNotebookOptions( long notebookOptions ) { STEO_REFDATA->m_notebookOptions = notebookOptions; }
void StyledTextEditorOptions::SetFrameOptions( long frameOptions )       { STEO_REFDATA->m_frameOptions = frameOptions; }
void StyledTextEditorOptions::SetMenuOptions( const StyledTextEditorMenuOptions& menuOptions )         { STEO_REFDATA->m_menuOptions = menuOptions; }
void StyledTextEditorOptions::SetDefaultFileName( const wxString& fileName )      { STEO_REFDATA->m_defaultFileName = fileName; }
void StyledTextEditorOptions::SetDefaultFilePath( const wxString& filePath )      { STEO_REFDATA->m_defaultFilePath = filePath; }
void StyledTextEditorOptions::SetDefaultFileExtensions( const wxString& fileExt ) { STEO_REFDATA->m_defaultFileExt = fileExt; }   
void StyledTextEditorOptions::SetEditorPrefs(const StyledTextEditorPrefs& prefs)    { STEO_REFDATA->m_prefs  = prefs; }   
void StyledTextEditorOptions::SetEditorStyles(const StyledTextEditorStyles& styles) { STEO_REFDATA->m_styles = styles; }   
void StyledTextEditorOptions::SetEditorLangs(const StyledTextEditorLangs& langs)    { STEO_REFDATA->m_langs  = langs; }   
void StyledTextEditorOptions::SetUseGlobalPrefsStylesLangs() 
{ 
    STEO_REFDATA->m_prefs  = s_StyledTextEditorPrefs;
    STEO_REFDATA->m_styles = s_StyledTextEditorStyles;
    STEO_REFDATA->m_langs  = s_StyledTextEditorLangs;
}
void StyledTextEditorOptions::SetMenuManager(StyledTextEditorMenuManager* steMM, bool is_static) 
{ 
    if (STEO_REFDATA->m_steMM && !STEO_REFDATA->m_steMM_static)
        delete STEO_REFDATA->m_steMM;
        
    STEO_REFDATA->m_steMM        = steMM;
    STEO_REFDATA->m_steMM_static = is_static;
}
void StyledTextEditorOptions::SetMenuBar(wxMenuBar* menuBar) { STEO_REFDATA->m_menuBar = menuBar; } 
void StyledTextEditorOptions::SetToolBar(wxToolBar* toolBar) { STEO_REFDATA->m_toolBar = toolBar; }

//-----------------------------------------------------------------------------
// StyledTextEditorEvent
//-----------------------------------------------------------------------------

DEFINE_LOCAL_EVENT_TYPE(wxEVT_STE_CREATED)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STS_CREATED)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STN_CREATED)

DEFINE_LOCAL_EVENT_TYPE(wxEVT_STE_STATE_CHANGED)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STE_SET_FOCUS)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STE_POPUPMENU)

DEFINE_LOCAL_EVENT_TYPE(wxEVT_STS_CREATE_EDITOR)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STN_CREATE_SPLITTER)
DEFINE_LOCAL_EVENT_TYPE(wxEVT_STN_PAGE_CHANGED)

//-----------------------------------------------------------------------------
// StyledTextEditorMenuManager - a holding place for menu generating code
//-----------------------------------------------------------------------------
wxMenu *StyledTextEditorMenuManager::CreatePopupMenu(const StyledTextEditorMenuOptions& menuOptions, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;

    bool add_sep = FALSE;

    if (HasBit(menuOptions.GetFileMenuTypes(), STE_MENU_FILE))
    {
        wxMenu *fileMenu = CreateFileMenu(menuOptions.GetFileMenuTypes());
        if (fileMenu)
        {
            menu->Append(ID_STE_MENU_FILE, _T("File"), fileMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetEditMenuTypes(), STE_MENU_EDIT))
    {
        if (add_sep) menu->AppendSeparator();

        wxMenu *editMenu = CreateEditMenu(menuOptions.GetEditMenuTypes());
        if (editMenu)
        {
            menu->Append(ID_STE_MENU_EDIT, _T("Edit"), editMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetToolsMenuTypes(), STE_MENU_TOOLS))
    {
        if (add_sep) menu->AppendSeparator();

        wxMenu *toolsMenu = CreateToolsMenu(menuOptions.GetToolsMenuTypes());
        if (toolsMenu)
        {
            menu->Append(ID_STE_MENU_TOOLS, _T("Tools"), toolsMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetViewMenuTypes(), STE_MENU_VIEW))
    { 
        if (add_sep) menu->AppendSeparator();

        wxMenu *viewMenu = CreateViewMenu(menuOptions.GetViewMenuTypes());
        if (viewMenu)
        {
            menu->Append(ID_STE_MENU_VIEW, _T("View"), viewMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetBookmarkMenuTypes(), STE_MENU_BOOKMARK))
    { 
        if (add_sep) menu->AppendSeparator();

        wxMenu *bookmarkMenu = CreateBookmarkMenu(menuOptions.GetBookmarkMenuTypes());
        if (bookmarkMenu)
        {
            menu->Append(ID_STE_MENU_BOOKMARK, _T("Bookmarks"), bookmarkMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetPrefsMenuTypes(), STE_MENU_PREFS))
    {
        if (add_sep) menu->AppendSeparator();

        wxMenu *prefMenu = CreatePreferenceMenu(menuOptions.GetPrefsMenuTypes());
        if (prefMenu)
        {
            menu->Append(ID_STE_MENU_PREF, _T("Preferences"), prefMenu);
            add_sep = TRUE;
        }
    }

    if (HasBit(menuOptions.GetWindowMenuTypes(), STE_MENU_WINDOW))
    {
        if (add_sep) menu->AppendSeparator();

        wxMenu *windowMenu = CreateWindowMenu(menuOptions.GetWindowMenuTypes());
        if (windowMenu)
        {
            menu->Append(ID_STE_MENU_PREF, _T("Window"), windowMenu);
        }
    }
    
    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}
wxMenu* StyledTextEditorMenuManager::CreateSplitterPopupMenu(long menu_types, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    
    if (HasBit(menu_types, STE_MENU_WINDOW_SPLIT))
    {
        menu->AppendRadioItem(ID_STS_UNSPLIT,     wxT("&Unsplit editor"), wxT("Unsplit the editor"));
        menu->AppendRadioItem(ID_STS_SPLIT_HORIZ, wxT("Split editor &horizontally"), wxT("Split editor horizontally"));
        menu->AppendRadioItem(ID_STS_SPLIT_VERT,  wxT("Split editor &vertically"), wxT("Split editor vertically"));  
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}
wxMenu* StyledTextEditorMenuManager::CreateNotebookPopupMenu(wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
 
    menu->Append(ID_STN_NEW_PAGE, wxT("&Add empty page"));
    menu->Append(ID_STN_OPEN_PAGE, _T("&Open file(s) in new page(s)..."));
    menu->Append(ID_STN_SAVE_ALL, _T("&Save all files"));

    menu->AppendSeparator();
    // These are empty and are filled by StyledTextNotebook::UpdateMenuItems
    wxMenu *gotoMenu = new wxMenu;
    wxMenu *closeMenu = new wxMenu;

    menu->Append(ID_STN_MENU_GOTO, wxT("Goto page"), gotoMenu);
    menu->AppendSeparator();
    menu->Append(ID_STN_CLOSE_PAGE, wxT("Close current page"));
    menu->Append(ID_STN_CLOSE_ALL, wxT("Close all pages..."));
    menu->Append(ID_STN_MENU_CLOSE, wxT("Close page"), closeMenu);
    
    return menu;
}
wxMenuBar* StyledTextEditorMenuManager::CreateFrameMenuBar(const StyledTextEditorMenuOptions& menuOptions_, wxMenuBar *menuBar_, int style) const
{
    wxMenuBar *menuBar = menuBar_;
    if (!menuBar) menuBar = new wxMenuBar(style);
    
    StyledTextEditorMenuOptions menuOptions = menuOptions_;
    // Note! here's where we specify that we want menu items for the frame
    menuOptions.SetMenuOption(STE_MENU_FRAME, TRUE);
    
    wxMenu *fileMenu = CreateFileMenu(menuOptions.GetFileMenuTypes());
    if (!fileMenu) 
        fileMenu = new wxMenu;
    else
        fileMenu->AppendSeparator();
    
    fileMenu->Append(MenuItem(fileMenu, wxID_EXIT, wxT("&Quit"), wxT("Quit editor"), wxITEM_NORMAL, x_red_xpm));

    // FIXME only create the ones we want
    wxMenu *editMenu     = CreateEditMenu(menuOptions.GetEditMenuTypes());
    wxMenu *toolsMenu    = CreateToolsMenu(menuOptions.GetToolsMenuTypes());
    wxMenu *viewMenu     = CreateViewMenu(menuOptions.GetViewMenuTypes());
    wxMenu *bookmarkMenu = CreateBookmarkMenu(menuOptions.GetBookmarkMenuTypes());    
    wxMenu *prefMenu     = CreatePreferenceMenu(menuOptions.GetPrefsMenuTypes());
    wxMenu *windowMenu   = CreateWindowMenu(menuOptions.GetWindowMenuTypes());
    wxMenu *helpMenu     = new wxMenu;
    helpMenu->Append(wxID_ABOUT, wxT("&About"), wxT("About this program"));

    if (fileMenu)     menuBar->Append(fileMenu,     _T("&File"));
    if (editMenu)     menuBar->Append(editMenu,     _T("&Edit"));
    if (toolsMenu)    menuBar->Append(toolsMenu,    _T("&Tools"));
    if (viewMenu)     menuBar->Append(viewMenu,     _T("&View"));
    if (bookmarkMenu) menuBar->Append(bookmarkMenu, _T("&Bookmarks"));
    if (prefMenu)     menuBar->Append(prefMenu,     _T("&Preferences"));
    if (windowMenu)   menuBar->Append(windowMenu,   _T("&Window"));
    if (helpMenu)     menuBar->Append(helpMenu,     _T("&Help"));

    if (!menuBar_ && menuBar && (menuBar->GetMenuCount() == 0))
    {
        delete menuBar;
        return NULL;
    }

    return menuBar;
}

void StyledTextEditorMenuManager::CreateToolBar(long tool_types, wxToolBar *tb) const
{
    wxCHECK_RET(tb, wxT("Invalid toolbar"));

    if (HasBit(tool_types, STE_TOOLBAR_FILE_NEW))
    {
        tb->AddTool(wxID_NEW,    wxT("New"), wxBitmap(new_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("New"), wxT("Clear editor for new file"));
    }
    if (HasBit(tool_types, STE_TOOLBAR_FILE_OPEN))
    {
        tb->AddTool(wxID_OPEN,   wxT("Open..."), wxBitmap(open_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Open..."), wxT("Open a file to edit"));
    }
    if (HasBit(tool_types, STE_TOOLBAR_FILE_SAVE))
    {
        tb->AddTool(wxID_SAVE,   wxT("Save"),       wxBitmap(save_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Save"), wxT("Save current file"));
        tb->AddTool(wxID_SAVEAS, wxT("Save as..."), wxBitmap(saveas_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Save as..."), wxT("Save to a specific filename..."));
        tb->EnableTool(wxID_SAVE, FALSE);
            
        if (HasBit(tool_types, STE_TOOLBAR_NOTEBOOK))
        {
            tb->AddTool(ID_STN_SAVE_ALL, wxT("Save all files"), wxBitmap(saveall_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Save all files"), wxT("Save all open files"));
            tb->EnableTool(ID_STN_SAVE_ALL, FALSE);
        }
    }
    if (HasBit(tool_types, STE_TOOLBAR_EDIT_CUTCOPYPASTE))
    {
        if (tb->GetToolsCount()) tb->AddSeparator();
        tb->AddTool(wxID_CUT,    wxT("Cut"),   wxBitmap(cut_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Cut"), wxT("Cut selected text"));
        tb->AddTool(wxID_COPY,   wxT("Copy"),  wxBitmap(copy_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Copy"), wxT("Copy selected text"));
        tb->AddTool(wxID_PASTE,  wxT("Paste"), wxBitmap(paste_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Paste"), wxT("Paste text at cursor"));
    }
    if (HasBit(tool_types, STE_TOOLBAR_EDIT_UNDOREDO))
    {
        if (tb->GetToolsCount()) tb->AddSeparator();
        tb->AddTool(wxID_UNDO,   wxT("Undo"), wxBitmap(undo_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Undo"), wxT("Undo last editing"));
        tb->AddTool(wxID_REDO,   wxT("Redo"), wxBitmap(redo_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Redo"), wxT("Redo last undo"));
    }
    if (HasBit(tool_types, STE_TOOLBAR_EDIT_FINDREPLACE))
    {
        if (tb->GetToolsCount()) tb->AddSeparator();
        tb->AddTool(ID_STE_FIND_DOWN, wxT("Search direction"), wxBitmap(finddown_xpm), wxNullBitmap, wxITEM_CHECK, wxT("Search direction"), wxT("Search direction for next occurance in document"));
        tb->AddTool(wxID_FIND,        wxT("Find..."),    wxBitmap(find_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Find..."), wxT("Find text in document..."));
        tb->AddTool(ID_STE_FIND_NEXT, wxT("Find next"),  wxBitmap(findnext_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Find next"), wxT("Find next occurance in document"));
        tb->AddTool(ID_STE_REPLACE,   wxT("Replace..."), wxBitmap(replace_xpm), wxNullBitmap, wxITEM_NORMAL, wxT("Replace..."), wxT("Replace text in document"));
    }
    if (HasBit(tool_types, STE_TOOLBAR_EDIT_FINDCOMBO))
    {
        if (tb->GetToolsCount()) tb->AddSeparator();
        wxComboBox *combo = new wxComboBox(tb, ID_STE_TOOLBAR_FIND_COMBO);
        tb->AddControl(combo);
    }
    if (HasBit(tool_types, STE_TOOLBAR_BOOKMARK))
    {
        if (tb->GetToolsCount()) tb->AddSeparator();
        tb->AddTool(ID_STE_BOOKMARK_TOGGLE,   wxT("Toggle bookmark"),     ARTBMP(wxART_ADD_BOOKMARK), wxNullBitmap, wxITEM_NORMAL, wxT("Toggle bookmark"), wxT("Toggle a bookmark on cursor line"));
        tb->AddTool(ID_STE_BOOKMARK_FIRST,    wxT("First bookmark"),      ARTBMP(wxART_GO_UP),        wxNullBitmap, wxITEM_NORMAL, wxT("First bookmark"),  wxT("Goto first bookmark"));
        tb->AddTool(ID_STE_BOOKMARK_PREVIOUS, wxT("Previous bookmark"),   ARTBMP(wxART_GO_BACK),      wxNullBitmap, wxITEM_NORMAL, wxT("Previous bookmark"), wxT("Goto previous bookmark"));
        tb->AddTool(ID_STE_BOOKMARK_NEXT,     wxT("Next bookmark"),       ARTBMP(wxART_GO_FORWARD),   wxNullBitmap, wxITEM_NORMAL, wxT("Next bookmark"),   wxT("Goto next bookmark"));
        tb->AddTool(ID_STE_BOOKMARK_LAST,     wxT("Last bookmark"),       ARTBMP(wxART_GO_DOWN),      wxNullBitmap, wxITEM_NORMAL, wxT("Last bookmark"),   wxT("Goto last bookmark"));
        tb->AddTool(ID_STE_BOOKMARK_CLEAR,    wxT("Clear all bookmarks"), ARTBMP(wxART_DEL_BOOKMARK), wxNullBitmap, wxITEM_NORMAL, wxT("Clear bookmarks"), wxT("Clear all bookmarks"));
    }    
    tb->Realize();
}

wxMenu *StyledTextEditorMenuManager::CreateFileMenu(long menu_types, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;
    
    if (HasBit(menu_types, STE_MENU_FILE_NEW))
    {
        menu->Append(MenuItem(menu, wxID_NEW, _T("&New...\tCtrl+N"), _T("Clear contents"), wxITEM_NORMAL, new_xpm));
        if (HasBit(menu_types, STE_MENU_FRAME) && HasBit(menu_types, STE_MENU_NOTEBOOK))
            menu->Append(ID_STN_NEW_PAGE, wxT("N&ew file in new page...\tCtrl+Shift+N"), wxT("Create a new file in a new page"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_FILE_OPEN))
    {
        menu->Append(MenuItem(menu, wxID_OPEN, _T("&Open...\tCtrl+O"), _T("Open file..."), wxITEM_NORMAL, open_xpm));
        if (HasBit(menu_types, STE_MENU_FRAME) && HasBit(menu_types, STE_MENU_NOTEBOOK))
            menu->Append(ID_STN_OPEN_PAGE, wxT("Open file(s) in new page(s)...\tCtrl+Shift+O"), wxT("Open file(s) into a new page(s)"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_FILE_SAVE))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(MenuItem(menu, wxID_SAVE,   _T("&Save \tCtrl+S"), _T("Save current file"), wxITEM_NORMAL, save_xpm));
        menu->Enable(wxID_SAVE, FALSE);
        menu->Append(MenuItem(menu, wxID_SAVEAS, _T("Save &As..."), _T("Save as file..."), wxITEM_NORMAL, saveas_xpm));
        if (HasBit(menu_types, STE_MENU_FRAME) && HasBit(menu_types, STE_MENU_NOTEBOOK))
        {
            menu->Append(MenuItem(menu, ID_STN_SAVE_ALL, wxT("Save A&ll\tCtrl+Shift+S"), wxT("Save all files"), wxITEM_NORMAL, saveall_xpm));
            menu->Enable(ID_STN_SAVE_ALL, FALSE);
        }
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_FILE_CLOSE) && HasBit(menu_types, STE_MENU_FRAME))
    {
        if (add_sep) menu->AppendSeparator();
            
        menu->Append(ID_STN_CLOSE_PAGE, wxT("Close current page"), wxT("Close current page"));
        menu->Append(ID_STN_CLOSE_ALL, wxT("Close all pages..."), wxT("Close all pages"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_FILE_PROPERTY))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_PROPERTIES, _T("&Document properties..."), _T("Show document properties dialog"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_FILE_PRINT))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(MenuItem(menu, wxID_PRINT,   _T("&Print...\tCtrl+P"), _T("Print current document"), wxITEM_NORMAL, print_xpm));
        menu->Append(MenuItem(menu, wxID_PREVIEW, _T("Print pre&view..."), _T("Print preview of the current document"), wxITEM_NORMAL, print_preview_xpm));
        menu->Append(MenuItem(menu, wxID_PRINT_SETUP, _T("Printer set&up..."), _T("Setup the printer"), wxITEM_NORMAL, print_setup_xpm));
        menu->Append(MenuItem(menu, ID_STE_PRINT_PAGE_SETUP, _T("Printer pa&ge setup..."), _T("Setup the printout page"), wxITEM_NORMAL, print_page_setup_xpm));
        menu->Append(MenuItem(menu, ID_STE_PRINT_OPTIONS, _T("Printer op&tions..."), _T("Set other printout options"), wxITEM_NORMAL, print_preview_xpm));
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }

    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreateEditMenu(long menu_types, wxMenu *menu_) const
{    
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;

    if (HasBit(menu_types, STE_MENU_EDIT_CUTCOPYPASTE))
    {
        if (!HasBit(menu_types, STE_MENU_READONLY))
            menu->Append(MenuItem(menu, wxID_CUT,   _T("Cu&t   \tCtrl+X"), wxT("Cut selected text to clipboard"), wxITEM_NORMAL, cut_xpm));
        menu->Append(MenuItem(menu, wxID_COPY,  _T("&Copy  \tCtrl+C"), wxT("Copy selected text to clipboard"), wxITEM_NORMAL, copy_xpm));
        if (!HasBit(menu_types, STE_MENU_READONLY))
            menu->Append(MenuItem(menu, wxID_PASTE, _T("&Paste \tCtrl+V"), wxT("Paste text from clipboard"), wxITEM_NORMAL, paste_xpm));
        menu->Append(wxID_SELECTALL, _T("Select A&ll\tCtrl+A"), wxT("Selects entire document"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_EDIT_FINDREPLACE))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(MenuItem(menu, wxID_FIND,        _T("&Find...\tCtrl+F"), wxT("Find text"), wxITEM_NORMAL, find_xpm));
        menu->Append(MenuItem(menu, ID_STE_FIND_NEXT, _T("Find &Next\tF3"),   wxT("Find next occurance"), wxITEM_NORMAL, findnext_xpm));
        menu->AppendCheckItem(ID_STE_FIND_DOWN,       _T("Search F&orward\tF2"), wxT("Search forward/reverse in document"));
        if (!HasBit(menu_types, STE_MENU_READONLY))
            menu->Append(MenuItem(menu, ID_STE_REPLACE,   _T("R&eplace...\tCtrl+H"), wxT("Replace text"), wxITEM_NORMAL, replace_xpm));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_EDIT_GOTOLINE))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_GOTO_LINE, _T("&Go To... \tCtrl+G"), wxT("Goto line number"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_EDIT_UNDOREDO) && !HasBit(menu_types, STE_MENU_READONLY))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(MenuItem(menu, wxID_UNDO, _T("&Undo \tCtrl+Z"), wxT("Undo last operation"), wxITEM_NORMAL, undo_xpm));
        menu->Append(MenuItem(menu, wxID_REDO, _T("&Redo \tCtrl+Y"), wxT("Redo last undo"), wxITEM_NORMAL, redo_xpm));
        add_sep = TRUE;
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }

    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreateToolsMenu(long menu_types, wxMenu *menu_) const
{
    // all of these modify the document
    if (HasBit(menu_types, STE_MENU_READONLY))
        return menu_;
    
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;
    
    if (HasBit(menu_types, STE_MENU_TOOLS_CASE))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_UPPERCASE, _T("Selection &uppercase"), wxT("Convert the selected text to uppercase"));
        menu->Append(ID_STE_LOWERCASE, _T("Selection &lowercase"), wxT("Convert the selected text to lowercase"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_TOOLS_INDENT))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_INCREASE_INDENT, _T("&Increase indent"), wxT("Increase indent of selected text or current line"));
        menu->Append(ID_STE_DECREASE_INDENT, _T("&Decrease indent"), wxT("Decrease indent of selected text or current line"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_TOOLS_JOINSPLIT))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_LINES_JOIN,  _T("&Join selected lines"), wxT("Join selected lines together"));
        menu->Append(ID_STE_LINES_SPLIT, _T("&Split selected lines"), wxT("Split selected lines to edge marker"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_TOOLS_TABS_SP))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_TABS_TO_SPACES, _T("Convert &tabs to spaces"), wxT("Convert tab characters to spaces"));
        menu->Append(ID_STE_SPACES_TO_TABS, _T("Convert s&paces to tabs"), wxT("Convert space characters to tabs"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_TOOLS_EOL))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_CONVERT_EOL, _T("Convert &EOL characters..."), wxT("Convert all end of line characters"));
        add_sep = TRUE;
    }

    if (HasBit(menu_types, STE_MENU_TOOLS_WHITE))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_TRAILING_WHITESPACE, _T("Remove trailing &whitespace"), wxT("Remove trailing whitespace at the ends of lines"));
        add_sep = TRUE;
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreateViewMenu(long menu_types, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;

    if (HasBit(menu_types, STE_MENU_VIEW_WRAP))
    {
        menu->AppendCheckItem(ID_STE_PREF_WRAPMODE,       _T("&Wrap text"), _T("Wrap the text to fit in page"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_VIEW_GUI))
    {
        if (add_sep) menu->AppendSeparator();

        menu->AppendCheckItem(ID_STE_PREF_VIEWEOL,        _T("Show &EOL"), _T("Show end of line markers"));
        menu->AppendCheckItem(ID_STE_PREF_VIEWWHITESPACE, _T("Show whi&tespace"), _T("Show whitespace using markers"));
        menu->AppendCheckItem(ID_STE_PREF_INDENTGUIDES,   _T("Show indent &guides"), _T("Show indentation guides"));
        menu->AppendCheckItem(ID_STE_PREF_EDGEMODE,       _T("Show l&ong line marker"), _T("Show marker for long lines"));
        menu->Append(ID_STE_PREF_EDGECOLUMN,              _T("Long l&ine marker column..."), _T("Column of marker for long lines"));
        menu->AppendCheckItem(ID_STE_PREF_VIEWLINEMARGIN, _T("Show &line number margin"), _T("Show line number margin"));
        menu->AppendCheckItem(ID_STE_PREF_VIEWMARKERMARGIN, _T("Show &marker margin"), _T("Show a margin for markers"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_VIEW_FOLD))
    {
        if (add_sep) menu->AppendSeparator();

        menu->AppendCheckItem(ID_STE_PREF_VIEWFOLDMARGIN, _T("Show &folding margin"), _T("Show code folding margin"));
        menu->Append(ID_STE_COLLAPSE_FOLDS,               _T("&Collapse all folds"), _T("Collapse all folds in document"));
        menu->Append(ID_STE_EXPAND_FOLDS,                 _T("E&xpand all folds"), _T("Expand all folds in document"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_VIEW_HILIGHT))
    {
        if (add_sep) menu->AppendSeparator();

        menu->AppendCheckItem(ID_STE_PREF_SYNTAXHILIGHT, _T("S&yntax coloring"), _T("Hilight document based on the syntax"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_VIEW_ZOOM))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_PREF_ZOOM, _T("&Zoom text..."), _T("Increase or decrease the size of the text"));
        add_sep = TRUE;
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreateBookmarkMenu(long WXUNUSED(menu_types), wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_TOGGLE, _T("&Toggle bookmark\tF4"), _T("Toggle a bookmark on cursor line"), wxITEM_NORMAL, ARTBMP(wxART_ADD_BOOKMARK)));
    menu->AppendSeparator();
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_FIRST,    _T("&First bookmark\tF5"),    _T("Goto first bookmark"), wxITEM_NORMAL, ARTBMP(wxART_GO_UP)));
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_PREVIOUS, _T("&Previous bookmark\tF6"), _T("Goto previous bookmark"), wxITEM_NORMAL, ARTBMP(wxART_GO_BACK)));
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_NEXT,     _T("&Next bookmark\tF7"),     _T("Goto next bookmark"), wxITEM_NORMAL, ARTBMP(wxART_GO_FORWARD)));
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_LAST,     _T("&Last bookmark\tF8"),     _T("Goto last bookmark"), wxITEM_NORMAL, ARTBMP(wxART_GO_DOWN)));
    menu->AppendSeparator();
    menu->Append(MenuItem(menu, ID_STE_BOOKMARK_CLEAR, _T("&Clear all bookmarks\tF9"), _T("Clear all bookmarks"), wxITEM_NORMAL, ARTBMP(wxART_DEL_BOOKMARK)));
    
    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreatePreferenceMenu(long menu_types, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;

    if (HasBit(menu_types, STE_MENU_PREF_DLG))
    {
        menu->Append(ID_STE_PREFERENCES, _T("Show &preference dialog..."), _T("Show preference dialog..."));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_PREF_INDENT))
    {
        if (add_sep) menu->AppendSeparator();
            
        menu->AppendCheckItem(ID_STE_PREF_USETABS,        _T("Use &tabs"),    _T("Tab key inserts a tab character"));
        menu->AppendCheckItem(ID_STE_PREF_TABINDENTS,     _T("Tab &indents"), _T("Tab key indents"));
        menu->AppendCheckItem(ID_STE_PREF_BACKSPACEUNINDENTS, _T("&Backspace unindents"), _T("Backspace key unindents"));
        menu->AppendCheckItem(ID_STE_PREF_AUTOINDENT,     _T("&Auto indent"), _T("Indent new lines to previous indentation"));

        menu->Append(ID_STE_PREF_TABWIDTH,    _T("Set tab &width..."),    _T("Set the number of spaces to show for tab character"));
        menu->Append(ID_STE_PREF_INDENTWIDTH, _T("Set indent wi&dth..."), _T("Set the number of spaces to use for indentation"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_PREF_EOL))
    {
        if (add_sep) menu->AppendSeparator();
    
        menu->Append(ID_STE_PREF_EOLMODE, _T("&EOL Mode..."), wxT("Set end of line mode"));
        add_sep = TRUE;
    }
    if (HasBit(menu_types, STE_MENU_PREF_EOL))
    {
        if (add_sep) menu->AppendSeparator();

        menu->Append(ID_STE_SAVE_PREFERENCES, wxT("Save preferences"), wxT("Save current preferences"));
        add_sep = TRUE;
    }

    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}

wxMenu *StyledTextEditorMenuManager::CreateWindowMenu(long menu_types, wxMenu *menu_) const
{
    wxMenu *menu = menu_;
    if (!menu) menu = new wxMenu;
    bool add_sep = FALSE;

    if (HasBit(menu_types, STE_MENU_WINDOW_SPLIT))
    {
        menu = CreateSplitterPopupMenu(menu_types, menu);
        add_sep = TRUE;
    }

    if (HasBit(menu_types, STE_MENU_WINDOW_FILECHOOSER))
    {
        if (add_sep) menu->AppendSeparator();

        menu->AppendCheckItem(ID_STF_SHOW_SIDEBAR, _T("Show sidebar"), _T("Show the sidebar panel"));
    }
    
    if (!menu_ && menu && (menu->GetMenuItemCount() == 0))
    {
        delete menu;
        return NULL;
    }
    
    return menu;
}

static bool AddAccelFromMenuItem(const wxMenu* menu, wxArrayPtrVoid& entries)
{
    if (!menu)
        return FALSE;

    bool ret = FALSE;    
    const wxMenuItemList& itemList = menu->GetMenuItems();
    for ( wxMenuItemList::compatibility_iterator node = itemList.GetFirst();
          node;
          node = node->GetNext() )
    {
        wxMenuItem *menuItem = node->GetData();
        if (!menuItem)
            continue;
        
        if (menuItem->IsSubMenu())
            ret |= AddAccelFromMenuItem(menuItem->GetSubMenu(), entries);
        else
        {
            wxAcceleratorEntry *entry = menuItem->GetAccel();
            if (entry)
            {
                ret = TRUE;
                // make sure the id is set correctly (for GTK at least)
                entry->Set(entry->GetFlags(), entry->GetKeyCode(), menuItem->GetId());
                bool exists = FALSE;
                for (size_t n = 0; n < entries.GetCount(); n++)
                {
                    if (*entry == *((wxAcceleratorEntry*)entries[n]))
                    {
                        exists = TRUE;
                        break;
                    }
                }

                if (exists)
                    delete entry;
                else
                    entries.Add(entry);
            }
        }
    }
    
    return ret;
}
bool StyledTextEditorMenuManager::GetAcceleratorEntries(const wxMenu* menu, 
                                                  const wxMenuBar* menuBar,
                                                  wxArrayPtrVoid& entries) const
{
    bool ret = FALSE;
    if (menu)
        ret = AddAccelFromMenuItem(menu, entries);
    if (menuBar)
    {
        for (size_t n = 0; n < menuBar->GetMenuCount(); n++)
            ret |= AddAccelFromMenuItem(menuBar->GetMenu(n), entries);
    }

    return ret;
}
wxAcceleratorTable StyledTextEditorMenuManager::CreateAcceleratorTable(wxArrayPtrVoid& entries)
{
    if (entries.GetCount() == 0)
        return wxAcceleratorTable();
    
    return wxAcceleratorTable(entries.GetCount(), 
#if wxMINOR_VERSION > 4      
                              (wxAcceleratorEntry*)entries.begin());
#else
                              (wxAcceleratorEntry*)entries[0]);
#endif // wxMINOR_VERSION > 4 
}
wxAcceleratorTable StyledTextEditorMenuManager::CreateAcceleratorTable(const wxMenu* menu, 
                                                       const wxMenuBar* menuBar)
{
    wxArrayPtrVoid entries;
    GetAcceleratorEntries(menu, menuBar, entries);
    wxAcceleratorTable table(CreateAcceleratorTable(entries));
    while ( entries.GetCount() > 0 )
    {
        wxAcceleratorEntry *item = (wxAcceleratorEntry*)entries[0];
        delete item;
        entries.RemoveAt(0);
    }
    return table;
}

void StyledTextEditorMenuManager::EnableEditorItems(bool enable, wxMenu *menu, 
                                   wxMenuBar *menuBar, wxToolBar *toolBar)
{
    m_enabledEditorItems = enable;
    
    int n, count;
    for (n=ID_STE_PREF__FIRST; n<=ID_STE_PREF__LAST; n++)
        DoEnableItem(menu, menuBar, toolBar, n, enable);
    
    int menuIds[] = { 
        wxID_SAVE,
        wxID_SAVEAS,
        ID_STN_SAVE_ALL,
        ID_STN_CLOSE_PAGE,
        ID_STN_CLOSE_ALL,
        ID_STN_CLOSE_PAGE,
        ID_STN_CLOSE_ALL,
        ID_STE_PROPERTIES,
        wxID_PRINT,
        wxID_PREVIEW,
        wxID_PRINT_SETUP,
        ID_STE_PRINT_PAGE_SETUP,
        ID_STE_PRINT_OPTIONS,
        
        wxID_CUT,
        wxID_COPY,
        wxID_PASTE,
        wxID_SELECTALL,
        wxID_FIND,
        ID_STE_FIND_NEXT,
        ID_STE_FIND_DOWN,
        ID_STE_REPLACE,
        ID_STE_GOTO_LINE,
        wxID_UNDO,
        wxID_REDO,
        
        ID_STE_UPPERCASE,
        ID_STE_INCREASE_INDENT,     
        ID_STE_DECREASE_INDENT,
        ID_STE_LINES_JOIN,
        ID_STE_LINES_SPLIT,
        ID_STE_TABS_TO_SPACES,      
        ID_STE_SPACES_TO_TABS,
        ID_STE_CONVERT_EOL,
        ID_STE_TRAILING_WHITESPACE,
        
        ID_STE_COLLAPSE_FOLDS,      
        ID_STE_EXPAND_FOLDS,
        
        ID_STE_BOOKMARK_TOGGLE,
        ID_STE_BOOKMARK_FIRST,
        ID_STE_BOOKMARK_PREVIOUS,
        ID_STE_BOOKMARK_NEXT,
        ID_STE_BOOKMARK_LAST,
        ID_STE_BOOKMARK_CLEAR,
        
        ID_STE_PREFERENCES,
        ID_STE_SAVE_PREFERENCES,
        
        ID_STS_UNSPLIT,
        ID_STS_SPLIT_HORIZ,
        ID_STS_SPLIT_VERT
    };

    count = WXSIZEOF(menuIds);
    for (n=0; n<count; n++)
        DoEnableItem(menu, menuBar, toolBar, menuIds[n], enable);
}

wxMenuItem *StyledTextEditorMenuManager::MenuItem(wxMenu *menu, wxWindowID win_id, 
                                     const wxString &text, const wxString &help, 
                                     wxItemKind kind, const wxBitmap &bitmap) const
{
    wxMenuItem *item = new wxMenuItem(menu, win_id, text, help, kind);
    if (bitmap.Ok())
        item->SetBitmap(bitmap);
    return item;
}

void StyledTextEditorMenuManager::DestroyMenuItem(wxMenu *menu, int menu_id, bool clean_sep) const
{
    wxCHECK_RET(menu, wxT("Invalid menu"));
    wxMenuItem *lastItem = menu->FindItem(menu_id);
    if (lastItem)
        menu->Destroy(lastItem);
    
    if (!clean_sep) return;

    // find any separators that are next to each other and delete them
    wxMenuItemList &menuItems = menu->GetMenuItems();
    wxwxMenuItemListNode *node = menuItems.GetFirst();

    // delete leading separator
    if (node && ((wxMenuItem*)node->GetData())->IsSeparator())
    {
        menu->Destroy((wxMenuItem*)node->GetData());
        node = node->GetNext();
    }

    // delete duplicate separators
    while (node)
    {
        wxMenuItem *item = (wxMenuItem*)node->GetData();
        if (lastItem && lastItem->IsSeparator() && item->IsSeparator())
            menu->Destroy(lastItem);

        lastItem = item;
        node = node->GetNext();
    }

    // delete trailing separator too
    node = menuItems.GetLast();
    if (node && ((wxMenuItem*)node->GetData())->IsSeparator())
    {
        menu->Destroy((wxMenuItem*)node->GetData());
    }
}

bool StyledTextEditorMenuManager::DoEnableItem(wxMenu *menu, wxMenuBar *menuBar, 
                               wxToolBar *toolBar, wxWindowID menu_id, bool val)
{
    //wxPrintf(wxT("DoEnableItem %d - val %d\n"), menu_id, int(val));
    bool ret = FALSE;
    ret |= DoEnableMenuItem(menu, menu_id, val);
    ret |= DoEnableMenuBarItem(menuBar, menu_id, val);
    ret |= DoEnableToolBarTool(toolBar, menu_id, val);
    return ret;
}
bool StyledTextEditorMenuManager::DoCheckItem(wxMenu *menu, wxMenuBar *menuBar, 
                              wxToolBar *toolBar, wxWindowID menu_id, bool val)
{
    //wxPrintf(wxT("DoCheckItem %d - val %d\n"), menu_id, int(val));
    bool ret = FALSE;
    ret |= DoCheckMenuItem(menu, menu_id, val);
    ret |= DoCheckMenuBarItem(menuBar, menu_id, val);
    ret |= DoToggleToolBarTool(toolBar, menu_id, val);
    return ret;
}
bool StyledTextEditorMenuManager::DoSetTextItem(wxMenu *menu, wxMenuBar *menuBar, 
                                        wxWindowID menu_id, const wxString &val)
{
    bool ret = FALSE;
    ret |= DoSetTextMenuItem(menu, menu_id, val);
    ret |= DoSetTextMenuBarItem(menuBar, menu_id, val);
    return ret;
}

bool StyledTextEditorMenuManager::DoEnableMenuItem(wxMenu *menu, wxWindowID menu_id, bool val)
{
    if (menu)
    {
        wxMenuItem *menuItem = menu->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->Enable(val);
            return TRUE;
        }
    }
    return FALSE;
}
bool StyledTextEditorMenuManager::DoCheckMenuItem(wxMenu *menu, wxWindowID menu_id, bool val)
{
    if (menu)
    {
        wxMenuItem *menuItem = menu->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->Check(val);
            return TRUE;
        }
    }
    return FALSE;
}
bool StyledTextEditorMenuManager::DoSetTextMenuItem(wxMenu *menu, wxWindowID menu_id, const wxString &val)
{
    if (menu)
    {
        wxMenuItem *menuItem = menu->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->SetText(val);
            return TRUE;
        }
    }
    return FALSE;
}

bool StyledTextEditorMenuManager::DoEnableMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, bool val)
{
    if (menuBar)
    {
        wxMenuItem *menuItem = menuBar->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->Enable(val);
            return TRUE;
        }
    }
    return FALSE;
}
bool StyledTextEditorMenuManager::DoCheckMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, bool val)
{
    if (menuBar)
    {
        wxMenuItem *menuItem = menuBar->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->Check(val);
            return TRUE;
        }
    }
    return FALSE;
}
bool StyledTextEditorMenuManager::DoSetTextMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, const wxString &val)
{
    if (menuBar)
    {
        wxMenuItem *menuItem = menuBar->FindItem(menu_id);
        if (menuItem)
        {
            menuItem->SetText(val);
            return TRUE;
        }
    }
    return FALSE;
}

bool StyledTextEditorMenuManager::DoEnableToolBarTool(wxToolBar *toolBar, 
                                                   wxWindowID tool_id, bool val)
{
    if (toolBar)
    {
        toolBar->EnableTool(tool_id, val);
        return TRUE;
    }
    
    return FALSE;
}
bool StyledTextEditorMenuManager::DoToggleToolBarTool(wxToolBar *toolBar, 
                                                   wxWindowID tool_id, bool val)
{
    if (toolBar)
    {
        toolBar->ToggleTool(tool_id, val);
        return TRUE;
    }
    
    return FALSE;
}

//-----------------------------------------------------------------------------
// StyledTextEditorData - data that the styled text editor shares with refed ones
//-----------------------------------------------------------------------------
StyledTextEditorRefData::StyledTextEditorRefData() : wxObjectRefData(),
    m_fileName(STE_DefaultFileName),
    m_popupMenu(NULL), m_popupMenu_static(FALSE),
    m_languageId(0)
{
}

StyledTextEditorRefData::~StyledTextEditorRefData()
{
    if (m_popupMenu && !m_popupMenu_static)
        delete m_popupMenu;
}

//-----------------------------------------------------------------------------
// StyledTextEditor
//-----------------------------------------------------------------------------
IMPLEMENT_CLASS(StyledTextEditor, wxStyledTextCtrl)

BEGIN_EVENT_TABLE(StyledTextEditor, wxStyledTextCtrl)
    EVT_SET_FOCUS            (StyledTextEditor::OnSetFocus)
    EVT_ERASE_BACKGROUND     (StyledTextEditor::OnEraseBackground)

    EVT_RIGHT_UP             (StyledTextEditor::OnRightUp)
    EVT_KEY_DOWN             (StyledTextEditor::OnKeyDown)
    EVT_MOUSEWHEEL           (StyledTextEditor::OnMouseWheel)

    EVT_MENU                 (wxID_ANY, StyledTextEditor::OnMenu)

    EVT_STC_CHARADDED        (wxID_ANY, StyledTextEditor::OnSTCCharAdded)
    EVT_STC_UPDATEUI         (wxID_ANY, StyledTextEditor::OnSTCUpdateUI)
    EVT_STC_MARGINCLICK      (wxID_ANY, StyledTextEditor::OnSTCMarginClick)

    EVT_STE_STATE_CHANGED    (wxID_ANY, StyledTextEditor::OnSTEState)
    EVT_STE_SET_FOCUS        (wxID_ANY, StyledTextEditor::OnSTEFocus)

    EVT_FIND                 (wxID_ANY, StyledTextEditor::OnFindDialog)
    EVT_FIND_NEXT            (wxID_ANY, StyledTextEditor::OnFindDialog)
    EVT_FIND_REPLACE         (wxID_ANY, StyledTextEditor::OnFindDialog)
    EVT_FIND_REPLACE_ALL     (wxID_ANY, StyledTextEditor::OnFindDialog)
    EVT_FIND_CLOSE           (wxID_ANY, StyledTextEditor::OnFindDialog)
END_EVENT_TABLE()

// This is for wxWin 2.4 which doesn't have a Create function so you can't 
// init the vars before wxSTC starts sending events.
// It also doubles as a simple way to stop event processing, for example when
// Destroy() is called it waits for an Idle event, but you can get a focus event
// before that and, you crash.
#define STE_INITNAME wxT("*~DuMmY_No-NaMe~*") // not 1337 speak, just unique :)
#define STE_INITRETURN if (!m_sendEvents || IsBeingDeleted() || (GetName() == STE_INITNAME)) return; 
#define STE_INITRETURNVAL(a) if (!m_sendEvents || IsBeingDeleted() || (GetName() == STE_INITNAME)) return a;

StyledTextEditor::StyledTextEditor( wxWindow *parent, wxWindowID id,
                                    const wxPoint& pos, const wxSize& size,
                                    long style, 
                                    const StyledTextEditorOptions& options,
                                    const wxString &name )
#if wxMINOR_VERSION < 5  
                 : wxStyledTextCtrl( parent, id, pos, size, style, STE_INITNAME )
#endif // wxMINOR_VERSION < 5
                   
{
    Init();
    Create(parent, id, pos, size, style, options, name);
}

#if wxMINOR_VERSION > 4  
void StyledTextEditor::Create( wxWindow *parent, wxWindowID id,
                               const wxPoint& pos, const wxSize& size, 
                               long style, 
                               const StyledTextEditorOptions& options, 
                               const wxString& name )
{
    wxStyledTextCtrl::Create(parent, id, pos, size, style, name);
#else
void StyledTextEditor::Create( wxWindow *WXUNUSED(parent), wxWindowID WXUNUSED(id),
                               const wxPoint& WXUNUSED(pos), const wxSize& size, 
                               long WXUNUSED(style), 
                               const StyledTextEditorOptions& options, 
                               const wxString& name )
{
#endif // wxMINOR_VERSION > 4 

    if ((size.x > 0) && (size.y > 0))
        SetBestSize(size);
    
    // turn on sending events - AFTER vars initialized (for wx2.4)
    SetName(name);    
    m_sendEvents = TRUE;
    
    GetSTERefData()->m_options = options;
    
    if (CanPaste())
        m_state |= STE_CANPASTE;
    if (!GetFindString().IsEmpty())
        m_state |= STE_CANFIND;
    
    SetMarginType(marginNumber, wxSTC_MARGIN_NUMBER);
    SetMarginType(marginMarker, wxSTC_MARGIN_SYMBOL);
    SetMarginType(marginFold,   wxSTC_MARGIN_SYMBOL);
    SetMarginMask(marginFold,   wxSTC_MASK_FOLDERS);

    SetMarginSensitive(marginMarker, TRUE);
    SetMarginSensitive(marginFold, TRUE);

    SetMarginWidth(0, 0);  // for some reason margin 1 is not set to 0
    SetMarginWidth(1, 0);
    SetMarginWidth(2, 0);

    // set visibility policy
    SetVisiblePolicy(wxSTC_VISIBLE_STRICT|wxSTC_VISIBLE_SLOP, 1);
    SetXCaretPolicy(wxSTC_CARET_EVEN|wxSTC_VISIBLE_STRICT|wxSTC_CARET_SLOP, 1);
    SetYCaretPolicy(wxSTC_CARET_EVEN|wxSTC_VISIBLE_STRICT|wxSTC_CARET_SLOP, 1);
   
/*
==24472== Invalid read of size 1
==24472==    at 0x408B8AEA: LineLayoutCache::Dispose(LineLayout*) (Editor.cxx:281)
==24472==    by 0x408CF63F: AutoLineLayout::Set(LineLayout*) (Editor.cxx:531)
==24472==    by 0x408C1C13: Editor::Paint(Surface*, PRectangle) (Editor.cxx:2607)
==24472==    by 0x4089F99D: ScintillaWX::DoPaint(wxDC*, wxRect) (ScintillaWX.cpp:557)
==24472==  Address 0x4534AC80 is 16 bytes inside a block of size 92 free'd
==24472==    at 0x4002B593: operator delete(void*) (vg_replace_malloc.c:188)
==24472==    by 0x408B7E7D: LineLayout::~LineLayout() (Editor.cxx:68)
==24472==    by 0x408B8960: LineLayoutCache::Retrieve(int, int, int, int, int, int) (Editor.cxx:255)
==24472==    by 0x408BE7D3: Editor::RetrieveLineLayout(int) (Editor.cxx:1812)
==24472== 
*/
    // DO NOT USE! This leads to a crash eventually - fixed in Scintilla CVS
    // wait until wxWidgets uses Scintilla 1.61
    //SetLayoutCache(wxSTC_CACHE_PAGE);

    if (GetOptions().HasEditorOption(STE_CREATE_POPUPMENU))
        SetPopupMenu(CreatePopupMenu(GetOptions().GetMenuOptions()), FALSE);
    
    // Ok if they're invalid
    RegisterPrefs(GetOptions().GetEditorPrefs());
    RegisterStyles(GetOptions().GetEditorStyles());
    RegisterLangs(GetOptions().GetEditorLangs());

    GetSTERefData()->AddEditor(this);
    
    if (GetOptions().GetMenuManager() && (GetPopupMenu() || GetMenuBar()))
    {
        //wxAcceleratorTable table(GetOptions().GetMenuManager()->CreateAcceleratorTable(GetPopupMenu(), GetMenuBar()));
        //SetAcceleratorTable(table);
    }
    
    wxCommandEvent event(wxEVT_STE_CREATED, GetId());
    event.SetEventObject(this);
    GetParent()->GetEventHandler()->ProcessEvent(event);
}

void StyledTextEditor::Init()
{
    m_refData = new StyledTextEditorRefData;
    m_sendEvents = FALSE;
    m_activating = FALSE;
    m_state = 0; 
}

StyledTextEditor::~StyledTextEditor()
{
    // Kill all these so that an extraneous focus event won't make us segfault
    // Yes we're in the destructor... strange things happen
    m_sendEvents = FALSE;
    
    // Don't bother trying to update anymore
    if (GetSTERefData()->GetRefCount() == 1)
    {
        SetPopupMenu(NULL, FALSE);
        SetMenuBar(NULL);
        SetToolBar(NULL);
    }

    GetSTERefData()->RemoveEditor(this);
    
    // don't destroy prefs since we may be a refed editor, remove us though
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().RemoveEditor(this);
    if (GetEditorStyles().Ok())
        GetEditorStyles().RemoveEditor(this);
    if (GetEditorLangs().Ok())
        GetEditorLangs().RemoveEditor(this);
}

bool StyledTextEditor::Destroy()
{
    // Kill all these so that an extraneous focus event won't make us segfault
    m_sendEvents = FALSE;
    
    // Don't bother trying to update anymore
    if (GetSTERefData()->GetRefCount() == 1)
    {
        SetPopupMenu(NULL, FALSE);
        SetMenuBar(NULL);
        SetToolBar(NULL);
    }

    GetSTERefData()->RemoveEditor(this);

    // don't destroy prefs since we may be a refed editor, remove us though
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().RemoveEditor(this);
    if (GetEditorStyles().Ok())
        GetEditorStyles().RemoveEditor(this);
    if (GetEditorLangs().Ok())
        GetEditorLangs().RemoveEditor(this);
    
    return wxStyledTextCtrl::Destroy();
}

void StyledTextEditor::ShutDown()
{
    m_sendEvents = FALSE;
}

void StyledTextEditor::RefEditor(StyledTextEditor *origEditor)
{
    wxCHECK_RET(origEditor, wxT("Invalid editor to ref"));
    
    // remove us from refData
    GetSTERefData()->RemoveEditor(this);
    
    //Ref our data
    Ref(*origEditor);
    // Ref scintilla's editor
    AddRefDocument(origEditor->GetDocPointer());
    SetDocPointer(origEditor->GetDocPointer());

    GetSTERefData()->AddEditor(this);
    
    // register us into the prefs, if any
    if (GetEditorStyles().Ok())
        GetEditorStyles().RegisterEditor(this);
    if (GetEditorLangs().Ok())
        GetEditorLangs().RegisterEditor(this);
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().RegisterEditor(this);
}

void StyledTextEditor::OnSTCUpdateUI(wxStyledTextEvent &event)
{ 
    STE_INITRETURN

    //static long i=0; wxPrintf(wxT("UpdateUI %d\n"), i++);
    ForceColWidth();
    
    DoBraceMatch();
    UpdateCanDo(TRUE);
    event.Skip(TRUE);
}

bool StyledTextEditor::WrapLine(int /*line*/, int /*col*/)
{
    return FALSE;
/*    
    const wxString lineText = GetLineText(linePos);
    int lineLen = lineText.Len();
    bool has_line_marker = (GetStyleAt(GetLineEndPosition(lineText) == 31);
    int n;

    if ((lineLen < 80) && !has_line_marker)
        return FALSE;

    if ((lineLen < 80) && has_line_marker)
    {
        for (n=lineLen-1; n>=0; n--)
        {
            if (
            
        }                
    }
*/    
}

void StyledTextEditor::ForceColWidth()
{
/*
    int n, linePos = 0;
    int pos = GetCurrentPos();
    int line = LineFromPosition(pos);
    wxString lineText = GetCurLine(&linePos);
    int lineLen = lineText.Len();
    int lineEndPos = pos + lineLen - linePos;
    //GetLineEndPosition
    wxPrintf(wxT("Force col pos %d line pos %d line len %d end pos%d\n"), pos, linePos, lineLen, lineEndPos);
    
    bool has_line_marker = GetStyleAt(lineEndPos) == 31;
    
    if ((lineLen < 80) && !has_line_marker)
        return;
    
    // already been here, try to suck up next line
    if ((lineLen < 80) && has_line_marker)
    {
        wxPrintf(wxT("Styled at 31\n"));
        bool try_more = TRUE;
        while (try_more)
        {
            
            try_more = GetStyleAt(GetLineEndPosition(line)) == 31;
            linePos++;
        }
    }
    else if (lineLen > 80)
    {
        
        StartStyling(lineEndPos, 0xff);
        SetStyling(1, 31);
        wxPrintf(wxT("Styling at %d\n"), lineEndPos);
    }
*/
}

void StyledTextEditor::UpdateCanDo(bool send_event)
{
    STE_INITRETURN
    
    long stateChanged = 0;
    
    if (HasState(STE_MODIFIED) != GetModify())
    {
        SetStateSingle(STE_MODIFIED, !HasState(STE_MODIFIED));
        stateChanged |= STE_MODIFIED;
    }
    if (HasState(STE_CANCUT) != CanCut())
    {
        SetStateSingle(STE_CANCUT, !HasState(STE_CANCUT));
        stateChanged |= STE_CANCUT;
    }
    if (HasState(STE_CANCOPY) != CanCopy())
    {
        SetStateSingle(STE_CANCOPY, !HasState(STE_CANCOPY));
        stateChanged |= STE_CANCOPY;
    }
    if (HasState(STE_CANPASTE) != (!GetReadOnly() || CanPaste())) // FIXME CanPaste()
    {
        // You get 2 UpdateUI events per key press, the first CanPaste
        // returns false since SelectionContainsProtected->RangeContainsProtected
        // returns true which is a bug in scintilla I think
        //printf("m_canpaste %d %d %d\n", m_canpaste, CanPaste(), GetReadOnly());

        SetStateSingle(STE_CANPASTE, !HasState(STE_CANPASTE));
        stateChanged |= STE_CANPASTE;
    }
    if (HasState(STE_CANUNDO) != CanUndo())
    {
        SetStateSingle(STE_CANUNDO, !HasState(STE_CANUNDO));
        stateChanged |= STE_CANUNDO;
    }
    if (HasState(STE_CANREDO) != CanRedo())
    {
        SetStateSingle(STE_CANREDO, !HasState(STE_CANREDO));
        stateChanged |= STE_CANREDO;
    }
    if (HasState(STE_CANSAVE) != CanSave())
    {
        SetStateSingle(STE_CANSAVE, !HasState(STE_CANSAVE));
        stateChanged |= STE_CANSAVE;
    }
    if (CanFind() != (!GetFindString().IsEmpty()))
    {
        // just reset it to unknown
        SetStateSingle(STE_CANFIND, !GetFindString().IsEmpty());
        stateChanged |= STE_CANFIND;
    }    
    
    if (send_event && stateChanged)
        SendEvent(wxEVT_STE_STATE_CHANGED, stateChanged, GetState(), GetFileName());
}

long StyledTextEditor::GetState() const 
{ 
    return m_state; 
}
void StyledTextEditor::SetState(long state) 
{ 
    m_state = state; 
}

void StyledTextEditor::OnMouseWheel(wxMouseEvent& event)
{
    // FIXME this should be fixed in GTK soon and can be removed in wx > 2.4.2
    if (event.m_linesPerAction == 0)
        event.m_linesPerAction = 3;
    
    event.Skip();
}

void StyledTextEditor::OnKeyDown(wxKeyEvent& event)
{
    //wxPrintf(wxT("Char %d %d %d\n"), int('c'), event.GetKeyCode(), event.AltDown());
    
    switch ( event.GetKeyCode() )
    {
        case WXK_ESCAPE:
        {
            bool has_sel = GetSelectionStart() != GetSelectionEnd();
            
            // note: Clear() actually deletes the selected text
            if (has_sel)
                SetSelection(GetCurrentPos() , GetCurrentPos());
            // FIXME - clear indication always?
            //else if (!GetReadOnly())
            //    ClearAllIndicators();
            
            break;
        }
        case int('c') :
        case int('C') : // FIXME GTK2 generates 'C' for the key c
        {
            // Make ALT-c copy to primary selection so we can paste into xterms
            if (event.AltDown() && !event.ControlDown())
            {
                if (wxTheClipboard->Open()) 
                {
                    wxString text(GetSelectedText());
                    wxTheClipboard->UsePrimarySelection(TRUE);
                    wxTheClipboard->SetData(new wxTextDataObject(text));
                    wxTheClipboard->Close();
                }
            }
            else 
                event.Skip();
            
            break;
        }
        case int('y') :
        case int('Y') : // FIXME GTK2 generates 'C' for the key c
        {
            if (event.AltDown())
                RemoveCharsAroundPos();
            else
                event.Skip();
            
            break;
        }
        default : event.Skip(); break;
    }
}

void StyledTextEditor::OnSTCCharAdded(wxStyledTextEvent &event)
{
    event.Skip(TRUE);

    wxChar chr = event.GetKey();
    
    //wxPrintf(wxT("Char added %d '%c'\n"), int(chr), chr);
    
    // Change this if support for mac files with \r is needed
    if ((chr == wxT('\n')) && GetEditorPrefs().Ok() && 
         GetEditorPrefs().GetPrefBool(STE_PREF_AUTOINDENT))
    {
        int line = GetCurrentLine();
        int indent = line < 1 ? 0 : GetLineIndentation(line - 1);

        if (indent != 0)
		{
			SetLineIndentation(line, indent);
			GotoPos(GetLineIndentPosition(line));
	    }
    }  
	
    // FIXME - clear indication always?
    //ClearIndication(GetCurrentPos(), -1);
    //ClearIndication(wxMax(GetCurrentPos()-2, 1), -1);
}

void StyledTextEditor::OnSTCMarginClick(wxStyledTextEvent &event)
{
    if (event.GetMargin() == marginFold)
    {
        int line  = LineFromPosition(event.GetPosition());
        int level = GetFoldLevel(line);
        if (HasBit(level, wxSTC_FOLDLEVELHEADERFLAG))
            ToggleFold(line);
    }
    else
        event.Skip(TRUE);
}

void StyledTextEditor::OnSetFocus(wxFocusEvent &event)
{
    STE_INITRETURN
    event.Skip();
    
    // check to make sure that the parent is not being deleted
    wxWindow *parent = GetParent();
    while (parent)
    {
        if (parent->IsBeingDeleted())
        {
            ShutDown();
            return;
        }
        
        parent = parent->GetParent();
    }
    
    // in GTK2 you can get a focus event when not shown
    if (IsShown())
        SendEvent(wxEVT_STE_SET_FOCUS, 0, GetState(), GetFileName());
}
void StyledTextEditor::OnSTEFocus(StyledTextEditorEvent &event)
{
    STE_INITRETURN
    if (m_activating)
        return;

    event.Skip();    
    
    UpdateCanDo(FALSE); // no events since nothing happened

    if (GetToolBar())
        UpdateToolBarTools(GetToolBar());
    if (GetMenuBar())
        UpdateMenuBarItems(GetMenuBar());
        
    // block recursive isaltered, show/close dialog, focus event, isaltered...
    m_activating = TRUE;
    IsAlteredOnDisk(TRUE);
    m_activating = FALSE;
}

bool StyledTextEditor::PositionToXY(long pos, long *col, long *row)
{
    if ((pos < 0) || (pos > GetLength()))
    {
        if (col) *col = 0;
        if (row) *row = 0;
        return FALSE;
    }

    int r = LineFromPosition(pos);
    if (row) *row = r;
    if (col) *col = pos - PositionFromLine(r);
    return TRUE;
}

int StyledTextEditor::GetWordCount()
{
    const wxString text = GetText();
    size_t n, len = text.Length();
    const wxChar *c = text.GetData();
    int count = 0;
    bool new_word = FALSE;

    // a word is a series of wxIsalnum
    for (n=0; n<len; ++n, ++c)
    {
        if (wxIsalnum(*c))
        {
            if (!new_word)
            {
                new_word = TRUE;
                count++;
            }
        }
        else
            new_word = FALSE;
    }

    return count;
}

void StyledTextEditor::GetEOLCount(int *crlf_, int *cr_, int *lf_, int *tabs_)
{
    int crlf = 0, cr = 0, lf = 0, tabs = 0;
    const wxString text = GetText();
    size_t n, len = text.Length();
    const wxChar *c = text.GetData();

    for (n=0; n<len; ++n, ++c)
    {
        if ((*c) == wxT('\r'))
        {
            if ((n<len-1) && (c[1] == wxT('\n')))
            {
                ++crlf;
                ++n;
                ++c;
            }
            else
                ++cr;
        }
        else if ((*c) == wxT('\n'))
            ++lf;
        else if ((*c) == wxT('\t'))
            ++tabs;
    }

    if (crlf_) *crlf_ = crlf;
    if (cr_)   *cr_   = cr;
    if (lf_)   *lf_   = lf;
    if (tabs_) *tabs_ = tabs;
}

void StyledTextEditor::SetIndentation(int width, int top_line, int bottom_line)
{
    if (top_line < 0)
        top_line = LineFromPosition(GetSelectionStart());
    if (bottom_line < 0)
        bottom_line = LineFromPosition(GetSelectionEnd());

    BeginUndoAction();
    for (int n=top_line; n<=bottom_line; n++)
        SetLineIndentation(n, wxMax(GetLineIndentation(n) + width, 0));
    EndUndoAction();
}

void StyledTextEditor::ConvertTabsToSpaces(bool to_spaces, int start_pos, int end_pos)
{
    int pos = GetCurrentPos();

    int orig_sel_start = GetSelectionStart();
    int orig_sel_end = GetSelectionEnd();
    
    if (start_pos < 0)
        start_pos = orig_sel_start;
    if (end_pos < 0)
        end_pos = orig_sel_end;

    if (start_pos == end_pos)
    {
        start_pos = 0;
        end_pos = GetTextLength();
    }

    SetTargetStart(start_pos);
    SetTargetEnd(end_pos);
    wxString findString    = !to_spaces ? wxString(wxT(' '), GetTabWidth()) : wxT("\t");
    wxString replaceString =  to_spaces ? wxString(wxT(' '), GetTabWidth()) : wxT("\t");
    int diff = (int)replaceString.Length() - (int)findString.Length();

    SetSearchFlags(0);
    int count = 0;
    
    BeginUndoAction();
    int find_pos = SearchInTarget(findString);
    while (find_pos >= 0)
    {
        count++;
        ReplaceTarget(replaceString);
        SetTargetStart(find_pos);
        end_pos += diff;
        SetTargetEnd(end_pos);
        find_pos = SearchInTarget(findString);
    }
    EndUndoAction();

    int len = GetTextLength();
    // return cursor to last position
    GotoPos(wxMin(pos, len)); 
    // reselect what they had
    if (orig_sel_start != orig_sel_end)
    {
        orig_sel_end += count*(int(replaceString.Len()) - int(findString.Len()));
        SetSelection(orig_sel_start, orig_sel_end);
    }
}

bool StyledTextEditor::RemoveTrailingWhitespace()
{
    bool done = FALSE;
    BeginUndoAction();
    for (int n = 0; n < GetLineCount(); n++)
    {
        int line_start = PositionFromLine(n);
        int line_end = GetLineEndPosition(n);
        int pos;
        for (pos = line_end; pos > line_start; pos--)
        {
            char chr = (char)GetCharAt(pos-1);
            if ((chr != ' ') && (chr != '\t')) break;
        }
        if (pos < line_end)
        {
            done = TRUE;
            SetTargetStart(pos);
            SetTargetEnd(line_end);
            ReplaceTarget(wxEmptyString);
        }
    }
    EndUndoAction();
    return done;
}

bool StyledTextEditor::RemoveCharsAroundPos(int pos, const wxString& remove)
{
    if (pos < 0)
        pos = GetCurrentPos();
    
    if (pos > GetLength()) // yep not >=
        return FALSE;
    
    int n, line = LineFromPosition(pos);
    int line_start = LineFromPosition(line);
    int line_end   = GetLineEndPosition(line);
    
    int space_start = pos;
    int space_end   = pos;
    
    for (n = pos; n > line_start; n--)
    {
        wxChar chr = (wxChar)GetCharAt(n-1);
        if (remove.Find(chr) != -1) 
            space_start = n-1;
        else
            break;
    }
    for (n = pos; n < line_end; n++)
    {
        wxChar chr = (wxChar)GetCharAt(n);
        if (remove.Find(chr) != -1) 
            space_end = n+1;
        else
            break;
    }
    
    if (space_start != space_end)
    {
        SetTargetStart(space_start);
        SetTargetEnd(space_end);
        ReplaceTarget(wxEmptyString);
        return TRUE;
    }
    return FALSE;
}

bool StyledTextEditor::ShowConvertEOLModeDialog()
{
    int eol_mode = GetEOLMode();
    
    wxSingleChoiceDialog dialog(this, 
                      wxString(wxT("Current EOL : "))+EOLModeStrings[eol_mode], 
                      wxT("Convert EOL mode"), 3, EOLModeStrings);
    dialog.SetSelection(eol_mode);
    
    if ( dialog.ShowModal() != wxID_OK )
        return FALSE;
    
    int choice = dialog.GetSelection();

    if (GetEditorPrefs().Ok())
        GetEditorPrefs().SetPrefByID(ID_STE_PREF_EOLMODE, choice);
    else
        SetEOLMode(choice);

    ConvertEOLs(choice);
    return TRUE;
}

bool StyledTextEditor::ShowSetZoomDialog()
{
    wxNumberEntryDialog numDlg(this,
                               wxT("Zoom text : -10...20 (not all fonts supported)"),
                               wxEmptyString,
                               wxT("Change text font size"),
                               GetZoom(), -10, 20, wxDefaultPosition);
#if wxMINOR_VERSION < 5 
    // fix the spinctrl value since src/generic/numdlgg.cpp in 2.4 uses "%lu"
    if (GetZoom() < 0)    
        numDlg.m_spinctrl->SetValue(GetZoom());
#endif // wxMINOR_VERSION < 5  
    
    if (numDlg.ShowModal() == wxID_CANCEL)
        return FALSE;

    int val = numDlg.GetValue();
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().SetPrefByID(ID_STE_PREF_ZOOM, val);
    else
        SetZoom(val);

    return TRUE;
}

// This code copied from SciTEBase.cxx
// Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
enum { noPPC, ppcStart, ppcMiddle, ppcEnd, ppcDummy };

int StyledTextEditor::IsLinePreprocessorCondition(const wxString &line)
{
    if (!GetEditorLangs().Ok() || line.IsEmpty())
        return noPPC;

    const wxString preprocessorSymbol = GetEditorLangs().GetPreprocessorSymbol(GetLanguageId());
    const wxString preprocCondStart   = GetEditorLangs().GetPreprocessorStart(GetLanguageId());
    const wxString preprocCondMiddle  = GetEditorLangs().GetPreprocessorMid(GetLanguageId());
    const wxString preprocCondEnd     = GetEditorLangs().GetPreprocessorEnd(GetLanguageId());

    const wxChar *currChar = line.GetData();
    wxString word;

    while (wxIsspace(*currChar) && *currChar)
        currChar++;

    if (preprocessorSymbol && (*currChar == preprocessorSymbol))
    {
        currChar++;
        while (wxIsspace(*currChar) && *currChar)
            currChar++;

        while (!wxIsspace(*currChar) && *currChar)
            word += wxString(*currChar++);

        if (preprocCondStart.Contains(word))
            return ppcStart;

        if (preprocCondMiddle.Contains(word))
            return ppcMiddle;

        if (preprocCondEnd.Contains(word))
            return ppcEnd;
    }
    return noPPC;
}

// This code copied from SciTEBase.cxx
// Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
bool StyledTextEditor::FindMatchingPreprocessorCondition(
    int &curLine,               ///< Number of the line where to start the search
    int direction,              ///< Direction of search: 1 = forward, -1 = backward
    int condEnd1,               ///< First status of line for which the search is OK
    int condEnd2)               ///< Second one

{
    bool isInside = FALSE;
    wxString line;
    int status, level = 0;
    int maxLines = GetLineCount()-1;

    while ((curLine < maxLines) && (curLine > 0) && !isInside)
    {
        curLine += direction;   // Increment or decrement
        line = GetLine(curLine);
        status = IsLinePreprocessorCondition(line);

        if (((direction == 1) && (status == ppcStart)) || ((direction == -1) && (status == ppcEnd)))
            level++;
        else if ((level > 0) && (((direction == 1) && (status == ppcEnd)) || ((direction == -1) && (status == ppcStart))))
            level--;
        else if ((level == 0) && ((status == condEnd1) || (status == condEnd2)))
            isInside = TRUE;
    }

    return isInside;
}

// This code copied from SciTEBase.cxx
// Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
bool StyledTextEditor::FindMatchingPreprocCondPosition(
    bool isForward,             ///< @c true if search forward
    int &mppcAtCaret,           ///< Matching preproc. cond.: current position of caret
    int &mppcMatch)             ///< Matching preproc. cond.: matching position
{
    bool isInside = FALSE;
    int curLine;
    int status;

    if (!GetEditorLangs().Ok())
        return FALSE;

    // Get current line
    curLine = LineFromPosition(mppcAtCaret);
    wxString line = GetLine(curLine);
    status = IsLinePreprocessorCondition(line);

    switch (status)
    {
        case ppcStart:
        {
            if (isForward)
                isInside = FindMatchingPreprocessorCondition(curLine, 1, ppcMiddle, ppcEnd);
            else
            {
                mppcMatch = mppcAtCaret;
                return TRUE;
            }
            break;
        }
        case ppcMiddle:
        {
            if (isForward)
                isInside = FindMatchingPreprocessorCondition(curLine, 1, ppcMiddle, ppcEnd);
            else
                isInside = FindMatchingPreprocessorCondition(curLine, -1, ppcStart, ppcMiddle);

            break;
        }
        case ppcEnd:
        {
            if (isForward)
            {
                mppcMatch = mppcAtCaret;
                return TRUE;
            }
            else
                isInside = FindMatchingPreprocessorCondition(curLine, -1, ppcStart, ppcMiddle);

            break;
        }
        default:        // Should be noPPC
        {
            if (isForward)
                isInside = FindMatchingPreprocessorCondition(curLine, 1, ppcMiddle, ppcEnd);
            else
                isInside = FindMatchingPreprocessorCondition(curLine, -1, ppcStart, ppcMiddle);

            break;
        }
    }

    if (isInside)
        mppcMatch = PositionFromLine(curLine); //SendEditor(SCI_POSITIONFROMLINE, curLine);

    return isInside;
}

bool IsBrace(const char c) { return c && (strchr("()[]{}<>", c) != NULL); }

// This code copied from SciTEBase.cxx
// Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
bool StyledTextEditor::DoFindMatchingBracePosition(int &braceAtCaret, int &braceOpposite, bool sloppy)
{
    bool isInside = false;

    int bracesStyle = 10; // FIXME added
    int lexLanguage = GetLexer();
    int bracesStyleCheck = bracesStyle; // FIXME what is this?
    int caretPos = GetCurrentPos();
    braceAtCaret = -1;
    braceOpposite = -1;
    char charBefore = '\0';
    char styleBefore = '\0';
    int lengthDoc = GetLength();
    if ((lengthDoc > 0) && (caretPos > 0))
    {
        // Check to ensure not matching brace that is part of a multibyte character
        if (PositionBefore(caretPos) == (caretPos - 1))
        {
            charBefore = GetCharAt(caretPos-1);
            styleBefore = static_cast<char>(GetStyleAt(caretPos-1)&31);
        }
    }
    // Priority goes to character before caret
    if (charBefore && IsBrace(charBefore) &&
        ((styleBefore == bracesStyleCheck) || (!bracesStyle)))
    {
        braceAtCaret = caretPos - 1;
    }

    bool colonMode = false;
    if ((lexLanguage == wxSTC_LEX_PYTHON) &&
        (':' == charBefore) && (wxSTC_P_OPERATOR == styleBefore))
    {
        braceAtCaret = caretPos - 1;
        colonMode = true;
    }
    bool isAfter = true;
    if ((lengthDoc > 0) && sloppy && (braceAtCaret < 0) && (caretPos < lengthDoc))
    {
        // No brace found so check other side
        // Check to ensure not matching brace that is part of a multibyte character
        if (PositionAfter(caretPos) == (caretPos + 1))
        {
            char charAfter = GetCharAt(caretPos);
            char styleAfter = static_cast<char>(GetStyleAt(caretPos-1)&31);
            if (charAfter && IsBrace(charAfter) && (styleAfter == bracesStyleCheck))
            {
                braceAtCaret = caretPos;
                isAfter = false;
            }
            if ((lexLanguage == wxSTC_LEX_PYTHON) &&
                (':' == charAfter) && (wxSTC_P_OPERATOR == styleAfter))
            {
                braceAtCaret = caretPos;
                colonMode = true;
            }
        }
    }
    if (braceAtCaret >= 0)
    {
        if (colonMode)
        {
            int lineStart = LineFromPosition(braceAtCaret);
            int lineMaxSubord = GetLastChild(lineStart, -1);
            braceOpposite = GetLineEndPosition(lineMaxSubord);
        }
        else
            braceOpposite = BraceMatch(braceAtCaret);

        if (braceOpposite > braceAtCaret)
            isInside = isAfter;
        else
            isInside = !isAfter;
    }
    return isInside;
}
// This code copied from SciTEBase.cxx
// Copyright 1998-2003 by Neil Hodgson <neilh@scintilla.org>
void StyledTextEditor::DoBraceMatch() {
    //if (!bracesCheck)
    //        return;
    int braceAtCaret = -1;
    int braceOpposite = -1;
    bool bracesSloppy = FALSE; // FIXME added
    DoFindMatchingBracePosition(braceAtCaret, braceOpposite, bracesSloppy);

    //wxPrintf(wxT("Found brace %d, at %d opp %d\n"), int(found), braceAtCaret, braceOpposite);
    
    if ((braceAtCaret != -1) && (braceOpposite == -1))
    {
        BraceBadLight(braceAtCaret);
        SetHighlightGuide(0);
    }
    else // must run this to unhighlight last hilighted brace
    {
        char chBrace = static_cast<char>(GetCharAt(braceAtCaret));
        BraceHighlight(braceAtCaret, braceOpposite);
        int columnAtCaret = GetColumn(braceAtCaret);
        int columnOpposite = GetColumn(braceOpposite);
        if (chBrace == ':')
        {
            int lineStart = LineFromPosition(braceAtCaret);
            int indentPos = GetLineIndentPosition(lineStart);
            int indentPosNext = GetLineIndentPosition(lineStart + 1);
            columnAtCaret = GetColumn(indentPos);
            int columnAtCaretNext = GetColumn(indentPosNext);
            int indentSize = GetIndent();
            if (columnAtCaretNext - indentSize > 1)
                columnAtCaret = columnAtCaretNext - indentSize;
            //Platform::DebugPrintf(": %d %d %d\n", lineStart, indentPos, columnAtCaret);
            if (columnOpposite == 0)        // If the final line of the structure is empty
                columnOpposite = columnAtCaret;
        }

        // they only get hilighted when SetIndentationGuides is set TRUE
        if (GetEditorPrefs().Ok() && GetEditorPrefs().GetPref(STE_PREF_INDENTGUIDES))
            SetHighlightGuide(wxMin(columnAtCaret, columnOpposite));
    }
}

wxString StyledTextEditor::GetFileName() const 
{ 
    return GetSTERefData()->m_fileName; 
}

void StyledTextEditor::SetFileName(const wxString &fileName, bool send_event)
{
    GetSTERefData()->m_fileName = fileName;
    if (send_event)
        SendEvent(wxEVT_STE_STATE_CHANGED, STE_FILENAME, GetState(), fileName);
}

// FIXME: loading files in wxSTC is broken for unicode, use this until 2.4.3
// this code from contrib/src/stc/stc.cpp
bool wxStyledTextCtrl_LoadFile(StyledTextEditor *editor, const wxString& filename)
{
    bool success = false;
    wxFile file(filename, wxFile::read);

    if (file.IsOpened())
    {
        wxString contents;
        off_t len = file.Length();
        if (len > 0)
        {
#if wxUSE_UNICODE
            wxMemoryBuffer buffer(len+1);        // *** len + 1 was bug
            success = (file.Read(buffer.GetData(), len) == len);
            ((char *)buffer.GetData())[len] = 0; // *** not setting last char 0 was bug

/*            
            char *data = (char*)buffer.GetData();
            size_t n=99;
            for (n=0; n<len; n++)
            {
                if (isprint(int(*data)) || isspace(int(*data)))
                {
                    data++;
                }
                else
                {
                    *data = 0;
                    break;
                }
            }
            
            wxPrintf(wxT("Error %d %d\n"), int(len), int(n));
*/

            if (success)
                contents = wxString(buffer, *wxConvCurrent, len+1);
#else
            wxString buffer;
            success = (file.Read(wxStringBuffer(buffer, len), len) == (unsigned)len);
            contents = buffer;
#endif
        }
        else
            success = true;             // empty file is ok

        if (success)
        {
            editor->SetText(contents);
            editor->EmptyUndoBuffer();
            editor->SetSavePoint();
        }
    }

    return success;
}

bool StyledTextEditor::LoadFile( const wxString &fileName_, const wxString &extensions_ )
{
    if (GetOptions().HasEditorOption(STE_QUERY_SAVE_MODIFIED) &&
         (QuerySaveIfModified(TRUE) == wxCANCEL))
        return FALSE;

    wxString fileName = fileName_;
    wxString extensions = !extensions_.IsEmpty() ? extensions_ : GetDefaultFileExtensions();
/*    
    extensions.Clear();
    for (int n=0; n<GetEditorLangs().GetCount(); n++)
    {
        wxString f = GetEditorLangs().GetFileFilter(n);  // FIXME where to put this?
        if (f.IsEmpty())
            continue;
        
        extensions += f;
        if ( n != GetEditorLangs().GetCount()-1)
            extensions += wxT("|");
    }
*/
    
    if (fileName.IsEmpty())
    {
        fileName = GetFileName();
        wxString path;

        if (!fileName.IsEmpty())
        {
            wxFileName fn(fileName);
            path = fn.GetPath();
            fileName = fn.GetFullName();
        }
        else
            path = GetDefaultPath();

        fileName = wxFileSelector(wxT("Open file"), path, fileName, 
                                  wxEmptyString, extensions,
                                  wxOPEN|wxFILE_MUST_EXIST, this);

        if (fileName.IsEmpty())
            return FALSE;
    }
   
    if (!wxFileExists(fileName))
        return FALSE;

    wxFileName fName(fileName);
    if (!fName.IsAbsolute())
        fName.MakeAbsolute();

    fileName = fName.GetFullPath();
    SetDefaultPath(fName.GetPath(wxPATH_GET_VOLUME));

    wxStructStat statstr;
    wxStat( fileName, &statstr );
    if (statstr.st_size > 40000000)
    {
        wxMessageBox(wxT("This file is too large for this editor, sorry."),
                    wxT("Error loading file"), wxOK|wxICON_EXCLAMATION, this);

        return FALSE;
    }
    
    ClearAll();
    SetLanguage( fileName );
    
    //bool success = wxStyledTextCtrl::LoadFile(fileName);
    bool success = wxStyledTextCtrl_LoadFile(this, fileName);
    
    if (!success)
        return FALSE;

    SetFileModificationTime(fName.GetModificationTime());
    SetFileName(fileName, TRUE);
    UpdateCanDo(TRUE);
    
    return success;
}

bool StyledTextEditor::SaveFile( bool use_dialog, const wxString &extensions_ )
{
    wxString fileName = GetFileName();
    wxString extensions = !extensions_.IsEmpty() ? extensions_ : GetDefaultFileExtensions();

    // if not a valid filename or it wasn't loaded from disk - force dialog
    if (!fileName.IsEmpty())
    {
        wxFileName fName(fileName);
        if (!fName.IsOk())
            use_dialog = TRUE;
        // make them specify if file wasn't actually loaded from disk
        else if (!GetFileModificationTime().IsValid()) 
            use_dialog = TRUE;
    }
    
    if (fileName.IsEmpty() || use_dialog)
    {
        wxString path = wxGetCwd();

        if (!fileName.IsEmpty())
        {
            wxFileName fn(fileName);
            path = fn.GetPath();
            fileName = fn.GetFullName();
        }

        fileName = wxFileSelector( wxT("Save file"), path, fileName, 
                                   wxEmptyString, extensions,
                                   wxSAVE|wxOVERWRITE_PROMPT, this );

        if (fileName.IsEmpty()) return FALSE;
    }

    wxFile file(fileName, wxFile::write);
    const wxString st = GetText();

    if (file.Write(st))
    {
        file.Close();
        wxFileName fName(fileName);
        SetFileModificationTime(fName.GetModificationTime());
        if (use_dialog)
            SetDefaultPath(fName.GetPath(wxPATH_GET_VOLUME));
        
        SetSavePoint();
        SetFileName(fileName, TRUE);
        UpdateCanDo(TRUE);
        return TRUE;
    }
    
    return FALSE;
}

bool StyledTextEditor::NewFile( const wxString &title_ )
{
    if (GetOptions().HasEditorOption(STE_QUERY_SAVE_MODIFIED) &&
         (QuerySaveIfModified(TRUE) == wxCANCEL))
        return FALSE;

    wxString title = title_;

    if (title.IsEmpty())
    {
        title = wxGetTextFromUser(wxT("New file name"), wxT("New file"),
                                  GetDefaultFileName(), this);
        
        if (title.IsEmpty())
            return FALSE;
        
        if (wxIsWild(title))
        {
            int ret = wxMessageBox(wxT("The filename you specified contains wildcard character.\n")
                                   wxT("Please specify another or cancel to abort."),
                                   wxT("Invalid filename"), 
                                   wxOK|wxCANCEL|wxCENTRE|wxICON_ERROR, this);

            if (ret == wxCANCEL)
                return FALSE;
            
            return NewFile(wxEmptyString);
        }
    }
    
    ClearAll();
    EmptyUndoBuffer();
    SetFileName(title, TRUE);
    SetFileModificationTime(wxDateTime()); // set invalid time
    UpdateCanDo(TRUE);
    return TRUE;
}

int StyledTextEditor::QuerySaveIfModified(bool save_file)
{
    if (!IsModified())
        return wxNO;

    bool sendEvents = m_sendEvents;
    m_sendEvents = FALSE; // block focus when dialog closes
    
    int ret = wxMessageBox(wxT("File : '")+GetFileName()+wxT("' is unsaved.\n")
                           wxT("Would you like to save your file before closing?"),
                           wxT("Unsaved changes"), 
                           wxYES_NO|wxCANCEL|wxCENTRE|wxICON_QUESTION, this);

    m_sendEvents = sendEvents;
    
    if (save_file && (ret == wxYES))
        SaveFile(TRUE);

    return ret;
}

bool StyledTextEditor::IsAlteredOnDisk(bool show_reload_dialog)
{
    if (GetFileName().IsEmpty()) return FALSE;
    if (!GetFileModificationTime().IsValid()) return FALSE;
    wxFileName fName(GetFileName());
    if (!fName.FileExists()) return FALSE;

    wxLogNull nullLog;
    wxDateTime fileDT = fName.GetModificationTime();
    if (!fileDT.IsValid())
        return FALSE;

    bool altered = GetFileModificationTime().IsEarlierThan(fileDT);
    
    if (altered && show_reload_dialog)
    {
        int ret = wxMessageBox( _("The file :'")+GetFileName()+_T("' has been modified externally.\n")
                                _T("Would you like to reload the file?"),
                                _("File changed on disk"),
                                wxYES_NO | wxICON_QUESTION, this);
        if (ret == wxYES)
        {
            int visibleLine = GetFirstVisibleLine() + LinesOnScreen();
            int currentPos = GetCurrentPos();
            LoadFile(GetFileName());
            GotoLine(wxMin(visibleLine, GetNumberOfLines()));
            LineScroll(0, -2);
            GotoPos(wxMin(currentPos, GetLength()));
        }
        else
        {
            // reset to unknown, they don't care so don't ask again
            SetFileModificationTime(wxDateTime()); 
        }
    }
    
    return altered;
}

wxDateTime StyledTextEditor::GetFileModificationTime() const
{ 
    return GetSTERefData()->m_modifiedTime; 
}
void StyledTextEditor::SetFileModificationTime(const wxDateTime &dt)
{
    GetSTERefData()->m_modifiedTime = dt;
}

void StyledTextEditor::OnRightUp(wxMouseEvent &event)
{
    if (GetPopupMenu())
    {
        UpdateMenuItems(GetPopupMenu());
        if (!SendEvent(wxEVT_STE_POPUPMENU, 0, GetState(), GetFileName()))
            PopupMenu(GetPopupMenu(), event.GetPosition());
    }
    else
        event.Skip();
}

void StyledTextEditor::OnSTEState(StyledTextEditorEvent &event)
{
    STE_INITRETURN
    event.Skip();    
    
    wxMenu    *menu    = GetPopupMenu();
    wxMenuBar *menuBar = GetMenuBar();
    wxToolBar *toolBar = GetToolBar();
    
    if (!menu && !menuBar && !toolBar)
        return;
    
    if (event.HasStateChange(STE_CANSAVE))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_SAVE, event.GetStateValue(STE_CANSAVE));
    
    if (event.HasStateChange(STE_CANCUT))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_CUT, event.GetStateValue(STE_CANCUT));
    if (event.HasStateChange(STE_CANCOPY))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_COPY, event.GetStateValue(STE_CANCOPY));
    if (event.HasStateChange(STE_CANPASTE))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_PASTE, event.GetStateValue(STE_CANPASTE));
    if (event.HasStateChange(STE_CANUNDO))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_UNDO, event.GetStateValue(STE_CANUNDO));
    if (event.HasStateChange(STE_CANREDO))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_REDO, event.GetStateValue(STE_CANREDO));
    
    if (event.HasStateChange(STE_CANFIND))
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_FIND_NEXT, event.GetStateValue(STE_CANFIND));
}

void StyledTextEditor::UpdateMenuItems(wxMenu *menu_)
{
    wxMenu *menu = menu_ ? menu_ : GetPopupMenu();
    if (!menu) return;
    
    UpdateItems(menu, NULL, NULL);
}
void StyledTextEditor::UpdateMenuBarItems(wxMenuBar *menuBar_)
{
    wxMenuBar *menuBar = menuBar_ ? menuBar_ : GetMenuBar();
    if (!menuBar) return;

    UpdateItems(NULL, menuBar, NULL);
}
void StyledTextEditor::UpdateToolBarTools(wxToolBar *toolBar_)
                                          
{
    wxToolBar *toolBar = toolBar_ ? toolBar_ : GetToolBar();
    if (!toolBar) return;
    
    UpdateItems(NULL, NULL, toolBar);
}

void StyledTextEditor::UpdateItems(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar)
{
    if (!menu && !menuBar && !toolBar) return;
    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_SAVE, CanSave());
    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_CUT, CanCut());
    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_COPY, CanCopy());
    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_PASTE, CanPaste());

    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_FIND_NEXT, CanFind());
    STE_MM::DoCheckItem( menu, menuBar, toolBar, ID_STE_FIND_DOWN, GetFindDown());

    bool sel = GetSelectionStart() != GetSelectionEnd();
    bool lines = !sel ? FALSE : (LineFromPosition(GetSelectionStart()) != 
                                (LineFromPosition(GetSelectionEnd()))); 
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_UPPERCASE, sel);
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_LOWERCASE, sel);
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_LINES_JOIN, lines);
    //STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STE_LINES_SPLIT, TRUE);

    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_UNDO, CanUndo());
    STE_MM::DoEnableItem(menu, menuBar, toolBar, wxID_REDO, CanRedo());

    STE_MM::DoSetTextItem(menu, menuBar, ID_STE_PREF_EDGECOLUMN, wxString::Format(_T("Long l&ine marker column (%d)..."), GetEdgeColumn()));
    bool fold = GetMarginWidth(StyledTextEditor::marginFold) > 0;
    STE_MM::DoEnableItem(menu,  menuBar, toolBar, ID_STE_COLLAPSE_FOLDS, fold);
    STE_MM::DoEnableItem(menu,  menuBar, toolBar, ID_STE_EXPAND_FOLDS, fold);
    STE_MM::DoSetTextItem(menu, menuBar, ID_STE_PREF_ZOOM, wxString::Format(_T("&Zoom text (%d)..."), GetZoom()));

    STE_MM::DoSetTextItem(menu, menuBar, ID_STE_PREF_TABWIDTH, wxString::Format(_T("Set &tab width (%d)..."), GetTabWidth()));
    STE_MM::DoSetTextItem(menu, menuBar, ID_STE_PREF_INDENTWIDTH, wxString::Format(_T("Set &indent width (%d)..."), GetIndent()));
    STE_MM::DoSetTextItem(menu, menuBar, ID_STE_PREF_EOLMODE, _T("&EOL Mode (")+EOLModeStrings[GetEOLMode()].BeforeFirst(wxT(' '))+wxT(")..."));

    if (GetEditorPrefs().Ok())
        GetEditorPrefs().UpdateMenuToolItems(menu, menuBar, toolBar);
}

void StyledTextEditor::OnMenu(wxCommandEvent& event)
{
    if (!HandleMenuEvent(event))
        event.Skip();
}

bool StyledTextEditor::HandleMenuEvent(wxCommandEvent& event)
{
    int win_id = event.GetId();
    
    switch (win_id)
    {
        // File menu items ----------------------------------------------------
        case wxID_NEW    : NewFile(wxEmptyString); return TRUE;
        case wxID_OPEN   : LoadFile(); return TRUE;
        case wxID_SAVE   : SaveFile(FALSE); return TRUE;
        case wxID_SAVEAS : SaveFile(TRUE); return TRUE;

        case ID_STE_PROPERTIES : StyledTextEditorPropertiesDialog(this); return TRUE;

        case wxID_PRINT              : ShowPrintDialog(); return TRUE;
        case wxID_PREVIEW            : ShowPrintPreviewDialog(); return TRUE;
        case wxID_PRINT_SETUP        : ShowPrintSetupDialog(); return TRUE;
        case ID_STE_PRINT_PAGE_SETUP : ShowPrintPageSetupDialog(); return TRUE;
        case ID_STE_PRINT_OPTIONS    : ShowPrintOptionsDialog(); return TRUE;
        // Edit menu items ----------------------------------------------------
        case wxID_CUT       : Cut();   return TRUE;
        case wxID_COPY      : Copy();  return TRUE;
        case wxID_PASTE     : Paste(); return TRUE;
        case wxID_SELECTALL : SelectAll(); return TRUE;

        case wxID_FIND        : ShowFindReplaceDialog(TRUE, TRUE); return TRUE;
        case ID_STE_FIND_NEXT : FindString(GetFindString(), GetCurrentPos(), GetFindFlags()); return TRUE;
        case ID_STE_FIND_DOWN :
        {
            int flags = GetFindFlags();
            flags = event.IsChecked() ? flags|wxFR_DOWN : flags&(~wxFR_DOWN);
            SetFindFlags(flags, TRUE);
            return TRUE;
        }
        case ID_STE_REPLACE   : ShowFindReplaceDialog(TRUE, FALSE); return TRUE;

        case ID_STE_GOTO_LINE : ShowGotoLineDialog(); return TRUE;
        // Tools menu items ---------------------------------------------------
        case ID_STE_UPPERCASE   : CmdKeyExecute(wxSTC_CMD_UPPERCASE); return TRUE;
        case ID_STE_LOWERCASE   : CmdKeyExecute(wxSTC_CMD_LOWERCASE); return TRUE;
        case ID_STE_LINES_JOIN  :
        case ID_STE_LINES_SPLIT :
        {
            SetTargetStart(GetSelectionStart());
            SetTargetEnd(GetSelectionEnd());
            if (win_id == ID_STE_LINES_JOIN)
                LinesJoin(); 
            else
                LinesSplit(TextWidth(wxSTC_STYLE_DEFAULT, wxString(wxT('W'), GetEdgeColumn())));
            return TRUE;
        }
        case ID_STE_INCREASE_INDENT : SetIndentation(GetIndent()); return TRUE;
        case ID_STE_DECREASE_INDENT : SetIndentation(-GetIndent()); return TRUE;
        case ID_STE_TABS_TO_SPACES  : ConvertTabsToSpaces(TRUE); return TRUE;
        case ID_STE_SPACES_TO_TABS  : ConvertTabsToSpaces(FALSE); return TRUE;
        case ID_STE_CONVERT_EOL     : ShowConvertEOLModeDialog(); return TRUE;
        case ID_STE_TRAILING_WHITESPACE : RemoveTrailingWhitespace(); return TRUE;

        case wxID_REDO : Redo(); return TRUE;
        case wxID_UNDO : Undo(); return TRUE;

        // View menu items ----------------------------------------------------
        case ID_STE_COLLAPSE_FOLDS : ExpandAllFolds(FALSE); return TRUE;
        case ID_STE_EXPAND_FOLDS   : ExpandAllFolds(TRUE); return TRUE;
        case ID_STE_PREF_ZOOM      : ShowSetZoomDialog(); return TRUE;
        // Bookmark menu items ------------------------------------------------
        case ID_STE_BOOKMARK_TOGGLE : 
        {
            if ((MarkerGet(GetCurrentLine()) & (1<<bookmarkMarker)) != 0)
                MarkerDelete(GetCurrentLine(), bookmarkMarker);
            else
                MarkerAdd(GetCurrentLine(), bookmarkMarker);
            return TRUE;
        }
        case ID_STE_BOOKMARK_FIRST :
        {
            int line = MarkerNext(0, 1<<bookmarkMarker);
            if (line != -1)
                GotoLine(line);
            return TRUE;
        }
        case ID_STE_BOOKMARK_PREVIOUS :
        {
            // Note: Scintilla is forgiving about invalid line nums (at least for now)
            int line = MarkerPrevious(GetCurrentLine()-1, 1<<bookmarkMarker);
            if (line != -1)
                GotoLine(line);
            return TRUE;
        }
        case ID_STE_BOOKMARK_NEXT :
        {
            int line = MarkerNext(GetCurrentLine()+1, 1<<bookmarkMarker);
            if (line != -1)
                GotoLine(line);
            return TRUE;
        }
        case ID_STE_BOOKMARK_LAST :
        {
            int line = MarkerPrevious(GetLineCount(), 1<<bookmarkMarker);
            if (line != -1)
                GotoLine(line);
            return TRUE;
        }
        case ID_STE_BOOKMARK_CLEAR :
        {
            MarkerDeleteAll(bookmarkMarker);
            return TRUE;
        }
        // Preference menu items ----------------------------------------------
        case ID_STE_PREFERENCES :
        {
            if (GetEditorPrefs().Ok() || GetEditorStyles().Ok() || GetEditorLangs().Ok())
            {
                StyledTextEditorPrefDialog pref(this, wxID_ANY, GetLanguageId(),
                    GetEditorPrefs(), GetEditorStyles(), GetEditorLangs());
                
                pref.ShowModal();
            }

            return TRUE;
        }
        case ID_STE_PREF_EDGECOLUMN :
        {
            int val = wxGetNumberFromUser(wxT("Column to show long line marker"), 
                                          wxEmptyString, wxT("Set long line marker"),
                                          GetEdgeColumn(),
                                          0, 255, this);
            if (val >= 0)
            {
                if (GetEditorPrefs().Ok())
                    GetEditorPrefs().SetPrefByID(ID_STE_PREF_EDGECOLUMN, val);
                else
                    SetEdgeColumn(val);
            }

            return TRUE;
        }
        case ID_STE_PREF_TABWIDTH :
        {
            int val = wxGetNumberFromUser(wxT("Characters to expand tabs"), 
                                          wxEmptyString, wxT("Set tab width"),
                                          GetTabWidth(),
                                          0, 255, this);
            if (val >= 0)
            {
                if (GetEditorPrefs().Ok())
                    GetEditorPrefs().SetPrefByID(ID_STE_PREF_TABWIDTH, val);
                else
                    SetTabWidth(val);
            }

            return TRUE;
        }
        case ID_STE_PREF_INDENTWIDTH :
        {
            int val = wxGetNumberFromUser(wxT("Characters to indent"), wxT(""), wxT("Set indentation width"),
                                          GetIndent(),
                                          0, 255, this);
            if (val >= 0)
            {
                if (GetEditorPrefs().Ok())
                    GetEditorPrefs().SetPrefByID(ID_STE_PREF_INDENTWIDTH, val);
                else
                    SetIndent(val);
            }

            return TRUE;
        }
        case ID_STE_PREF_EOLMODE :
        {
            int eol_mode = GetEOLMode();
            int val = wxGetSingleChoiceIndex(wxString(wxT("Current EOL : "))+EOLModeStrings[eol_mode],
                                             wxT("Select EOL mode"), 3, EOLModeStrings, this);

            if ((val != -1) && (val != eol_mode))
            {
                if (GetEditorPrefs().Ok())
                    GetEditorPrefs().SetPrefByID(ID_STE_PREF_EOLMODE, val);
                else
                    SetEOLMode(val);
            }
            return TRUE;
        }

        default : break;
    }

    // check if StyledTextEditorPref knows this id
    if ( GetEditorPrefs().Ok() && (win_id >=ID_STE_PREF__FIRST) &&
                                  (win_id <= ID_STE_PREF__LAST))
    {
        GetEditorPrefs().SetPrefByIDBool(win_id, event.IsChecked());
        return TRUE;
    }

    return FALSE;
}

wxMenu *StyledTextEditor::GetPopupMenu() const 
{ 
    return GetSTERefData()->m_popupMenu; 
}

void StyledTextEditor::SetPopupMenu(wxMenu* menu, bool is_static)
{
    if (GetSTERefData()->m_popupMenu && !GetSTERefData()->m_popupMenu_static)
        delete GetSTERefData()->m_popupMenu;

    GetSTERefData()->m_popupMenu = menu;
    GetSTERefData()->m_popupMenu_static = is_static;
}

wxMenu *StyledTextEditor::CreatePopupMenu(const StyledTextEditorMenuOptions& menuOptions, wxMenu *menu)
{
    if (GetOptions().GetMenuManager())
        return GetOptions().GetMenuManager()->CreatePopupMenu(menuOptions, menu);
    
    return NULL;
}

// FIXME - do I really care about HTML?
// This modified code is from wxHatch, Copyright Chris Elliott
wxString StyledTextEditor::RenderAsHTML()
{
    int myStyles[12] =
    {
        0x808080,
        0x007f00,
        0x007f00,
        0x7f7f7f,
        0x007f7f,
        0x00007f,
        0x7f007f,
        0x7f007f,
        0x007f7f,
        0x7f7f7f,
        0x000000,
        0x000000
    };

    const wxString sOO = wxT("00");
    const wxString s8O = wxT("80");
    const wxString sFF = wxT("FF");

    wxString htmlString;
    htmlString << wxT("<HTML><BODY><TT>");

    int iPos, iStyle, iOldStyle, iMax = GetLength();
    wxChar c;

    iOldStyle = -1;

    //force styling, then read document letter by letter
    Colourise(0, -1);
    for (iPos =0; iPos < iMax; iPos++)
    {
        iStyle = GetStyleAt(iPos); // | 31;
        if (iStyle != iOldStyle)
        {
            if  (iPos > 0)
                htmlString << wxT("</FONT>");
            htmlString += wxString::Format(wxT("<FONT COLOR = \"#%X\">"), myStyles[iStyle]);
        }
        c = GetCharAt(iPos);
        //translate <  & \n etc
        switch (c)
        {
            case wxT('\n') :
                htmlString << wxT("\n<BR>");
                break;
            case wxT('<') :
                htmlString << wxT("&lt;");
                break;
            case wxT('&') :
                htmlString << wxT("&amp;");
                break;
            case wxT(' ') :
                htmlString << wxT("&nbsp;");
                break;
            default :
                htmlString << c;
                break;
        }
        iOldStyle = iStyle;
    }

    htmlString << wxT("</FONT></TT></BODY></HTML>");
    return htmlString;
}

void StyledTextEditor::ExpandAllFolds(bool expand)
{
    // Help STC figure where folds are, else you need to scroll to bottom before this works
    Colourise(0, -1);

    int line_n = GetLineCount();
    for (int n=0; n < line_n; n++)
    {
        if (HasBit(GetFoldLevel(n), wxSTC_FOLDLEVELHEADERFLAG))
        {
            if (GetFoldExpanded(n) != expand)
                ToggleFold(n);
        }
    }
}

StyledTextEditorFindReplaceData *StyledTextEditor::GetFindReplaceData()
{ 
    return &s_StyledTextEditor_FindData; 
}

void StyledTextEditor::ShowFindReplaceDialog(bool show, bool find)
{   
    StyledTextEditorFindReplaceDialog *oldDialog = wxDynamicCast(wxWindow::FindWindowByName(StyledTextEditorFindReplaceDialogNameStr), StyledTextEditorFindReplaceDialog);

    if (oldDialog)
    {
        oldDialog->Show(FALSE);
        oldDialog->Destroy();
        oldDialog = NULL;
        wxSafeYield();
    }
    
    if (show)
    {
        wxWindow *parent = NULL;
        int style = STE_FR_NOALLDOCS;
        
        // try to set parent to parents if possible
        if (GetGrandParent() && wxDynamicCast(GetGrandParent(), StyledTextNotebook))
        {
            parent = GetGrandParent();
            style = 0;
        }
        else if (wxDynamicCast(GetParent(), StyledTextSplitter))
            parent = GetParent();
        else
            parent = this;

        style |= wxSTAY_ON_TOP; // it's annoying when it gets hidden
        SetStateSingle(STE_CANFIND, !GetFindString().IsEmpty());
        
        if (!find)
            style |= wxFR_REPLACEDIALOG;

        wxString selectedText = GetSelectedText();
        if (!selectedText.IsEmpty() && (selectedText.Length() < 100u))
            SetFindString(selectedText, TRUE);

        StyledTextEditorFindReplaceDialog *frDialog = NULL;
        
        if (find)
        {
            frDialog = new StyledTextEditorFindReplaceDialog(parent,
                               GetFindReplaceData(), _T("Find dialog"), 
                               style);
        }
        else
        {
            frDialog = new StyledTextEditorFindReplaceDialog(parent,
                               GetFindReplaceData(), _T("Replace dialog"),
                               style);
        }
        
        frDialog->Show(TRUE);
    }
}

void StyledTextEditor::OnFindDialog(wxFindDialogEvent& event)
{
    // deal with this event if not all docs, else grandparent notebook will do it
    if (!HasBit(event.GetFlags(), STE_FR_ALLDOCS))
        HandleFindDialogEvent(event);
    else
        event.Skip(TRUE);
}   

void StyledTextEditor::HandleFindDialogEvent(wxFindDialogEvent& event)
{    
    wxEventType type = event.GetEventType();
    wxString findString = event.GetFindString();
    long flags = event.GetFlags();

    SetStateSingle(STE_CANFIND, !findString.IsEmpty());
    
    SetFindString(findString, TRUE);
    SetFindFlags(flags, TRUE);
    
    int pos = GetCurrentPos();
    if ((type == wxEVT_COMMAND_FIND) && (HasBit(flags, STE_FR_WHOLEDOC)))
        pos = 0;

    if ((type == wxEVT_COMMAND_FIND) || (type == wxEVT_COMMAND_FIND_NEXT))
    {
        pos = FindString(findString, pos, flags, TRUE);
       
//        FIXME - find no more occurances is annoying
//        if (pos < 0)
//            wxMessageBox(_("No more occurances of: \"") + findString + _("\""),
//                         _("Find string"), wxOK | wxICON_EXCLAMATION, this);

        if (pos >= 0)
        {
            //SetFocus(); FIXME
        }
        else
        {
            wxBell();                 // bell ok to signify no more occurances?
            SetStateSingle(STE_CANFIND, FALSE);
        }
    }
    else if (type == wxEVT_COMMAND_FIND_REPLACE)
    {
        if (!GetFindReplaceData()->StringCmp(findString, GetSelectedText(), flags))
        {
            wxBell();
            return;
        }

        pos = GetSelectionStart();
        wxString replaceString = event.GetReplaceString();
        ReplaceSelection(replaceString);
        EnsureCaretVisible();
        SetSelection(pos, pos + replaceString.Length());
        //SetFocus();
    }
    else if (type == wxEVT_COMMAND_FIND_REPLACE_ALL)
    {
        wxString replaceString = event.GetReplaceString();
        if (findString == replaceString)
            return;
        
        wxBusyCursor busy;
        int count = ReplaceAllStrings(findString, replaceString, flags);

        wxString msg = wxString::Format(wxT("Replaced %d occurances of\n'%s' with '%s'."), 
                             count, findString.c_str(), replaceString.c_str());

        wxMessageBox( msg, wxT("Finished replacing"),
                      wxOK|wxICON_INFORMATION, 
                      wxDynamicCast(event.GetEventObject(), wxDialog));
        
        SetStateSingle(STE_CANFIND, FALSE);
    }
    else if (type == wxEVT_COMMAND_FIND_CLOSE)
    {
        if (wxDynamicCast(event.GetEventObject(), wxDialog))
            ((wxDialog*)event.GetEventObject())->Destroy();
    }
}

void StyledTextEditor::SetFindString(const wxString &findString, bool send_evt)
{
    GetFindReplaceData()->SetFindString(findString);
    if (!findString.IsEmpty())
        GetFindReplaceData()->AddFindString(findString);

    if (send_evt && (s_findString != findString))
    {
        SetStateSingle(STE_CANFIND, !findString.IsEmpty());

        s_findString = findString;
        SendEvent(wxEVT_STE_STATE_CHANGED, STE_CANFIND, GetState(), findString);
    }
}
void StyledTextEditor::SetFindFlags(long flags, bool send_evt)
{
    GetFindReplaceData()->SetFlags(flags);

    if (send_evt && (s_findFlags != flags))
    {
        s_findFlags = flags;
        SendEvent(wxEVT_STE_STATE_CHANGED, STE_CANFIND, GetState(), GetFileName());
    }
}

int StyledTextEditor::FindString(const wxString &findString, int start_pos, int flags, bool hilight)
{
    if (findString.IsEmpty())
        return wxNOT_FOUND;

    SetFindString(findString, TRUE);

    int stc_flags = 0;
    if (HasBit(flags, wxFR_MATCHCASE  )) stc_flags |= wxSTC_FIND_MATCHCASE;
    if (HasBit(flags, wxFR_WHOLEWORD  )) stc_flags |= wxSTC_FIND_WHOLEWORD;
    if (HasBit(flags, STE_FR_WORDSTART)) stc_flags |= wxSTC_FIND_WORDSTART;
    if (HasBit(flags, STE_FR_REGEX    )) stc_flags |= wxSTC_FIND_REGEXP;

    SetSearchFlags(stc_flags);

    int textLength = GetTextLength();
    int pos = (start_pos == -1) ? GetCurrentPos() : wxMin(start_pos, textLength);
    
    if (HasBit(flags, wxFR_DOWN))
    {
        SetTargetStart(wxMax(0, pos));
        SetTargetEnd(wxMax(0, textLength));
    }
    else
    {
        if (labs(GetTargetEnd() - GetTargetStart()) == long(findString.Length()))
            pos -= findString.Length() + 1; // doesn't matter if it matches or not, skip it

        SetTargetStart(wxMax(0, pos));
        SetTargetEnd(0); 
    }

    pos = SearchInTarget(findString);

    if (pos >= 0)
    {
        if (hilight)
        {
            EnsureCaretVisible();
            SetSelection(pos, pos + findString.Length());
        }
    }
    else if (HasBit(flags, STE_FR_WRAPAROUND))
    {
        flags &= (~STE_FR_WRAPAROUND);
        if (HasBit(flags, wxFR_DOWN))
            pos = FindString(findString, 0, flags, hilight);
        else
            pos = FindString(findString, textLength, flags, hilight);
    }

    return pos;
}

int StyledTextEditor::ReplaceAllStrings(const wxString &findString, const wxString &replaceString, int flags)
{    
    if (findString.IsEmpty() || (findString == replaceString))
        return 0;
    
    int count = 0;
    flags = ((flags == -1) ? GetFindFlags() : flags);
    int cursor_pos = GetCurrentPos();  // return here when done
   
    if (GetSelectedText() == findString)
    {
        ++count;
        ReplaceSelection(replaceString);
    }

    int pos = FindString(findString, -1, flags|STE_FR_WRAPAROUND, TRUE);

    while (pos != -1)
    {
        ++count;
        ReplaceSelection(replaceString);
        pos = FindString(findString, -1, flags|STE_FR_WRAPAROUND, TRUE);
    }

    // return to starting pos or as close as possible
    GotoPos(wxMin(cursor_pos, GetLength()));
    
    SetStateSingle(STE_CANFIND, findString != GetFindString());
    
    // extra check here since we've modified it, but it might not get an UI event
    if (count > 0)
        UpdateCanDo(TRUE);
    
    return count;
}

wxArrayInt StyledTextEditor::FindAllStrings(const wxString &str, int flags)
{
    // just start at beginning and look forward
    flags = ((flags == -1) ? GetFindFlags() : flags);
    flags = (flags | wxFR_DOWN) & (~STE_FR_WRAPAROUND);
    int pos = FindString(str, 0, flags, TRUE);
    wxArrayInt positions;
    int cur_pos = GetCurrentPos();
    
    while (pos != -1)
    {
        positions.Add(pos);
        pos = FindString(str, -1, flags, TRUE);
    }

    GotoPos(cur_pos);
    return positions;
}

void StyledTextEditor::SetIndicator(int pos, int len, int indic)
{
    StartStyling(pos, wxSTC_INDICS_MASK);
    SetStyling(len, indic);
}

bool StyledTextEditor::IndicateAllStrings(const wxString &str, int flags, int indic)
{
    wxString findString = str.IsEmpty() ? GetFindString() : str;
    flags = ((flags == -1) ? GetFindFlags() : flags);
    
    int cur_pos = GetCurrentPos();
    
    wxArrayInt positions = FindAllStrings(findString, flags);
    int len = findString.Len();
    size_t n, count = positions.GetCount();
    
    for (n=0; n<count; n++)
    {
        SetIndicator(positions[n], len, indic);
    }

    GotoPos(cur_pos);
   
    return count > 0u;
}

bool StyledTextEditor::ClearIndicator(int pos, int indic)
{
    int sty = GetStyleAt(pos);
    
    if (HasBit(sty, indic))
    {
        sty &= (~indic);
        StartStyling(pos, wxSTC_INDICS_MASK);
        SetStyling(1, sty);
        return TRUE;
    }
    else
        return FALSE;
}

int StyledTextEditor::ClearIndication(int pos, int indic)
{
    int len = GetLength();
    int n = pos;
    
    for (n=pos; n>0; n--)
    {
        if (!ClearIndicator(n, indic))
            break;
    }
    
    for (n=pos; n<len; n++)
    {
        if (!ClearIndicator(n, indic))
            break;
    }
    
    return n-1;
}

void StyledTextEditor::ClearAllIndicators(int indic)
{
    int n, len = GetLength();
    for (n=0; n<len; n++)
        ClearIndicator(n, indic);
}

bool StyledTextEditor::ShowGotoLineDialog()
{
    wxString msg = wxString::Format(wxT("Line number : 1...%d"), GetLineCount());
    long line = wxGetNumberFromUser(msg, wxEmptyString, wxT("Goto line"),
                                    GetCurrentLine()+1, 1, GetLineCount(), this);

    if (line > 0)
    {
        GotoLine(line-1);
        return TRUE;
    }
    return FALSE;
}

bool StyledTextEditor::ShowPrintDialog()
{
    wxPrintData *printData = StyledTextEditorPrintout::GetPrintData(TRUE);

    wxPrintDialogData printDialogData( *printData );
    wxPrinter printer(&printDialogData);
    StyledTextEditorPrintout printout(this);

    if (!printer.Print(this, &printout, TRUE))
    {
        if (wxPrinter::GetLastError() == wxPRINTER_ERROR)
        {
            wxMessageBox( _("There was a problem with printing.\n"
                            "Perhaps your current printer is not correctly setup?"),
                          _("Previewing"), wxOK|wxICON_ERROR, this);
            return FALSE;
        }
    }

    *printData = printer.GetPrintDialogData().GetPrintData();
    return TRUE;
}

bool StyledTextEditor::ShowPrintPreviewDialog()
{
    wxPrintData *printData = StyledTextEditorPrintout::GetPrintData(TRUE);

    wxPrintDialogData printDialogData( *printData );
    wxPrintPreview *preview = new wxPrintPreview(new StyledTextEditorPrintout(this),
                                                 new StyledTextEditorPrintout(this),
                                                 &printDialogData);
    if (!preview->Ok())
    {
        delete preview;
        wxMessageBox( _("There was a problem with previewing.\n"
                        "Perhaps your current printer is not correctly setup?"),
                      _("Previewing"), wxOK|wxICON_ERROR, this);
        return FALSE;
    }

#if wxMINOR_VERSION > 4 
    wxPreviewFrame *frame = new wxPreviewFrame(preview, this, _("Print Preview"));
#else
    // The wxPreviewFrame wants a wxFrame as a parent in 2.4.x
    wxFrame *previewParent = NULL;
    wxWindow *parent = GetParent();
    
    while (parent)
    {
        if (wxDynamicCast(parent, wxFrame) != NULL)
        {
            previewParent = wxDynamicCast(parent, wxFrame);
            break;
        }
        
        parent = parent->GetParent();
    }    

    wxPreviewFrame *frame = new wxPreviewFrame(preview, previewParent, _("Print Preview"));
#endif

    wxRect rect = wxGetClientDisplayRect();
    rect.Intersect(wxRect(rect.x, rect.y, 600, 700));
    rect.Deflate(20,20);
    frame->SetSize(rect);

    frame->Centre(wxBOTH);
    frame->Initialize();
    frame->Show(TRUE);
    return TRUE;
}

bool StyledTextEditor::ShowPrintSetupDialog()
{
    wxPrintData *printData = StyledTextEditorPrintout::GetPrintData(TRUE);

    // Nah, these are separate things
    //if (GetEditorPrefs().Ok())
    //    printData->SetColour(GetEditorPrefs().GetPref(STE_PREF_PRINTCOLOURMODE) != wxSTC_PRINT_BLACKONWHITE);

    wxPrintDialogData printDialogData(*printData);
    wxPrintDialog printerDialog(this, &printDialogData);

    printerDialog.GetPrintDialogData().SetSetupDialog(TRUE);
    int ret = printerDialog.ShowModal();

    if (ret != wxID_CANCEL)
    {
        *printData = printerDialog.GetPrintDialogData().GetPrintData();
    }

    return ret != wxID_CANCEL;
}

bool StyledTextEditor::ShowPrintPageSetupDialog()
{
    wxPageSetupData *pageSetupData = StyledTextEditorPrintout::GetPageSetupData(TRUE);
    wxPrintData *printData = StyledTextEditorPrintout::GetPrintData(TRUE);
    *pageSetupData = *printData;

    wxPageSetupDialog pageSetupDialog(this, pageSetupData);
    int ret = pageSetupDialog.ShowModal();

    if (ret != wxID_CANCEL)
    {
        *printData = pageSetupDialog.GetPageSetupData().GetPrintData();
        *pageSetupData = pageSetupDialog.GetPageSetupData();
    }
    return ret != wxID_CANCEL;
}

bool StyledTextEditor::ShowPrintOptionsDialog()
{
    StyledTextEditorPrintOptionsDialog dialog(this);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        if (GetEditorPrefs().Ok())
        {
            GetEditorPrefs().SetPrefByID(ID_STE_PREF_PRINTCOLOURMODE, dialog.GetPrintColourMode(), FALSE);
            GetEditorPrefs().SetPrefByID(ID_STE_PREF_PRINTMAGNIFICATION, dialog.GetPrintMagnification(), FALSE);
            GetEditorPrefs().SetPrefByIDBool(ID_STE_PREF_PRINTWRAPMODE, dialog.GetPrintWrapMode(), TRUE);
        }
        else
        {
            SetPrintColourMode(dialog.GetPrintColourMode());
            SetPrintMagnification(dialog.GetPrintMagnification());
            SetPrintWrapMode(dialog.GetPrintWrapMode());
        }
        
        return TRUE;
    }
    
    return FALSE;
}

const StyledTextEditorOptions& StyledTextEditor::GetOptions() const
{ 
    return GetSTERefData()->m_options; 
}
StyledTextEditorOptions& StyledTextEditor::GetOptions() 
{ 
    return GetSTERefData()->m_options; 
}
void StyledTextEditor::SetOptions(const StyledTextEditorOptions& options)
{ 
    GetSTERefData()->m_options = options; 
}

void StyledTextEditor::LoadConfig(wxConfigBase &config, const wxString& configRoot)
{
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().LoadConfig(config, configRoot);
    if (GetEditorStyles().Ok())
        GetEditorStyles().LoadConfig(config, configRoot);
    if (GetEditorLangs().Ok())
        GetEditorLangs().LoadConfig(config, configRoot);
}
void StyledTextEditor::SaveConfig(wxConfigBase &config, const wxString& configRoot) const
{
    if (GetEditorPrefs().Ok())
        GetEditorPrefs().SaveConfig(config, configRoot);
    if (GetEditorStyles().Ok())
        GetEditorStyles().SaveConfig(config, configRoot);
    if (GetEditorLangs().Ok())
        GetEditorLangs().SaveConfig(config, configRoot);

    if (GetEditorPrefs().Ok() || GetEditorStyles().Ok() || GetEditorLangs().Ok())
        config.Flush(TRUE); // what is current only?
}

bool StyledTextEditor::SetLanguage(int lang)
{
    GetSTERefData()->m_languageId = lang;

    if (GetLanguageId() < 0)
        GetSTERefData()->m_languageId = 0; // set to our wxSTC_LEX_NULL

    int n, editRefCount = GetSTERefData()->GetEditorCount();
    
    if (GetEditorLangs().Ok())
    {
        for (n=0; n<editRefCount; n++)
            GetEditorLangs().UpdateEditor(GetSTERefData()->GetEditor(n));
    }
    if (GetEditorStyles().Ok())
    {
        for (n=0; n<editRefCount; n++)
            GetEditorStyles().UpdateEditor(GetSTERefData()->GetEditor(n));
    }
    if (GetEditorPrefs().Ok())
    {
        for (n=0; n<editRefCount; n++)
            GetEditorPrefs().UpdateEditor(GetSTERefData()->GetEditor(n));
    }

    Colourise(0, -1);
    return TRUE;
}

bool StyledTextEditor::SetLanguage(const wxString &filePath)
{
    int lang = -1;
    
    // use current langs or default if none
    if (GetEditorLangs().Ok())
        lang = GetEditorLangs().FindLanguageByFilename(filePath);
    else 
        lang = StyledTextEditorLangs(TRUE).FindLanguageByFilename(filePath);

    if (lang != -1)
        return SetLanguage(lang);
    
    return FALSE;    
}

int StyledTextEditor::GetLanguageId() const
{
    return GetSTERefData()->m_languageId;
}

const StyledTextEditorPrefs& StyledTextEditor::GetEditorPrefs() const
{
    return GetSTERefData()->m_stePrefs;
}
StyledTextEditorPrefs& StyledTextEditor::GetEditorPrefs()
{
    return GetSTERefData()->m_stePrefs;
}
StyledTextEditorPrefs& StyledTextEditor::GetGlobalEditorPrefs() 
{ 
    return s_StyledTextEditorPrefs; 
}
void StyledTextEditor::RegisterPrefs(const StyledTextEditorPrefs& prefs)
{
    if (GetEditorPrefs().Ok())
    {
        GetEditorPrefs().RemoveEditor(this);
        GetEditorPrefs().Destroy();
    }
    if (!prefs.Ok())
        return;

    GetEditorPrefs().Create(prefs);
    GetEditorPrefs().RegisterEditor(this);
}

const StyledTextEditorStyles& StyledTextEditor::GetEditorStyles() const
{
    return GetSTERefData()->m_steStyles;
}
StyledTextEditorStyles& StyledTextEditor::GetEditorStyles()
{
    return GetSTERefData()->m_steStyles;
}
StyledTextEditorStyles& StyledTextEditor::GetGlobalEditorStyles() 
{ 
    return s_StyledTextEditorStyles; 
}
void StyledTextEditor::RegisterStyles(const StyledTextEditorStyles& styles)
{
    if (GetEditorStyles().Ok())
    {
        GetEditorStyles().RemoveEditor(this);
        GetEditorStyles().Destroy();
    }
    if (!styles.Ok())
        return;

    GetEditorStyles().Create(styles);
    GetEditorStyles().RegisterEditor(this);
}

const StyledTextEditorLangs& StyledTextEditor::GetEditorLangs() const
{
    return GetSTERefData()->m_steLangs;
}
StyledTextEditorLangs& StyledTextEditor::GetEditorLangs()
{
    return GetSTERefData()->m_steLangs;
}
StyledTextEditorLangs& StyledTextEditor::GetGlobalEditorLangs() 
{ 
    return s_StyledTextEditorLangs; 
}
void StyledTextEditor::RegisterLangs(const StyledTextEditorLangs& langs)
{
    if (GetEditorLangs().Ok())
    {
        GetEditorLangs().RemoveEditor(this);
        GetEditorLangs().Destroy();
    }
    if (!langs.Ok())
        return;

    GetEditorLangs().Create(langs);
    GetEditorLangs().RegisterEditor(this);
}

bool StyledTextEditor::SendEvent(wxEventType eventType, int evt_int, long extra_long,
                                 const wxString &evtStr )
{
    STE_INITRETURNVAL(FALSE)

    //wxPrintf(wxT("Send event %d, %d %ld '%s'\n"), long(eventType), evt_int, extra_long, evtStr.c_str());
    
    if ((eventType == wxEVT_STE_STATE_CHANGED) ||
        (eventType == wxEVT_STE_SET_FOCUS) )
    {
        StyledTextEditorEvent event(GetId(), eventType, this, 
                                    evt_int, extra_long, evtStr);
        return GetEventHandler()->ProcessEvent(event);
    }

    wxCommandEvent event(eventType, GetId());
    event.SetInt(evt_int);
    event.SetExtraLong(extra_long);
    event.SetString(evtStr);
    event.SetEventObject(this);
    return GetEventHandler()->ProcessEvent(event);
}

//-----------------------------------------------------------------------------
// StyledTextSplitter
//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC_CLASS(StyledTextSplitter, wxSplitterWindow)

BEGIN_EVENT_TABLE(StyledTextSplitter, wxSplitterWindow)
    EVT_RIGHT_UP      ( StyledTextSplitter::OnRightUp )
    EVT_MENU          ( ID_STS_UNSPLIT,     StyledTextSplitter::OnMenu )
    EVT_MENU          ( ID_STS_SPLIT_HORIZ, StyledTextSplitter::OnMenu )
    EVT_MENU          ( ID_STS_SPLIT_VERT,  StyledTextSplitter::OnMenu )
    EVT_STE_SET_FOCUS ( wxID_ANY,           StyledTextSplitter::OnSTEFocus )

    EVT_FIND             (wxID_ANY, StyledTextSplitter::OnFindDialog)
    EVT_FIND_NEXT        (wxID_ANY, StyledTextSplitter::OnFindDialog)
    EVT_FIND_REPLACE     (wxID_ANY, StyledTextSplitter::OnFindDialog)
    EVT_FIND_REPLACE_ALL (wxID_ANY, StyledTextSplitter::OnFindDialog)
    EVT_FIND_CLOSE       (wxID_ANY, StyledTextSplitter::OnFindDialog)
END_EVENT_TABLE()

void StyledTextSplitter::Init()
{
    m_is_resplitting = FALSE;
    m_focus_one = TRUE;
    m_editorOne = NULL;
    m_editorTwo = NULL;
    m_popupMenu = NULL;
    m_popupMenu_static = FALSE;
}

bool StyledTextSplitter::Create( wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style, 
                                 const StyledTextEditorOptions& options, 
                                 const wxString& name)
{
    m_options = options;

    if (!wxSplitterWindow::Create(parent, id, pos, size, style, name))
        return FALSE;

    if (!options.HasSplitterOption(STS_NO_EDITOR))
        Initialize(CreateEditor());
    if (options.HasSplitterOption(STS_MENU_SPLITVIEW))
        SetPopupMenu(CreatePopupMenu(), FALSE);
    
    wxCommandEvent event(wxEVT_STS_CREATED, GetId());
    event.SetEventObject(this);
    GetParent()->GetEventHandler()->ProcessEvent(event);
    return TRUE;
}

StyledTextSplitter::~StyledTextSplitter() 
{
    SetPopupMenu(NULL, FALSE);
}

bool StyledTextSplitter::Destroy()
{
    ShutDown();
    return wxSplitterWindow::Destroy();
}
void StyledTextSplitter::ShutDown()
{
    if (m_editorOne) m_editorOne->ShutDown();
    if (m_editorTwo) m_editorTwo->ShutDown();
}

StyledTextEditor *StyledTextSplitter::CreateEditor(wxWindowID id)
{
    wxCommandEvent event(wxEVT_STS_CREATE_EDITOR, GetId());
    event.SetEventObject(this);
    event.SetInt((int)id);
    GetEventHandler()->ProcessEvent(event);

    StyledTextEditor *newEditor = NULL;

    if (wxDynamicCast(event.GetEventObject(), StyledTextEditor) != NULL)
    {
        newEditor = wxDynamicCast(event.GetEventObject(), StyledTextEditor);
        if (newEditor->GetParent() != this)
        {
            delete newEditor;
            wxFAIL_MSG(wxT("Invalid parent of editor in splitter"));
            return NULL;
        }
    }
    else
    {
        // Create a dummy editor if making editor 2, refing it fills it out
        StyledTextEditorOptions opts;
        if (!m_editorOne)
            opts = GetOptions();
        
        newEditor = new StyledTextEditor(this, id, wxDefaultPosition,
                                         wxDefaultSize, 0, opts);
    }

    return newEditor;
}

StyledTextEditor *StyledTextSplitter::GetEditor()
{
    if (!m_focus_one && m_editorTwo)
        return m_editorTwo;

    return m_editorOne;
}

void StyledTextSplitter::Initialize(StyledTextEditor* editor)
{
    wxCHECK_RET(editor && (editor->GetParent() == this), wxT("Invalid editor"))
    
    // get rid of other editor
    if (m_editorTwo)
        Unsplit();

    if (m_editorOne)
        m_editorOne->Destroy();
    
    m_editorOne = editor;
    wxSplitterWindow::Initialize(m_editorOne);
}

void StyledTextSplitter::OnRightUp(wxMouseEvent &event)
{
    if (GetPopupMenu())
    {
        UpdateMenuItems(GetPopupMenu());
        PopupMenu(GetPopupMenu(), event.GetPosition());
    }
}

bool StyledTextSplitter::DoSplit(wxSplitMode mode, int sashPosition)
{
    wxCHECK_MSG(m_editorOne, FALSE, wxT("Splitter has no children"));
    
    if (IsSplit())
    {
        m_is_resplitting = TRUE;
        Unsplit();
        m_is_resplitting = FALSE;
        m_editorTwo->Show(TRUE);
    }

    if (!m_editorTwo)
    {
        m_editorTwo = CreateEditor();
        wxCHECK_MSG(m_editorTwo, FALSE, wxT("Invalid editor in StyledTextSplitter::DoSplit"));

        if (m_editorTwo->GetParent() != this)
        {
            wxFAIL_MSG(wxT("Incorrect parent window for StyledTextEditor, should be StyledTextSplitter"));
            delete m_editorTwo;
            m_editorTwo = NULL;
            return FALSE;
        }

        m_editorTwo->RefEditor(GetEditor1());
        // This is weird, it moves the scrollbar over even if cursor at col 0?
        //m_editorTwo->GotoPos(GetEditor1()->GetCurrentPos());
        //m_editorTwo->EnsureCaretVisible();
    }

    bool ret = wxSplitterWindow::DoSplit(mode, m_editorOne, m_editorTwo, sashPosition);
    UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
    UpdateItems(m_editorOne->GetPopupMenu(), NULL, NULL);

    return ret;
}

void StyledTextSplitter::OnUnsplit( wxWindow *removed )
{
    wxSplitterWindow::OnUnsplit(removed);

    if (m_is_resplitting)
        return;

    if (removed == m_editorOne)
    {
        m_editorOne->Destroy();
        m_editorOne = m_editorTwo;
        m_editorTwo = NULL;
    }
    else
    {
        m_editorTwo->Destroy();
        m_editorTwo = NULL;
        m_focus_one = TRUE;
    }

    UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
}

wxMenu* StyledTextSplitter::CreatePopupMenu()
{
    wxMenu *menu = StyledTextEditorMenuManager().CreateSplitterPopupMenu(STE_MENU_WINDOW_SPLIT);
    
    if (menu)
        UpdateMenuItems(menu);
    
    return menu;
}

void StyledTextSplitter::SetPopupMenu(wxMenu *menu, bool is_static)
{
    if (m_popupMenu && !m_popupMenu_static)
        delete m_popupMenu;
    
    m_popupMenu = menu;
    m_popupMenu_static = is_static;
}

void StyledTextSplitter::UpdateMenuItems(wxMenu *menu_)
{
    wxMenu *menu = menu_ != NULL ? menu_ : GetPopupMenu();
    if (!menu) return;

    UpdateItems(menu, NULL, NULL);
}

void StyledTextSplitter::UpdateMenuBarItems(wxMenuBar *menuBar_)
{
    wxMenuBar *menuBar = menuBar_ != NULL ? menuBar_ : GetMenuBar();
    if (!menuBar) return;

    UpdateItems(NULL, menuBar, NULL);
}

void StyledTextSplitter::UpdateToolBarTools(wxToolBar *WXUNUSED(toolBar_))
{
    //wxToolBar *toolBar = toolBar_ ? toolBar_ : GetToolBar();
    //if (!toolBar) return;
}
void StyledTextSplitter::UpdateItems(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar)
{
    if (!menu && !menuBar && !toolBar) return;
        
    if (!m_editorOne)
    {
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_UNSPLIT, FALSE);
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_SPLIT_HORIZ, FALSE);
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_SPLIT_VERT, FALSE);
    }
    else
    {
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_UNSPLIT, TRUE);
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_SPLIT_HORIZ, TRUE);
        STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STS_SPLIT_VERT, TRUE);
        
        int menu_id = !IsSplit() ? ID_STS_UNSPLIT : ((GetSplitMode() == wxSPLIT_VERTICAL) ? ID_STS_SPLIT_VERT : ID_STS_SPLIT_HORIZ);
        STE_MM::DoCheckItem(menu, menuBar, toolBar, menu_id, TRUE);
    }
}

void StyledTextSplitter::OnMenu(wxCommandEvent &event)
{
    if (!HandleMenuEvent(event))
        event.Skip();
}
bool StyledTextSplitter::HandleMenuEvent(wxCommandEvent &event)
{
    switch (event.GetId())
    {
        case ID_STS_UNSPLIT     : Unsplit();            return TRUE;
        case ID_STS_SPLIT_HORIZ : SplitHorizontally(0); return TRUE;
        case ID_STS_SPLIT_VERT  : SplitVertically(0);   return TRUE;
        default : break;
    }

    return FALSE;
}

void StyledTextSplitter::OnSTEFocus(StyledTextEditorEvent &event)
{
    // Track the last focused window
    m_focus_one = (event.GetEditor() == m_editorOne) || (m_editorTwo == NULL);
    event.Skip();
}

void StyledTextSplitter::OnFindDialog(wxFindDialogEvent &event)
{
    if (GetEditor())
        GetEditor()->OnFindDialog(event);
    else
        event.Skip();
}

//-----------------------------------------------------------------------------
// StyledTextNotebook
//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC_CLASS(StyledTextNotebook, wxNotebook)

BEGIN_EVENT_TABLE(StyledTextNotebook, wxNotebook)
    EVT_RIGHT_UP               (StyledTextNotebook::OnRightUp)
    EVT_MENU                   (wxID_ANY, StyledTextNotebook::OnMenu)
    EVT_STE_STATE_CHANGED      (wxID_ANY, StyledTextNotebook::OnSTEState)
    EVT_NOTEBOOK_PAGE_CHANGED  (wxID_ANY, StyledTextNotebook::OnPageChanged)

    EVT_FIND                   (wxID_ANY, StyledTextNotebook::OnFindDialog)
    EVT_FIND_NEXT              (wxID_ANY, StyledTextNotebook::OnFindDialog)
    EVT_FIND_REPLACE           (wxID_ANY, StyledTextNotebook::OnFindDialog)
    EVT_FIND_REPLACE_ALL       (wxID_ANY, StyledTextNotebook::OnFindDialog)
    EVT_FIND_CLOSE             (wxID_ANY, StyledTextNotebook::OnFindDialog)    
END_EVENT_TABLE()

void StyledTextNotebook::Init() 
{
    m_popupMenu = NULL;
    m_popupMenu_static = FALSE;
    m_page_count = 0;
    m_selection = -1;
}

bool StyledTextNotebook::Create( wxWindow *parent, wxWindowID id,
                                 const wxPoint& pos, const wxSize& size,
                                 long style, 
                                 const StyledTextEditorOptions& options, 
                                 const wxString& name)
{
    m_options = options;
    
    if (!wxNotebook::Create(parent, id, pos, size, style, name))
        return FALSE;

    if (GetOptions().HasNotebookOption(STN_MENU_NOTEBOOK))
        SetPopupMenu(CreatePopupMenu(), FALSE);
    
    wxCommandEvent event(wxEVT_STN_CREATED, GetId());
    event.SetEventObject(this);
    GetParent()->GetEventHandler()->ProcessEvent(event);
    return TRUE;    
}

StyledTextNotebook::~StyledTextNotebook() 
{
    SetPopupMenu(NULL, FALSE);
}

bool StyledTextNotebook::Destroy()
{
    ShutDown();
    return wxNotebook::Destroy();
}
void StyledTextNotebook::ShutDown()
{
    size_t n, count = GetPageCount();
    for (n=0; n<count; n++)
    {
        StyledTextSplitter *splitter = GetSplitter(n);
        if (splitter) splitter->ShutDown();
    }
}

wxString StyledTextNotebook::FileNameToTabName(const wxString& fileName) const
{
    wxString name = wxFILE_SEP_PATH+fileName;
    return name.AfterLast(wxFILE_SEP_PATH);
}

void StyledTextNotebook::OnPageChanged(wxNotebookEvent &event)
{
    event.Skip();

    int sel = event.GetSelection();

    // make sure the cursor is shown by setting the STC focus
    if ((sel >= 0) && GetEditor(sel))
    {
        GetEditor(sel)->SetSTCFocus(TRUE);
        GetEditor(sel)->SetFocus();
    }
    
    UpdatePageState();
}

StyledTextEditor *StyledTextNotebook::GetEditor( int page )
{
    StyledTextSplitter *splitter = GetSplitter(page);
    
    if (splitter)
        return splitter->GetEditor();
    
    return NULL;
}

StyledTextSplitter *StyledTextNotebook::GetSplitter( int page )
{
    if (GetPageCount() == 0)
        return (StyledTextSplitter*)NULL;

    if (page < 0)
        page = GetSelection();
    if (page < 0)
    {
        SetSelection(0);
        page = GetSelection();
    }
    if (page < 0)
        return NULL;

    return wxDynamicCast(GetPage(page), StyledTextSplitter);
}

int StyledTextNotebook::FindEditorPage(StyledTextEditor *editor)
{
    int sel = GetSelection();
    
    if ((sel >= 0) && GetSplitter(sel) &&
        ((GetSplitter(sel)->GetEditor1() == editor) ||
         (GetSplitter(sel)->GetEditor2() == editor)) )
    {
        return sel;
    }
    else
    {
        int n_pages = GetPageCount();
        for (int n=0; n<n_pages; n++)
        {
            if (n == sel) continue;
            
            if (GetSplitter(n) &&
                ((GetSplitter(n)->GetEditor1() == editor) ||
                 (GetSplitter(n)->GetEditor2() == editor)) )
            {
                return n;
            }
        }
    }

    return wxNOT_FOUND;
}

int StyledTextNotebook::FindEditorPageById(wxWindowID win_id)
{
    wxWindow *win = FindWindowById(win_id, this);
    if (win && wxDynamicCast(win, StyledTextEditor))
        return FindEditorPage((StyledTextEditor*)win);
    
    return wxNOT_FOUND;
}

StyledTextSplitter *StyledTextNotebook::CreateSplitter(wxWindowID id)
{
    StyledTextSplitter *newSplitter = NULL;

    // Let someone create an editor
    wxCommandEvent event(wxEVT_STN_CREATE_SPLITTER, GetId());
    event.SetEventObject(this);
    event.SetInt((int)id);
    GetEventHandler()->ProcessEvent(event);

    // did anyone get the event and set their own splitter window
    if ((event.GetEventObject() != NULL) &&
        (wxDynamicCast(event.GetEventObject(), StyledTextSplitter) != NULL))
    {
        newSplitter = wxDynamicCast(event.GetEventObject(), StyledTextSplitter);
        if (newSplitter->GetParent() != this)
        {
            wxFAIL_MSG(wxT("Incorrect parent for StyledTextSplitter, should be StyledTextNotebook"));
            delete newSplitter;
        }
    }
    else
    {
        newSplitter = new StyledTextSplitter(this, id, wxDefaultPosition,
                                             wxDefaultSize, wxSP_3D, m_options);
    }

    return newSplitter;
}

StyledTextSplitter* StyledTextNotebook::InsertSplitter(int nPage, wxWindowID win_id, 
                                            const wxString& title, bool bSelect)
{
    if (GetPageCount() >= STN_MAX_NOTEBOOK_PAGES - 1)
    {
        wxMessageBox(wxT("Maximum number of notebook pages exceeded,\nplease close one first."),
                     wxT("Too many pages opened"), wxOK|wxICON_ERROR, this);
        
        return NULL;
    }
    
    StyledTextSplitter *splitter = CreateSplitter(win_id);
    wxCHECK_MSG(splitter, NULL, wxT("Invalid splitter"));
    splitter->GetEditor()->SetFileName(title);
    if (InsertSplitter(nPage, splitter, bSelect))
        return splitter;
    else
        delete splitter;
    
    return NULL;
}

bool StyledTextNotebook::InsertSplitter(int nPage, StyledTextSplitter* splitter,
                                        bool bSelect)
{
    wxCHECK_MSG(splitter && (splitter->GetParent() == this), FALSE,
                wxT("Invalid StyledTextSplitter or parent"));
    
    if (GetPageCount() >= STN_MAX_NOTEBOOK_PAGES - 1)
    {
        wxMessageBox(wxT("Maximum number of notebook pages exceeded,\nplease close one first."),
                     wxT("Too many pages opened"), wxOK|wxICON_ERROR, this);
        
        delete splitter;
        return FALSE;
    }
    
    wxString title = FileNameToTabName(splitter->GetEditor()->GetFileName());
    size_t n_pages = GetPageCount();
   
    if (nPage < 0)
    {
        // presort the insert page to reduce flicker
        if ((n_pages > 0) && GetOptions().HasNotebookOption(STN_ALPHABETICAL_TABS))
        {
            wxArrayString names;
            names.Add(title+wxT("=0"));

            for (size_t n=0; n<n_pages; n++)
            {
                wxString name(GetPageText(n));
                if ((name.Length() > 0) && (name[0u] == wxT('*')))
                    name = name.Mid(1);
                names.Add(name+wxT("=0"));
            }

            names.Sort(STN_SortNameCompareFunction);
            nPage = names.Index(title+wxT("=0"));
        }
        else
            nPage = n_pages;
    }
    
    wxString modified = splitter->GetEditor() && splitter->GetEditor()->IsModified() ? wxT("*") : wxT("");
    if (n_pages < 1)
        bSelect = TRUE;
    if (nPage < int(n_pages))
        return InsertPage(nPage, splitter, modified+title, bSelect);
    
    bool ret = AddPage(splitter, modified+title, bSelect);
    UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
    return ret;
}

void StyledTextNotebook::SortTabs(int style)
{
    if ((int)GetPageCount() < 2)
        return;
    
    if (HasBit(style, STN_ALPHABETICAL_TABS))
    {
        int sel = GetSelection();
        int new_sel = sel;
        int page_count = GetPageCount();
        int n;

        if (page_count < 2)
            return;

        wxString curPageName;
        wxArrayString names;

        for (n=0; n<page_count; n++)
        {
            wxString name(GetPageText(n));
            if ((name.Length() > 0) && (name[0u] == wxT('*')))
                name = name.Mid(1);
            
            names.Add(name + wxString::Format(wxT("=%d"), n));
        }

        names.Sort(STN_SortNameCompareFunction);

        for (n=0; n<page_count; n++)
        {
            long old_page = 0;
            names[n].AfterLast(wxT('=')).ToLong(&old_page);

            if (old_page != long(n))
            {
                wxWindow *oldWin = GetPage(old_page);
                wxString oldName = GetPageText(old_page);

                if (oldWin && RemovePage(old_page))
                {
                    if (old_page == sel)
                        new_sel = n;
                    
                    if (n < page_count - 1)
                        InsertPage(n+1, oldWin, oldName, old_page == sel);
                    else
                        AddPage(oldWin, oldName, old_page == sel);
                }
            }
        }
        
        SetSelection(new_sel); // force selection for GTK
    }
}

bool StyledTextNotebook::ClosePage(int n, bool query_save_if_modified)
{
    wxCHECK_MSG((n >= 0) && (n < (int)GetPageCount()), FALSE, wxT("Invalid page"));
    StyledTextEditor *editor = GetEditor(n);
    
    if (!editor)
        return FALSE;

    int ret = wxID_NO;
    int sel = GetSelection();
    
    if (query_save_if_modified)
        ret = editor->QuerySaveIfModified(TRUE);

    if (ret != wxCANCEL)
        ret = int(DeletePage(n));

    if ((GetPageCount() == 0) && !GetOptions().HasNotebookOption(STN_ALLOW_NO_PAGES))
        InsertSplitter(-1, wxID_ANY, GetOptions().GetDefaultFileName(), TRUE);
    
    UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
    
    // Force selection for GTK, else if try to close the "current page" without
    //  first clicking in it you delete some other page
    int page_count = GetPageCount();
    if ((sel >= page_count) && (page_count > 0))
        SetSelection(wxMax(0, wxMin(sel, page_count-1)));

    return ret != 0;
}

bool StyledTextNotebook::CloseAllPages(bool query_save_if_modified)
{
    if (query_save_if_modified && !QuerySaveIfModified())
        return FALSE;

    DeleteAllPages();
    
    if ((GetPageCount() == 0) && !GetOptions().HasNotebookOption(STN_ALLOW_NO_PAGES))
        InsertSplitter(-1, wxID_ANY, GetOptions().GetDefaultFileName(), TRUE);
    
    UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
    return TRUE;
}

bool StyledTextNotebook::QuerySaveIfModified()
{
    int n_pages = GetPageCount();
    
    for (int n=0; n<n_pages; n++)
    {
        StyledTextEditor *editor = GetEditor(n);
        if (editor)
        {
            if (editor->QuerySaveIfModified(TRUE) == wxCANCEL)
                return FALSE;
        }
    }
    
    return TRUE;
}

bool StyledTextNotebook::CanSaveAll()
{
    int n_pages = GetPageCount();
    StyledTextEditor *editor = NULL;

    for (int n=0; n<n_pages; n++)
    {
        editor = GetEditor(n);
        
        if (editor && editor->CanSave())
            return TRUE;
    }
        
    return FALSE;
}

void StyledTextNotebook::OnRightUp(wxMouseEvent &event)
{
    if (m_popupMenu)
    {
        UpdateMenuItems(m_popupMenu);
        PopupMenu(m_popupMenu, event.GetPosition());
    }
    else
        event.Skip();
}

void StyledTextNotebook::OnMenu(wxCommandEvent &event)
{
    if (!HandleMenuEvent(event))
        event.Skip();
}

bool StyledTextNotebook::HandleMenuEvent(wxCommandEvent &event)
{
    int n_page = GetPageCount();
    int win_id = event.GetId();

    if (win_id == ID_STN_NEW_PAGE)
    {
        wxString title = wxGetTextFromUser(wxT("New file name"), wxT("New file"),
                                        GetOptions().GetDefaultFileName(), this);
        if (!title.IsEmpty())
        {
            StyledTextSplitter *splitter = CreateSplitter(wxID_ANY);
            wxCHECK_MSG(splitter, TRUE, wxT("Invalid splitter"));
            splitter->GetEditor()->SetFileName(title);
            InsertSplitter(-1, splitter, TRUE);
        }
        
        return TRUE;
    }
    else if (win_id == ID_STN_OPEN_PAGE)
    {
        LoadFiles();
        return TRUE;
    }
    else if (win_id == ID_STN_SAVE_ALL)
    {
        SaveAllFiles();
        return TRUE;
    }
    else if ((win_id >= ID_STN_GOTO_PAGE_START) && (win_id < ID_STN_GOTO_PAGE_START+n_page))
    {
        SetSelection(win_id - ID_STN_GOTO_PAGE_START);
        return TRUE;
    }
    else if (win_id == ID_STN_CLOSE_PAGE)
    {
        if ((GetSelection() != -1) && GetEditor(GetSelection()))
            ClosePage(GetSelection(), TRUE);

        return TRUE;
    }
    else if (win_id == ID_STN_CLOSE_ALL)
    {
        int ret = wxMessageBox(wxT("Close all pages?"), wxT("Confim closing"), 
                               wxICON_QUESTION|wxOK|wxCANCEL, this);
        if (ret == wxOK)
            CloseAllPages(TRUE);
        
        return TRUE;
    }
    else if ((win_id >= ID_STN_CLOSE_PAGE_START) && (win_id < ID_STN_CLOSE_PAGE_START+n_page))
    {
        ClosePage(win_id - ID_STN_CLOSE_PAGE_START);
        return TRUE;
    }

    return FALSE;
}

void StyledTextNotebook::OnSTEState(StyledTextEditorEvent &event)
{
    event.Skip(TRUE);
    StyledTextEditor *editor = event.GetEditor();

    if ( event.HasStateChange(STE_FILENAME | STE_MODIFIED) )
    {
        if (GetOptions().HasNotebookOption(STN_UPDATE_TITLES))
        {
            wxString modified = editor->GetModify() ? wxT("*") : wxT("");

            int page = FindEditorPage(editor);
            if (page < 0) // oops - not in notebook (or at least yet)
                return;

            SetPageText(page, modified+FileNameToTabName(event.GetString()));
            SortTabs(GetOptions().GetNotebookOptions());
        }
    }
    
    if (event.HasStateChange(STE_FILENAME | STE_MODIFIED | STE_CANSAVE))
    {
        UpdateItems(GetPopupMenu(), GetMenuBar(), GetToolBar());
    }
}

bool StyledTextNotebook::LoadFile( const wxString &fileName_, const wxString &extensions_)
{
    wxString fileName = fileName_;
    wxString extensions = !extensions_.IsEmpty() ? extensions_ : GetOptions().GetDefaultFileExtensions();

    if (fileName.IsEmpty())
    {
        wxFileDialog fileDialog( this, wxT("Open file into new notebook page"),
                                 GetOptions().GetDefaultFilePath(),
                                 wxEmptyString, extensions,
                                 wxOPEN);

        if (fileDialog.ShowModal() == wxID_OK)
            fileName = fileDialog.GetPath();
        else
            return FALSE;
    }
    
    if (!wxFileExists(fileName))
    {
        StyledTextSplitter *splitter = CreateSplitter(wxID_ANY);
        wxCHECK_MSG(splitter, FALSE, wxT("Invalid splitter"));
        splitter->GetEditor()->SetFileName(fileName);
        InsertSplitter(-1, splitter, TRUE);
    }
    else
    {
        wxFileName fName(fileName);
        GetOptions().SetDefaultFilePath(fName.GetPath(wxPATH_GET_VOLUME));
        
        StyledTextSplitter *splitter = CreateSplitter(wxID_ANY);
        wxCHECK_MSG(splitter, FALSE, wxT("Invalid splitter"));
        splitter->GetEditor()->LoadFile(fileName);
        InsertSplitter(-1, splitter, TRUE);
    }

    return TRUE;
}

bool StyledTextNotebook::LoadFiles( wxArrayString *filePaths_,
                                    const wxString &extensions_)
{
    wxString extensions = !extensions_.IsEmpty() ? extensions_ : GetOptions().GetDefaultFileExtensions();
    wxArrayString filePaths;
    if (filePaths_)
        filePaths = *filePaths_;
    
    if (filePaths.GetCount() < 1u)
    {
        wxFileDialog fileDialog( this, wxT("Open file(s) into new notebook page"),
                                 GetOptions().GetDefaultFilePath(), 
                                 wxEmptyString, extensions,
                                 wxOPEN|wxMULTIPLE );

        if (fileDialog.ShowModal() == wxID_OK)
            fileDialog.GetPaths(filePaths);
        else
            return FALSE;
    }

    bool done = FALSE;
    
    for (size_t n=0; n<filePaths.GetCount(); n++)
    {
        wxString fileName = filePaths[n];
            
        if (fileName.IsEmpty() || !wxFileExists(fileName))
        {
            // when selecting multiple files with file selector you can easily
            // select the dir "..", throw it away
            wxString theFileName = fileName.AfterLast(wxFILE_SEP_PATH);
            if ((theFileName != wxT("..")) && (theFileName != wxT(".")))
            {
                StyledTextSplitter *splitter = CreateSplitter(wxID_ANY);
                wxCHECK_MSG(splitter, FALSE, wxT("invalid splitter"));
                splitter->GetEditor()->SetFileName(fileName);
                InsertSplitter(-1, splitter);
            }
        }
        else
        {
            LoadFile(fileName);
        }
        
        done = TRUE;
    }

    return done;
}

void StyledTextNotebook::SaveAllFiles()
{
    int n_page = GetPageCount();
    StyledTextEditor *editor = NULL;

    for (int n=0; n<n_page; n++)
    {
        editor = GetEditor(n);
        if (editor && editor->CanSave())
            editor->SaveFile(FALSE);
    }
}

wxMenu* StyledTextNotebook::CreatePopupMenu()
{
    wxMenu *menu = StyledTextEditorMenuManager().CreateNotebookPopupMenu();

    if (menu)
        UpdateMenuItems(menu);
    
    return menu;
}

void StyledTextNotebook::SetPopupMenu(wxMenu *menu, bool is_static)
{
    if (m_popupMenu && !m_popupMenu_static)
        delete m_popupMenu;
    
    m_popupMenu = menu;
    m_popupMenu_static = is_static;
}

void StyledTextNotebook::UpdateGotoCloseMenu(wxMenu *menu, int startID)
{
    if (!menu) return;
    
    int n, page_count = GetPageCount();
    int item_count = menu->GetMenuItemCount();
    
// ========  Radio items have problems in gtk
/* 
    // delete extra menu items (if any)
    if (page_count < item_count)
    {
        for (n=page_count; n < item_count; n++)
            menu->Delete(startID+n);
        
        item_count = page_count;
    }
    
    wxString label;
    
    // change labels of existing items
    for (n=0; n<item_count; n++)
    {
        label = wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str());
        if (menu->GetLabel(startID+n) != label)
            menu->SetLabel(startID+n, label);
    }
    // append new pages
    for (n=item_count; n<page_count; n++)
        menu->AppendRadioItem(startID+n, wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str()));
*/
/*    
    // This just clears it and adds the items fresh
    for (n=0; n<item_count; n++)
        menu->Delete(startID+n);
    for (n=0; n<page_count; n++)
        menu->AppendRadioItem(startID+n, wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str()));
*/

// ==== check items do not 

    // delete extra menu items (if any)
    if (page_count < item_count)
    {
        for (n=page_count; n < item_count; n++)
            menu->Delete(startID+n);
        
        item_count = page_count;
    }
    
    wxString label;
    
    // change labels of existing items
    for (n=0; n<item_count; n++)
    {
        label = wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str());
        if (menu->GetLabel(startID+n) != label)
            menu->SetLabel(startID+n, label);
        
        menu->Check(startID+n, FALSE);
    }
    // append new pages
    for (n=item_count; n<page_count; n++)
        menu->AppendCheckItem(startID+n, wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str()));

/*
    // use check items
    for (n=0; n<item_count; n++)
        menu->Delete(startID+n);
    for (n=0; n<page_count; n++)
        menu->AppendCheckItem(startID+n, wxString::Format(wxT("%2d : %s"), n+1, GetPageText(n).c_str()));
*/

    // show what page we're on
    int sel = GetSelection();
    if ((sel >= 0) && (page_count >= 0))
        menu->Check(startID+sel, TRUE);
}

void StyledTextNotebook::UpdateMenuItems(wxMenu *menu_)
{
    wxMenu *menu = menu_ ? menu_ : GetPopupMenu();
    if (!menu) return;
    
    UpdateItems(menu, NULL, NULL);
}

void StyledTextNotebook::UpdateMenuBarItems(wxMenuBar *menuBar_)
{
    wxMenuBar *menuBar = menuBar_ ? menuBar_ : GetMenuBar();
    if (!menuBar) return;

    UpdateItems(NULL, menuBar, NULL);
}

void StyledTextNotebook::UpdateToolBarTools(wxToolBar *toolBar_)
{
    wxToolBar *toolBar = toolBar_ ? toolBar_ : GetToolBar();
    if (!toolBar) return;
    
    UpdateItems(NULL, NULL, toolBar);
}

void StyledTextNotebook::UpdateItems(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar)
{
    if (!menu && !menuBar && !toolBar) return;
    
    bool has_pages    = GetPageCount() > 0;
    bool can_save_all = CanSaveAll();
    bool editor_page  = GetEditor() != NULL;
    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STN_SAVE_ALL, can_save_all);
    
    if (menu)
    {
        wxMenuItem *gotoMenuItem = menu->FindItem(ID_STN_MENU_GOTO);
        if (gotoMenuItem)
            UpdateGotoCloseMenu(gotoMenuItem->GetSubMenu(), ID_STN_GOTO_PAGE_START);
        
        wxMenuItem *closeMenuItem = menu->FindItem(ID_STN_MENU_CLOSE);
        if (closeMenuItem)
            UpdateGotoCloseMenu(closeMenuItem->GetSubMenu(), ID_STN_CLOSE_PAGE_START);
    }
    if (menuBar)
    {
        wxMenuItem *gotoMenuItem = menuBar->FindItem(ID_STN_MENU_GOTO);
        if (gotoMenuItem)
            UpdateGotoCloseMenu(gotoMenuItem->GetSubMenu(), ID_STN_GOTO_PAGE_START);
        
        wxMenuItem *closeMenuItem = menuBar->FindItem(ID_STN_MENU_CLOSE);
        if (closeMenuItem)
            UpdateGotoCloseMenu(closeMenuItem->GetSubMenu(), ID_STN_CLOSE_PAGE_START);
    }

    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STN_MENU_GOTO,  has_pages);    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STN_CLOSE_PAGE, editor_page);    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STN_CLOSE_ALL,  has_pages);    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STN_MENU_CLOSE, has_pages);    
}

void StyledTextNotebook::UpdatePageState()
{
    int page_count = GetPageCount();
    int selection  = GetSelection();
    if (page_count < 1) selection = -1; // force for gtk
    
    if ((page_count == m_page_count) && (selection == m_selection))
        return;
    
    wxNotebookEvent stnEvent(wxEVT_STN_PAGE_CHANGED, GetId());
    stnEvent.SetEventObject(this);
    stnEvent.SetSelection(selection); 
    stnEvent.SetOldSelection(m_selection);

    m_page_count = page_count;
    m_selection  = selection;

    GetEventHandler()->ProcessEvent(stnEvent);
}

void StyledTextNotebook::OnFindDialog(wxFindDialogEvent &event)
{
    // currently opened page is where the search starts
    StyledTextEditor *editor = GetEditor();

    if (!editor)
        return;        
    
    if (!HasBit(event.GetFlags(), STE_FR_ALLDOCS))
    {
        editor->HandleFindDialogEvent(event);
        return;
    }
    
    wxEventType type = event.GetEventType();
    wxString findString = event.GetFindString();
    long flags = event.GetFlags() & (~STE_FR_WRAPAROUND);  // switch to new page
    
    editor->SetFindString(findString, TRUE);
    editor->SetFindFlags(flags, TRUE);

    if ((type == wxEVT_COMMAND_FIND) || (type == wxEVT_COMMAND_FIND_NEXT))
    {
        int pos = editor->GetCurrentPos();
        if ((type == wxEVT_COMMAND_FIND) && HasBit(flags, STE_FR_WHOLEDOC))
            pos = 0;

        pos = FindString(findString, pos, flags, TRUE);

        if (pos >= 0)
        {
            //editor->SetFocus();
        }
        else
        {
            wxBell();                 // bell ok to signify no more occurances?
        }
    }
    else if (type == wxEVT_COMMAND_FIND_REPLACE)
    {
        if (!editor->GetFindReplaceData()->StringCmp(findString, editor->GetSelectedText(), flags))
        {
            wxBell();
            return;
        }

        int pos = editor->GetSelectionStart();
        wxString replaceString = event.GetReplaceString();
        editor->ReplaceSelection(replaceString);
        editor->EnsureCaretVisible();
        editor->SetSelection(pos, pos+replaceString.Length());
        //editor->SetFocus();
    }
    else if (type == wxEVT_COMMAND_FIND_REPLACE_ALL)
    {
        wxString replaceString = event.GetReplaceString();
        if (editor->GetFindReplaceData()->StringCmp(findString, replaceString, flags))
            return;

        wxBusyCursor busy;
        
        int pages = 0;
        int count = ReplaceAllStrings(findString, replaceString, flags, &pages);

        wxString msg = wxString::Format(wxT("Replaced %d occurances of\n'%s' with '%s'\nin %d documents."), 
                       count, findString.c_str(), replaceString.c_str(), pages);
        wxMessageBox( msg, wxT("Finished replacing"),
                      wxOK|wxICON_INFORMATION, 
                      wxDynamicCast(event.GetEventObject(), wxDialog));
    }
    else if (type == wxEVT_COMMAND_FIND_CLOSE)
    {
        if (wxDynamicCast(event.GetEventObject(), wxDialog))
            ((wxDialog*)event.GetEventObject())->Destroy();
    }
}

int StyledTextNotebook::FindString(const wxString &str, int start_pos, int flags, bool hilight)
{
    int n_pages = GetPageCount();
    int sel = GetSelection();
    int n = -1;
    int pos = start_pos;
    StyledTextEditor *editor = NULL;
    
    for (n=sel; n<n_pages; n++)
    {
        editor = GetEditor(n);
        if (!editor)
            continue;
        
        pos = editor->FindString(str, pos, flags, hilight);
        if (pos == wxNOT_FOUND)
            pos = 0;
        else
        {
            SetSelection(n);
            editor->UpdateCanDo(TRUE); // make sure CanFind is updated
            return pos;
        }
    }
    
    for (n=0; n<sel; n++)
    {
        editor = GetEditor(n);
        if (!editor)
            continue;
        
        pos = editor->FindString(str, pos, flags, hilight);
        if (pos == wxNOT_FOUND)
            pos = 0;
        else
        {
            SetSelection(n);
            editor->UpdateCanDo(TRUE); // make sure CanFind is updated
            return pos;
        }
    }
    
    return wxNOT_FOUND;
}

int StyledTextNotebook::ReplaceAllStrings(const wxString &findString, 
                        const wxString &replaceString, int flags, int *pages_)
{    
    if (findString.IsEmpty() || (findString == replaceString))
    {
        if (pages_) *pages_ = 0;
        return 0;
    }
    
    int count = 0, pages = 0;
    int n_pages = GetPageCount();
    for (int n=0; n<n_pages; n++)
    {
        StyledTextEditor *edit = GetEditor(n);
        if (edit)
        {
            int c = edit->ReplaceAllStrings(findString, replaceString, flags);
            count += c;
            if (c > 0) pages++;
        }
    }   
    
    if (pages_) *pages_ = pages;
        
    return count;
}

//-----------------------------------------------------------------------------
// StyledTextFrame
//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC_CLASS(StyledTextFrame, wxFrame)

BEGIN_EVENT_TABLE(StyledTextFrame, wxFrame)
    EVT_MENU_OPEN             ( StyledTextFrame::OnMenuOpen)
    EVT_MENU                  (wxID_ANY, StyledTextFrame::OnMenuEvent)

    //EVT_STE_CREATED           (wxID_ANY, StyledTextFrame::OnSTECreatedEvent)
    EVT_STE_STATE_CHANGED     (wxID_ANY, StyledTextFrame::OnSTEState)
    EVT_STC_UPDATEUI          (wxID_ANY, StyledTextFrame::OnSTCUpdateUI)
    EVT_STE_POPUPMENU         (wxID_ANY, StyledTextFrame::OnSTEPopupMenu)

    EVT_STN_PAGE_CHANGED      (wxID_ANY, StyledTextFrame::OnNotebookPageChanged)
    EVT_LISTBOX               (ID_STF_FILELISTBOX, StyledTextFrame::OnFileListBox)

    EVT_CLOSE                 (StyledTextFrame::OnClose)
END_EVENT_TABLE()

void StyledTextFrame::Init()
{
    m_notebook = NULL;
    m_editor = NULL;
    m_sideSplitter = NULL;
    m_sideNotebook = NULL;
    m_fileListBox = NULL;
    m_fileHistory = NULL;
}
bool StyledTextFrame::Create(wxWindow *parent, wxWindowID id,
                             const wxString& title,
                             const wxPoint& pos, const wxSize& size,
                             long style, 
                             const wxString& name)
{
    m_titleBase = title;

    if (!wxFrame::Create(parent, id, title, pos, size, style, name))
        return FALSE;
  
    // This is just for testing and to update the StyledTextEditorStyles initial values
    //StyledTextEditor::GetGlobalEditorStyles().DumpInternalStyleStrings(wxT("junk.txt"));
   
    return TRUE;
}

StyledTextFrame::~StyledTextFrame()
{
    ShutDown();
    
    wxConfigBase *config = wxConfigBase::Get(FALSE);
    if (config && GetOptions().HasFrameOption(STF_USECONFIG))
    {
        if (m_fileHistory)
            SaveFileConfig(*config);

        StyledTextEditor::GetFindReplaceData()->SaveConfig(*config);    
    }
    
    delete m_fileHistory;   
}
bool StyledTextFrame::Destroy()
{
    ShutDown();
    return wxFrame::Destroy();
}
void StyledTextFrame::ShutDown()
{
    if (GetNotebook())
        GetNotebook()->ShutDown();
    else if (GetSplitter())
        GetSplitter()->ShutDown();
    else if (GetEditor())
        GetEditor()->ShutDown();
}

void StyledTextFrame::CreateOptions( const StyledTextEditorOptions& options )
{
    m_options = options;
    wxConfigBase *config = wxConfigBase::Get(FALSE);
    
    if (GetOptions().HasFrameOption(STF_MENUBAR))
    {
        wxMenuBar* menuBar = CreateMenuBar(GetOptions().GetMenuOptions(), NULL, wxMB_DOCKABLE);
        if (menuBar)
        {
            SetMenuBar(menuBar);
            // if has file open then we can use wxFileHistory to save them
            wxMenu *menu;
            if (((GetOptions().GetMenuOptions().GetFileMenuTypes() & STE_MENU_FILE_OPEN) != 0) &&
                menuBar->FindItem(wxID_OPEN, &menu))
            {
                m_fileHistory = new wxFileHistory(9);
                m_fileHistory->UseMenu( menu );
                if (config)
                    LoadFileConfig(*config);
            }
        }
        GetOptions().SetMenuBar(GetMenuBar());
    }
    if (GetOptions().HasFrameOption(STF_TOOLBAR))
    {
        (void)CreateToolBar(GetOptions().GetMenuOptions().GetToolbarToolsTypes(), NULL);
        GetOptions().SetToolBar(GetToolBar());
    }
    if (GetOptions().HasFrameOption(STF_STATUSBAR))
    {
        CreateStatusBar(1);
    }
    if (GetOptions().HasFrameOption(STF_USECONFIG) && config)
    {
        LoadConfig(*config);
        if (!StyledTextEditor::GetFindReplaceData()->HasLoadedConfig())
            StyledTextEditor::GetFindReplaceData()->LoadConfig(*config);
    }
    
    wxWindow *parent = this;
    
    if (GetOptions().HasFrameOption(STF_SIDEBAR))
    {
        m_sideSplitter = new wxSplitterWindow(this, wxID_ANY);
        parent = m_sideSplitter;
        m_sideSplitter->SetMinimumPaneSize(10);
        m_sideNotebook = new wxNotebook(m_sideSplitter, wxID_ANY);
        m_fileListBox = new wxListBox(m_sideNotebook, ID_STF_FILELISTBOX, 
                                wxDefaultPosition, wxDefaultSize, 0, NULL, wxLB_SINGLE );
        m_sideNotebook->AddPage(m_fileListBox, wxT("Files"));
    }
    if (GetOptions().HasFrameOption(STF_NOTEBOOK))
    {
        //wxPanel *panel = new wxPanel(parent, wxID_ANY);
        m_notebook = new StyledTextNotebook(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                            wxCLIP_CHILDREN, GetOptions());
        (void)m_notebook->InsertSplitter(-1, wxID_ANY, GetOptions().GetDefaultFileName(), TRUE);
        // update after adding a single page
        m_notebook->UpdateMenuBarItems();
        m_notebook->UpdateToolBarTools();
    }
    else if (GetOptions().HasFrameOption(STF_SINGLEPAGE))
    {
        m_editor = new StyledTextSplitter(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0, m_options);
    }
    //else user will set up the rest

    if (GetOptions().HasFrameOption(STF_SIDEBAR) && m_sideSplitter && m_sideNotebook && m_notebook)
    {
        m_sideSplitter->SplitVertically(m_sideNotebook, m_notebook, 100);
    }
    
#if wxUSE_DRAG_AND_DROP
    SetDropTarget(new StyledTextFrameFileDropTarget(this));
#endif //wxUSE_DRAG_AND_DROP
    
    UpdateItems(NULL, GetMenuBar(), GetToolBar());
    UpdateEditorMenuItems();
    
    // if we've got an editor let it update gui
    StyledTextEditor *editor = GetEditor();    
    if (editor)
    {
        if (editor->GetMenuBar())
            editor->UpdateMenuBarItems();
        if (editor->GetToolBar())
            editor->UpdateToolBarTools();
    }        
}

StyledTextEditor *StyledTextFrame::GetEditor(int page) const
{
    StyledTextSplitter *splitter = GetSplitter(page);
    return splitter ? splitter->GetEditor() : (StyledTextEditor*)NULL;
}

StyledTextSplitter *StyledTextFrame::GetSplitter(int page) const
{
    return GetNotebook() ? GetNotebook()->GetSplitter(page) : m_editor;
}

wxMenuBar* StyledTextFrame::CreateMenuBar(const StyledTextEditorMenuOptions& menuOptions, wxMenuBar *menuBar, int style)
{
    if (GetOptions().GetMenuManager())
        return GetOptions().GetMenuManager()->CreateFrameMenuBar(menuOptions, menuBar, style);
    
    return NULL;
}

wxToolBar* StyledTextFrame::CreateToolBar(long tool_types, wxToolBar *toolBar_)
{
    wxToolBar* toolBar = toolBar_;
    if (!toolBar) toolBar = wxFrame::CreateToolBar();

    if (GetOptions().GetMenuManager())
        GetOptions().GetMenuManager()->CreateToolBar(tool_types, toolBar);
    
    return toolBar;
}

void StyledTextFrame::UpdateMenuItems(wxMenu *menu)
{
    UpdateItems(menu, NULL, NULL);
}
void StyledTextFrame::UpdateMenuBarItems(wxMenuBar *menuBar_)
{
    wxMenuBar *menuBar = menuBar_ ? menuBar_ : GetMenuBar();
    if (!menuBar) return;
        
    UpdateItems(NULL, menuBar, NULL);
}
void StyledTextFrame::UpdateToolBarTools(wxToolBar *toolBar_)
{
    wxToolBar *toolBar = toolBar_ ? toolBar_ : GetToolBar();
    if (!toolBar) return;
        
    UpdateItems(NULL, NULL, toolBar);
}
void StyledTextFrame::UpdateItems(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar)
{
    if (!menu && !menuBar && !toolBar) return;
    
    STE_MM::DoEnableItem(menu, menuBar, toolBar, ID_STF_SHOW_SIDEBAR, GetSideSplitter() != NULL);
    STE_MM::DoCheckItem(menu, menuBar, toolBar, ID_STF_SHOW_SIDEBAR, (GetSideSplitter() != NULL) && GetSideSplitter()->IsSplit());
}
void StyledTextFrame::UpdateEditorMenuItems()
{
    if (GetNotebook() != NULL)
    {
        StyledTextNotebook *notebook = GetNotebook();
        size_t n, pageCount = notebook->GetPageCount();
        for (n=0; n<pageCount; n++)
        {
            if (notebook->GetEditor(n))
                UpdateMenuItems(notebook->GetEditor(n)->GetPopupMenu());
        }
    }
    else if (GetEditor() != NULL)
        UpdateMenuItems(GetEditor()->GetPopupMenu());
}

void StyledTextFrame::LoadConfig(wxConfigBase &config, const wxString &configRoot)
{
    if (GetOptions().GetEditorPrefs().Ok())
        GetOptions().GetEditorPrefs().LoadConfig(config, configRoot);
    if (GetOptions().GetEditorStyles().Ok())
        GetOptions().GetEditorStyles().LoadConfig(config, configRoot);
    if (GetOptions().GetEditorLangs().Ok())
        GetOptions().GetEditorLangs().LoadConfig(config, configRoot);
    
    wxString str;
    if (config.Read(configRoot + wxT("/FrameSize"), &str))
    {
        wxRect rect = GetRect();
        long lrect[4] = { rect.x, rect.y, rect.width, rect.height };
        wxArrayString arrStr = wxStringTokenize(str, wxT(","));
        if (arrStr.GetCount() == 4u)
        {
            for (size_t n=0; n<4; n++)
                arrStr[n].ToLong(&lrect[n]);

            rect = wxRect((int)lrect[0], (int)lrect[1], (int)lrect[2], (int)lrect[3]);

            rect = rect.Intersect(wxGetClientDisplayRect());
            if ((rect.x>=0) && (rect.y>=0) && (rect.width>=100) && (rect.height>=100))
                SetSize(rect);
        }
    }
}
void StyledTextFrame::SaveConfig(wxConfigBase &config, const wxString &configRoot)
{
    if (GetOptions().GetEditorPrefs().Ok())
        GetOptions().GetEditorPrefs().SaveConfig(config, configRoot);
    if (GetOptions().GetEditorStyles().Ok())
        GetOptions().GetEditorStyles().SaveConfig(config, configRoot);
    if (GetOptions().GetEditorLangs().Ok())
        GetOptions().GetEditorLangs().SaveConfig(config, configRoot);

    wxRect rect = GetRect();
    if ((rect.x>=0) && (rect.y>=0) && (rect.width>=100) && (rect.height>=100))
       config.Write(configRoot + wxT("/FrameSize"), wxString::Format(wxT("%d,%d,%d,%d"), rect.x, rect.y, rect.width, rect.height));
}

void StyledTextFrame::LoadFileConfig( wxConfigBase &config, const wxString &configPath)
{
    if (!m_fileHistory)
        return;

    wxString value, key = configPath+wxT("/LastDir");
    if (config.Read(key, &value) && wxPathExists(value)) 
        GetOptions().SetDefaultFilePath(value);

    int n = 1;
    key = configPath + wxString::Format(wxT("/file%d"), n);
    while ((int(n-1) < m_fileHistory->GetMaxFiles()) && config.Read(key, &value) && (!value.IsEmpty()))
    {
        //value.Trim(FALSE).Trim(TRUE);
        if (!value.IsEmpty() && wxFileExists(value))
            m_fileHistory->AddFileToHistory(value);

        key = configPath + wxString::Format(wxT("/file%d"), ++n);
        value.Clear();
    }
}
void StyledTextFrame::SaveFileConfig(wxConfigBase &config, const wxString &configPath)
{
    if (!m_fileHistory)
        return;

    config.Write(configPath+wxT("/LastDir"), GetOptions().GetDefaultFilePath());

    int n, count = m_fileHistory->GetCount();
    for (n=0; n<count; n++)
        config.Write(configPath + wxString::Format(wxT("/file%d"), n+1), m_fileHistory->GetHistoryFile(n));
}

void StyledTextFrame::OnNotebookPageChanged(wxNotebookEvent &WXUNUSED(event))
{
    StyledTextEditor *editor = GetEditor();
    wxString title = m_titleBase;
    if (editor)
    {
        if ( GetOptions().GetMenuManager() &&
            !GetOptions().GetMenuManager()->HasEnabledEditorItems())
            GetOptions().GetMenuManager()->EnableEditorItems(TRUE, NULL, GetMenuBar(), GetToolBar());
        
        wxString modified = editor->IsModified() ? wxT("*") : wxT("");
        title += wxT(" - ") + modified + editor->GetFileName();
    }
    else
    {
        if (GetOptions().GetMenuManager() && 
            GetOptions().GetMenuManager()->HasEnabledEditorItems())
        {
            GetOptions().GetMenuManager()->EnableEditorItems(FALSE, NULL, GetMenuBar(), GetToolBar());
        }
    }
    
    UpdateFileListBox();    
    SetTitle(title);
}

void StyledTextFrame::OnFileListBox(wxCommandEvent &event)
{
    if (GetNotebook())
        GetNotebook()->SetSelection(event.GetInt());
}

void StyledTextFrame::UpdateFileListBox()
{
    wxNotebook *noteBook = GetNotebook();
    wxListBox *listBox = GetFileListBox();
    if (!listBox || !noteBook)
        return;

    int listCount = listBox->GetCount();
    int pageCount = noteBook->GetPageCount();
    
    while (listCount > pageCount)
    {
        listBox->Delete(listCount-1);
        listCount = listBox->GetCount();
    }
    while (listCount < pageCount)
    {
        listBox->Append(wxEmptyString);
        listCount = listBox->GetCount();
    }
    
    wxString value;
    
    for (int n=0; n<listCount; n++)
    {
        value = noteBook->GetPageText(n);
        if (value != listBox->GetString(n))
            listBox->SetString(n, value);
    }
    
    if (noteBook->GetSelection() >= 0)
        listBox->Select(noteBook->GetSelection());
}

void StyledTextFrame::OnSTECreated(wxCommandEvent &event)
{
    event.Skip();
    UpdateFileListBox();
}

void StyledTextFrame::OnSTEPopupMenu(StyledTextEditorEvent &event)
{
    StyledTextEditor *editor = event.GetEditor();
    UpdateMenuItems(editor->GetPopupMenu());
    event.Skip();
}

void StyledTextFrame::OnSTEState(StyledTextEditorEvent &event)
{
    StyledTextEditor *editor = event.GetEditor();
    
    if ( event.HasStateChange(STE_FILENAME | STE_MODIFIED) )
    {
        wxString modified = editor->IsModified() ? wxT("*") : wxT("");
        SetTitle(m_titleBase + wxT(" - ") + modified + event.GetString());

        UpdateFileListBox();
        if (event.HasStateChange(STE_FILENAME) && m_fileHistory)
        {
            if (wxFileExists(event.GetString()))
                m_fileHistory->AddFileToHistory( event.GetString() );
        }
    }
}

void StyledTextFrame::OnSTCUpdateUI(wxStyledTextEvent &event)
{
    event.Skip();

    if (!GetStatusBar()) // nothing to do
        return;
    
    wxStyledTextCtrl* editor = (wxStyledTextCtrl*)event.GetEventObject();
    int pos   = editor->GetCurrentPos();
    int line  = editor->GetCurrentLine()+1;
    int lines = editor->GetLineCount();
    int col   = editor->GetColumn(pos);
    int chars = editor->GetLength();

    wxString txt = wxString::Format(wxT("Line %6d of %6d, Col %4d, Chars %6d  "), line, lines, col, chars);
    txt += editor->GetOvertype() ? wxT("[OVR]") : wxT("[INS]");

    if (txt != GetStatusBar()->GetStatusText()) // minor flicker reduction
        SetStatusText(txt, 0);
}

void StyledTextFrame::OnMenuOpen(wxMenuEvent &WXUNUSED(event))
{
    // might need to update the preferences, the rest should be ok though
    StyledTextEditor *editor = GetEditor();
    if (editor && GetMenuBar())
        editor->UpdateMenuBarItems(GetMenuBar());
}

void StyledTextFrame::OnMenuEvent(wxCommandEvent &event)
{
    if (!HandleMenuEvent(event))
        event.Skip();
}

bool StyledTextFrame::HandleMenuEvent(wxCommandEvent &event)
{
    int win_id  = event.GetId();
    StyledTextEditor *editor = GetEditor();
    
    // Try the children to see if they'll handle the event first
    if (editor)
    {
        if (editor->HandleMenuEvent(event))
            return TRUE;
        if (wxDynamicCast(editor->GetParent(), StyledTextSplitter) &&
            wxDynamicCast(editor->GetParent(), StyledTextSplitter)->HandleMenuEvent(event))
            return TRUE;
        if (GetNotebook() && GetNotebook()->HandleMenuEvent(event))
            return TRUE;
    }

    if ((win_id >= wxID_FILE1) && (win_id <= wxID_FILE9))
    {
        wxString fileName = m_fileHistory->GetHistoryFile(win_id-wxID_FILE1);

        if (editor)
            editor->LoadFile(fileName);
        else if (GetNotebook())
            GetNotebook()->LoadFile(fileName);

        return TRUE;
    }

    switch (win_id)
    {
        case ID_STE_SAVE_PREFERENCES :
        {
            if (wxConfigBase::Get(FALSE))
                SaveConfig(*wxConfigBase::Get(FALSE));

            return TRUE;
        }
        case ID_STF_SHOW_SIDEBAR :
        {
            if (GetSideSplitter() && m_sideNotebook && m_notebook)
            {
                if (event.IsChecked())
                {
                    if (!GetSideSplitter()->IsSplit())
                    {
                        GetSideSplitter()->SplitVertically(m_sideNotebook, m_notebook, 100);
                        m_sideNotebook->Show(TRUE);
                    }
                }
                else if (GetSideSplitter()->IsSplit())
                    GetSideSplitter()->Unsplit(m_sideNotebook);
                
            }
            
            UpdateEditorMenuItems();
            return TRUE;
        }
        case wxID_EXIT :
        {
            if (GetNotebook())
            {
                if (!GetNotebook()->QuerySaveIfModified())
                    return TRUE;
            }
            else if (editor && (editor->QuerySaveIfModified(TRUE) == wxCANCEL))
                return TRUE;
        
            ShutDown();
            Show(FALSE);
            Destroy();
            return TRUE;
        }
        case wxID_ABOUT :
        {
            wxString msg;
            msg.Printf( _T("Welcome to the Styled Text Editor.\n")
                        _T("Using the Scintilla editor, http://www.scintilla.org.\n")
                        _T("Written by John Labenski, Otto Wyss.\n\n")
                        _T("Compiled with %s"), wxVERSION_STRING);

            // FIXME - or test wxFileConfig doesn't have ClassInfo is this safe?
            //if ((wxFileConfig*)wxConfigBase::Get(FALSE))
            //    msg += wxT("\nConfig file: ")+((wxFileConfig*)wxConfigBase::Get(FALSE))->m_strLocalFile;

            wxMessageBox(msg, _T("About editor"), wxOK|wxICON_INFORMATION, this);
            return TRUE;
        }
        default : break;
    }

    return FALSE;
}

void StyledTextFrame::OnClose( wxCloseEvent &event )
{
    if (GetNotebook() && !GetNotebook()->QuerySaveIfModified())
        return;
    else if (GetEditor() && (GetEditor()->QuerySaveIfModified(TRUE) == wxCANCEL))
        return;

    // **** Shutdown so that the focus event doesn't crash the editors ****
    ShutDown();    
    event.Skip();
}

//-----------------------------------------------------------------------------
// StyledTextEditorEvent 
//-----------------------------------------------------------------------------
IMPLEMENT_DYNAMIC_CLASS(StyledTextEditorEvent, wxCommandEvent)

StyledTextEditorEvent::StyledTextEditorEvent( int id, wxEventType type, wxObject* obj,
                                              int stateChange, int stateValues,
                                              const wxString& fileName )
                      : wxCommandEvent(type, id)
{
    SetEventObject(obj);
    m_commandInt = stateChange;
    m_extraLong  = stateValues;
    m_commandString = fileName;
}

//-----------------------------------------------------------------------------
// StyledTextEditorFileDropTarget
//-----------------------------------------------------------------------------
#if wxUSE_DRAG_AND_DROP

bool StyledTextFrameFileDropTarget::OnDropFiles(wxCoord WXUNUSED(x), wxCoord WXUNUSED(y), 
                                                const wxArrayString& filenames)
{
    wxCHECK_MSG(m_owner, FALSE, wxT("Invalid drop target"));
    size_t count = filenames.GetCount();
    if (count == 0)
        return FALSE;
    
    // see if it has a notebook and use it to load the files
    if (m_owner->GetNotebook())
    {
        wxArrayString files = filenames;
        m_owner->GetNotebook()->LoadFiles(&files);
    }
    else if (m_owner->GetEditor())
        m_owner->GetEditor()->LoadFile(filenames[0]);
    
    return TRUE;
}

#endif //wxUSE_DRAG_AND_DROP

//----------------------------------------------------------------------------
// StyledTextEditorPrintout
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrintout, wxPrintout)

wxPrintData *StyledTextEditorPrintout::s_STE_printData = (NULL);
wxPageSetupData *StyledTextEditorPrintout::s_STE_pageSetupData = (NULL);
bool StyledTextEditorPrintout::s_STE_printdata_static(FALSE);
bool StyledTextEditorPrintout::s_STE_pagesetupdata_static(FALSE);

wxPrintData *StyledTextEditorPrintout::GetPrintData(bool create_on_demand)
{
    if (create_on_demand && (s_STE_printData == NULL))
    {
        wxPrintData *printData = new wxPrintData;
        printData->SetPaperId(wxPAPER_LETTER);
        SetPrintData(printData, FALSE);
    }

    return s_STE_printData;
}
wxPageSetupData *StyledTextEditorPrintout::GetPageSetupData(bool create_on_demand)
{
    if (create_on_demand && (s_STE_pageSetupData == NULL))
    {
        wxPageSetupData *pageSetupData = new wxPageSetupData;
        pageSetupData->SetPaperSize(wxPAPER_LETTER);
        pageSetupData->SetMarginTopLeft(wxPoint(20, 20));
        pageSetupData->SetMarginBottomRight(wxPoint(20, 20));
        SetPageSetupData(pageSetupData, FALSE);
    }

    return s_STE_pageSetupData;
}

bool StyledTextEditorPrintout::GetPrintDataStatic()     { return s_STE_printdata_static; }
bool StyledTextEditorPrintout::GetPageSetupDataStatic() { return s_STE_pagesetupdata_static; }

void StyledTextEditorPrintout::SetPrintData( wxPrintData *printData, bool is_static )
{
    if (s_STE_printData && !s_STE_printdata_static)
        delete s_STE_printData;

    s_STE_printData = printData;
    s_STE_printdata_static = is_static;
}
void StyledTextEditorPrintout::SetPageSetupData( wxPageSetupData *pageSetupData, bool is_static )
{
    if (s_STE_pageSetupData && !s_STE_pagesetupdata_static)
        delete s_STE_pageSetupData;

    s_STE_pageSetupData = pageSetupData;
    s_STE_pagesetupdata_static = is_static;
}

StyledTextEditorPrintout::StyledTextEditorPrintout(StyledTextEditor *editor, 
                                                   const wxString& title)
                         : wxPrintout(title), m_editor(editor)
{
}

bool StyledTextEditorPrintout::OnPrintPage(int page)
{
    if (!m_editor || !HasPage(page))
        return FALSE;

    wxDC *dc = GetDC();
    if (!dc) return FALSE;

    // scale DC
    PrintScaling(dc);

    m_editor->FormatRange(TRUE, m_pages[page-1], m_editor->GetLength(),
                          dc, dc, m_printRect, m_pageRect);

    return TRUE;
}

bool StyledTextEditorPrintout::OnBeginDocument(int startPage, int endPage)
{
    if (!m_editor || !wxPrintout::OnBeginDocument(startPage, endPage))
        return FALSE;

    return TRUE;
}

void StyledTextEditorPrintout::GetPageInfo(int *minPage, int *maxPage, int *selPageFrom, int *selPageTo)
{
    wxCHECK_RET(m_editor && minPage && maxPage && selPageFrom && selPageTo, 
                wxT("Null value in StyledTextEditorPrintout::GetPageInfo"));
    
    // initialize values
    *minPage = 0;
    *maxPage = 0;
    *selPageFrom = 0;
    *selPageTo = 0;

    // scale DC if possible
    wxDC *dc = GetDC();
    if (!dc) return;
    PrintScaling(dc);

    // get print page informations and convert to printer pixels
    wxSize ppiScr;
    GetPPIScreen(&ppiScr.x, &ppiScr.y);
    wxSize page = GetPageSetupData(TRUE)->GetPaperSize();
    page.x = int(page.x * ppiScr.x / 25.4);
    page.y = int(page.y * ppiScr.y / 25.4);
    m_pageRect = wxRect(0, 0, page.x, page.y);

    // get margins informations and convert to printer pixels
    wxPoint topLeft = GetPageSetupData(TRUE)->GetMarginTopLeft();
    wxPoint bottomRight = GetPageSetupData(TRUE)->GetMarginBottomRight();

    int top    = int(topLeft.y     * ppiScr.y / 25.4);
    int bottom = int(bottomRight.y * ppiScr.y / 25.4);
    int left   = int(topLeft.x     * ppiScr.x / 25.4);
    int right  = int(bottomRight.x * ppiScr.x / 25.4);

    m_printRect = wxRect(left, top, page.x-(left+right), page.y-(top+bottom));

    // count pages
    int pos = 0;
    int length = m_editor->GetLength();
    int lines = m_editor->GetLineCount();
    int pages = 1;
    m_pages.Clear();
    wxProgressDialog progDialog(wxT("Formatting printout"), wxT("Page 1 of ?"));

    while (pos < length)
    {
        if (*maxPage >= (int)m_pages.GetCount())
            m_pages.Add(pos);
        else
            m_pages[*maxPage] = pos;

        pos = m_editor->FormatRange(FALSE, pos, length,
                                    dc, dc, m_printRect, m_pageRect);
        *maxPage += 1;

        pages = 1+(*maxPage)*lines/wxMax(m_editor->LineFromPosition(wxMax(pos-1, 0)), 1);
        progDialog.Update(int(pos*100.0/length),
                          wxString::Format(wxT("Page %d of %d"), *maxPage, pages));
    }

    if (*maxPage > 0)
        *minPage = 1;

    *selPageFrom = *minPage;
    *selPageTo   = *maxPage;
}

bool StyledTextEditorPrintout::HasPage(int page)
{
    return (page > 0) && (page-1 < (int)m_pages.GetCount()); // pages start at 1
}

bool StyledTextEditorPrintout::PrintScaling(wxDC *dc)
{
    if (!dc)
        return FALSE;
        
    // This code gives the wrong results for different scaling in the preview window (at least)
/*
    // get printer and screen sizing values
    wxSize ppiScr;
    GetPPIScreen(&ppiScr.x, &ppiScr.y);
    if ((ppiScr.x == 0) || (ppiScr.y == 0))  // most possible guess 96 dpi
    {
        ppiScr.x = 96;
        ppiScr.y = 96;
    }
    wxSize ppiPrt;
    GetPPIPrinter(&ppiPrt.x, &ppiPrt.y);
    if ((ppiPrt.x == 0) || (ppiPrt.y == 0))  // scaling factor to 1
    {
        ppiPrt.x = ppiScr.x;
        ppiPrt.y = ppiScr.y;
    }
    wxSize dcSize = dc->GetSize();
    wxSize pageSize;
    GetPageSizePixels(&pageSize.x, &pageSize.y);

    // set user scale
    float scale_x = float(ppiPrt.x * dcSize.x)/float(ppiScr.x * pageSize.x);
    float scale_y = float(ppiPrt.y * dcSize.y)/float(ppiScr.y * pageSize.y);
    dc->SetUserScale(scale_x, scale_y);
*/
    
    int dc_width=1, dc_height=1;
    dc->GetSize(&dc_width, &dc_height);
    int page_width_pix=1, page_height_pix=1;
    GetPageSizePixels(&page_width_pix, &page_height_pix); //# pixels in page

    float scale_x = float(dc_width) / float(page_width_pix);
    float scale_y = float(dc_height) / float(page_height_pix);
    dc->SetUserScale(scale_x, scale_y);
    
    return TRUE;
}

//-----------------------------------------------------------------------------
// StyledTextEditorModule - setup anything after init and delete before closing
//-----------------------------------------------------------------------------

class StyledTextEditorModule : public wxModule
{
DECLARE_DYNAMIC_CLASS(StyledTextEditorModule)
public:
    StyledTextEditorModule() : wxModule() {}
    bool OnInit() 
    { 
        return TRUE; 
    }
    void OnExit()
    {
        StyledTextEditorPrintout::SetPrintData(NULL, FALSE);
        StyledTextEditorPrintout::SetPageSetupData(NULL, FALSE);
    }
};

IMPLEMENT_DYNAMIC_CLASS(StyledTextEditorModule, wxModule)
