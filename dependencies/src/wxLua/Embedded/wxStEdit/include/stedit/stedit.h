///////////////////////////////////////////////////////////////////////////////
// Name:        StyledTextEditor
// Purpose:     Basic implementation of the wxStyledTextCtrl
// Author:      John Labenski, parts taken from wxGuide by Otto Wyss
// Modified by:
// Created:     11/05/2002
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _STEDIT_H_
#define _STEDIT_H_

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma interface "stedit.h"
#endif

class wxFrame;
class wxMenu;
class wxKeyEvent;
class wxFindReplaceDialog;
class wxFindReplaceData;
class wxFindDialogEvent;
class wxToolBar;
class wxConfigBase;
class wxFileHistory;

#include "stedit/stedefs.h"
#include "wx/splitter.h"
#include "wx/listbox.h"
#include "wx/notebook.h"
#include "wx/datetime.h"
#include "wx/print.h"
#include "wx/fdrepdlg.h"
#include "wx/dnd.h"

#include "stedit/steprefs.h"

class StyledTextEditor;
class StyledTextSplitter;
class StyledTextNotebook;
class StyledTextFrame;
class StyledTextEditorPrefs;
class StyledTextEditorStyles;
class StyledTextEditorLangs;
class StyledTextEditorFindReplaceDialog;
class StyledTextEditorEvent;
class StyledTextEditorMenuManager;

//-----------------------------------------------------------------------------
// StyledTextEditorFindReplaceData - extended find/replace data class
//-----------------------------------------------------------------------------
enum STEFindReplaceFlags
{
    STE_FR_DOWN          = 0x001, // wxFR_DOWN       = 1,
    STE_FR_WHOLEWORD     = 0x002, // wxFR_WHOLEWORD  = 2,
    STE_FR_MATCHCASE     = 0x004, // wxFR_MATCHCASE  = 4
    
    STE_FR_WORDSTART     = 0x010, // find if string is whole or start of word
    STE_FR_WRAPAROUND    = 0x020, // wrap around the doc if not found
    STE_FR_REGEX         = 0x040, // use wxSTC regex 
    // Choose only one of these
    STE_FR_WHOLEDOC      = 0x080, // search the whole doc starting from top
    STE_FR_FROMCURSOR    = 0x100, // search starting at cursor
    STE_FR_ALLDOCS       = 0x200, // for notebook, starts at current page and goes forward    
    
    STE_FR_SEARCH_MASK   = (STE_FR_WHOLEDOC|STE_FR_FROMCURSOR|STE_FR_ALLDOCS)
};

// these flags can be specified in wxFindReplaceDialog ctor or Create()
enum STEFindReplaceDialogStyles
{
    STE_FR_REPLACEDIALOG = 0x01, //wxFR_REPLACEDIALOG = 1, replace dialog (otherwise find dialog)
    STE_FR_NOUPDOWN      = 0x02, //wxFR_NOUPDOWN      = 2, ignored - don't allow changing the search direction
    STE_FR_NOMATCHCASE   = 0x04, //wxFR_NOMATCHCASE   = 4, ignored - don't allow case sensitive searching
    STE_FR_NOWHOLEWORD   = 0x08, //wxFR_NOWHOLEWORD   = 8, ignored - don't allow whole word searching
    STE_FR_NOALLDOCS     = 0x10  // don't allow search all docs option 
                                 //    (for not having editor notebook)
};

class StyledTextEditorFindReplaceData : public wxFindReplaceData 
{
public:
    StyledTextEditorFindReplaceData(wxUint32 flags=wxFR_DOWN|STE_FR_WRAPAROUND) 
               : wxFindReplaceData(), m_max_strings(10), m_loaded_config(FALSE)
        { SetFlags(flags); }

    // These are in wxFindReplaceData
    //int GetFlags() const
    //void SetFlags(wxUint32 flags)
    //const wxString& GetFindString() { return m_FindWhat; }
    //const wxString& GetReplaceString() { return m_ReplaceWith; }
    //void SetFindString(const wxString& str) { m_FindWhat = str; }
    //void SetReplaceString(const wxString& str) { m_ReplaceWith = str; }
    
    bool HasFlag(int flag) const { return (GetFlags() & flag) != 0; }

    // Add find/replace strings at top of list removing old ones if > GetMaxStrings
    void AddFindString(const wxString& str) { AddString(str, m_findStrings, m_max_strings); }
    void AddReplaceString(const wxString& str) { AddString(str, m_replaceStrings, m_max_strings); }
    
    wxArrayString* GetFindStrings()    { return &m_findStrings; }
    wxArrayString* GetReplaceStrings() { return &m_replaceStrings; }

    // Get/Set max number of search strings to save
    int GetMaxStrings() const { return m_max_strings; }
    void SetMaxStrings(int count) { m_max_strings = count; }

    // not currently implemented
    wxArrayString *GetSearchDirs() { return &m_searchDirs; }
    
    // compare the strings with flags = -1 for internal flags or use own flags
    // only compares the strings with or without case, returns true if the same
    bool StringCmp(const wxString& a, const wxString& b, int flags = -1) const
    {
        if (flags == -1) flags = GetFlags();
        return ((flags & wxFR_MATCHCASE) != 0) ? (a.Cmp(b) == 0) : (a.CmpNoCase(b) == 0);
    }

    // Load/Save config for find flags
    bool LoadConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/FindReplace"));
    void SaveConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/FindReplace")) const;
    
    // implementation
    
    // add a string to the array at the top and remove any to keep the count 
    //  if count <= 0 then don't remove any
    void AddString(const wxString &str, wxArrayString &strArray, int count) const
    {
        int idx = strArray.Index(str);
        if (idx == 0)
            return;
        if (idx != wxNOT_FOUND)
            strArray.RemoveAt(idx);

        strArray.Insert(str, 0); 
        if ((count > 0) && ((int)strArray.GetCount() > count))
            strArray.Remove(count, strArray.GetCount()-count);
    }
    
    // HasLoadedConfig returns true after calling LoadConfig
    bool HasLoadedConfig() const { return m_loaded_config; }
    void SetLoadedConfig(bool loaded) { m_loaded_config = loaded; }
    
protected:    
    int m_max_strings; 
    bool m_loaded_config;
    wxArrayString m_findStrings;
    wxArrayString m_replaceStrings;
    wxArrayString m_searchDirs;
};

// all editors share the same find/replace data
extern StyledTextEditorFindReplaceData s_StyledTextEditor_FindData;

//-----------------------------------------------------------------------------
// StyledTextEditorMenuOptions - Menu options for StyledTextEditor and friends
//
// FIXME? - this is ugly, but it works
//
// Notes:
// This is just a container class, it only stores values.
// To have menus created for your editor, either create the 
// StyledTextEditorMenuOptions from scratch using the default constructor and 
// using SetXXXMenuType(type1|type2, TRUE) to hand pick the menus you want.
// Alternatively, you can start with 
// StyledTextEditorMenuOptions options(some STE_MenuOptionsType) which is fully 
// created and now you turn off the menus or features you don't want.
// Each function such as SetFileMenuType has an associated enum STE_FileMenuType
// which are used to break the menus into logical blocks.
//
// Special note: STE_MENU_FRAME is added on-the-fly in the frame's menu creation
// code, don't add it to the menu options. It adds things that
// if accessed from the popup menu in an editor would make your program crash 
// (ie. closing the page you're on within a popup menu event handler).
//-----------------------------------------------------------------------------

enum STE_MenuOptionsType
{
    STE_MENU_NOTEBOOK = 0x0000001, // adds items for use with a StyledTextNotebook
                                   // or conversely blocks items if you don't have notebook
    STE_MENU_FRAME    = 0x0000002, // internal use temp bit to know to create a menu for a frame
                                   // do not add this permamently 
    STE_MENU_READONLY = 0x0000004, // strips all items that cannot be used for RO editors
};

enum STE_FileMenuType
{
    STE_MENU_FILE_NEW      = 0x0000100, // New file and New file in new page if STE_MENU_NOTEBOOK
    STE_MENU_FILE_OPEN     = 0x0000200, // Open file and Open file in new page if STE_MENU_NOTEBOOK
    STE_MENU_FILE_SAVE     = 0x0000400, // Save, Save as
    STE_MENU_FILE_CLOSE    = 0x0000800, // Close and Close all if STE_MENU_NOTEBOOK
    STE_MENU_FILE_PROPERTY = 0x0001000, // Properties dialog
    STE_MENU_FILE_PRINT    = 0x0002000, // Print, preview, setup
    //STE_MENU_FILE_QUIT     = 0x004000, // frames can quit not editors
    STE_MENU_FILE          = STE_MENU_FILE_NEW|STE_MENU_FILE_OPEN|STE_MENU_FILE_SAVE|STE_MENU_FILE_CLOSE|STE_MENU_FILE_PROPERTY|STE_MENU_FILE_PRINT,
};

enum STE_EditMenuType
{
    STE_MENU_EDIT_CUTCOPYPASTE  = 0x0000100, // cut/copy/paste/select all
    STE_MENU_EDIT_FINDREPLACE   = 0x0000200, // find/replace
    STE_MENU_EDIT_GOTOLINE      = 0x0000400, // goto line 
    STE_MENU_EDIT_UNDOREDO      = 0x0000800, // undo/redo item
    STE_MENU_EDIT               = STE_MENU_EDIT_CUTCOPYPASTE|STE_MENU_EDIT_FINDREPLACE|STE_MENU_EDIT_GOTOLINE|STE_MENU_EDIT_UNDOREDO,
};
    
enum STE_ToolsMenuType
{
    STE_MENU_TOOLS_CASE      = 0x0000100, // convert selection upper/lowercase
    STE_MENU_TOOLS_INDENT    = 0x0000200, // (un)indent selection
    STE_MENU_TOOLS_JOINSPLIT = 0x0000400, // join and split lines
    STE_MENU_TOOLS_TABS_SP   = 0x0000800, // tabs to spaces and reverse
    STE_MENU_TOOLS_EOL       = 0x0001000, // convert EOL
    STE_MENU_TOOLS_WHITE     = 0x0002000, // remove trailing whitespace
    STE_MENU_TOOLS           = STE_MENU_TOOLS_CASE|STE_MENU_TOOLS_INDENT|STE_MENU_TOOLS_JOINSPLIT|STE_MENU_TOOLS_TABS_SP|STE_MENU_TOOLS_EOL|STE_MENU_TOOLS_WHITE,
};
    
enum STE_ViewMenuType
{
    STE_MENU_VIEW_WRAP     = 0x0000100, // wrap lines
    STE_MENU_VIEW_GUI      = 0x0000200, // various visual stuff
    STE_MENU_VIEW_FOLD     = 0x0000400, // fold margin
    STE_MENU_VIEW_ZOOM     = 0x0000800, // zoom dialog
    STE_MENU_VIEW_HILIGHT  = 0x0001000, // syntax hilighting FIXME remove this?
    STE_MENU_VIEW          = STE_MENU_VIEW_WRAP|STE_MENU_VIEW_GUI|STE_MENU_VIEW_FOLD|STE_MENU_VIEW_ZOOM,
};
    
enum STE_BookmarkMenuType
{
    STE_MENU_BOOKMARK      = 0x0000100, // a bookmark menu for add/clear/first/next...
};
    
enum STE_PrefMenuType
{
    STE_MENU_PREF_DLG      = 0x0000100, // preferences/styles/langs dialog
    STE_MENU_PREF_INDENT   = 0x0000200, // use tab, tab indents, etc...
    STE_MENU_PREF_EOL      = 0x0000400, // EOL setting
    STE_MENU_PREF_SAVE     = 0x0000800, // save preferences
    STE_MENU_PREFS         = STE_MENU_PREF_DLG|STE_MENU_PREF_INDENT|STE_MENU_PREF_EOL|STE_MENU_PREF_SAVE,
};

enum STE_WindowMenuType
{
    STE_MENU_WINDOW_SPLIT       = 0x0000100, // split/unsplit editor
    STE_MENU_WINDOW_FILECHOOSER = 0x0000200, // show hide file chooser sidepanel
    STE_MENU_WINDOW             = STE_MENU_WINDOW_SPLIT,
};
    
enum STE_ToolbarToolType
{
    STE_TOOLBAR_FILE_NEW          = 0x0000100,
    STE_TOOLBAR_FILE_OPEN         = 0x0000200,
    STE_TOOLBAR_FILE_SAVE         = 0x0000400,
    STE_TOOLBAR_NOTEBOOK          = 0x0000800,
    STE_TOOLBAR_EDIT_CUTCOPYPASTE = 0x0001000,
    STE_TOOLBAR_EDIT_UNDOREDO     = 0x0002000,
    STE_TOOLBAR_EDIT_FINDREPLACE  = 0x0004000,
    STE_TOOLBAR_EDIT_FINDCOMBO    = 0x0008000,
    STE_TOOLBAR_BOOKMARK          = 0x0010000,    
    STE_TOOLBAR_TOOLS = STE_TOOLBAR_FILE_NEW|STE_TOOLBAR_FILE_OPEN|STE_TOOLBAR_FILE_SAVE|STE_TOOLBAR_NOTEBOOK|STE_TOOLBAR_EDIT_CUTCOPYPASTE|STE_TOOLBAR_EDIT_UNDOREDO|STE_TOOLBAR_EDIT_FINDREPLACE|STE_TOOLBAR_BOOKMARK
};

class StyledTextEditorMenuOptions
{
public:  
    // default constructor with nothing setup at all
    StyledTextEditorMenuOptions() : m_menuOptions(0), m_fileMenuTypes(0), 
           m_editMenuTypes(0), m_toolsMenuTypes(0), m_viewMenuTypes(0), 
           m_bookmarkMenuTypes(0), m_prefsMenuTypes(0), m_windowMenuTypes(0),
           m_toolBarTypes(0) {}
    
    // Everything setup to have all menu items except menuOptions
    StyledTextEditorMenuOptions(long menuOptions, // STE_MenuOptionsType
                                long fileMenu     = STE_MENU_FILE,
                                long editMenu     = STE_MENU_EDIT, 
                                long toolsMenu    = STE_MENU_TOOLS, 
                                long viewMenu     = STE_MENU_VIEW, 
                                long bookmarkMenu = STE_MENU_BOOKMARK, 
                                long prefsMenu    = STE_MENU_PREFS, 
                                long windowMenu   = STE_MENU_WINDOW,
                                long toolBar      = STE_TOOLBAR_TOOLS) 
                                : m_menuOptions(menuOptions),
                                  m_fileMenuTypes(fileMenu), 
                                  m_editMenuTypes(editMenu), 
                                  m_toolsMenuTypes(toolsMenu),
                                  m_viewMenuTypes(viewMenu), 
                                  m_bookmarkMenuTypes(bookmarkMenu), 
                                  m_prefsMenuTypes(prefsMenu), 
                                  m_windowMenuTypes(windowMenu),
                                  m_toolBarTypes(toolBar) {}

    int GetMenuOptions() const       { return m_menuOptions; }
    int GetFileMenuTypes() const     { return m_fileMenuTypes|m_menuOptions; }
    int GetEditMenuTypes() const     { return m_editMenuTypes|m_menuOptions; }
    int GetToolsMenuTypes() const    { return m_toolsMenuTypes|m_menuOptions; }
    int GetViewMenuTypes() const     { return m_viewMenuTypes|m_menuOptions; }
    int GetBookmarkMenuTypes() const { return m_bookmarkMenuTypes|m_menuOptions; }
    int GetPrefsMenuTypes() const    { return m_prefsMenuTypes|m_menuOptions; }
    int GetWindowMenuTypes() const   { return m_windowMenuTypes|m_menuOptions; }
    int GetToolbarToolsTypes() const { return m_toolBarTypes|m_menuOptions; }
    
    bool HasMenuOption(long menu_opt) const        { return (menu_opt  & GetMenuOptions()) != 0; }
    bool HasFileMenuType(long menu_type) const     { return (menu_type & GetFileMenuTypes()) != 0; }
    bool HasEditMenuType(long menu_type) const     { return (menu_type & GetEditMenuTypes()) != 0; }
    bool HasToolsMenuType(long menu_type) const    { return (menu_type & GetToolsMenuTypes()) != 0; }
    bool HasViewMenuType(long menu_type) const     { return (menu_type & GetViewMenuTypes()) != 0; }
    bool HasBookmarkMenuType(long menu_type) const { return (menu_type & GetBookmarkMenuTypes()) != 0; }
    bool HasPrefsMenuType(long menu_type) const    { return (menu_type & GetPrefsMenuTypes()) != 0; }
    bool HasWindowMenuType(long menu_type) const   { return (menu_type & GetWindowMenuTypes()) != 0; }
    bool HasToolbarToolsType(long tool_type) const { return (tool_type & GetToolbarToolsTypes()) != 0; }

    void SetMenuOption( long menu_opt, bool val )        { m_menuOptions       = SetBits(m_menuOptions, menu_opt, val); }
    void SetFileMenuType( long menu_type, bool val )     { m_fileMenuTypes     = SetBits(m_fileMenuTypes, menu_type, val); }
    void SetEditMenuType( long menu_type, bool val )     { m_editMenuTypes     = SetBits(m_editMenuTypes, menu_type, val); }
    void SetToolsMenuType( long menu_type, bool val )    { m_toolsMenuTypes    = SetBits(m_toolsMenuTypes, menu_type, val); }
    void SetViewMenuType( long menu_type, bool val )     { m_viewMenuTypes     = SetBits(m_viewMenuTypes, menu_type, val); }
    void SetBookmarkMenuType( long menu_type, bool val ) { m_bookmarkMenuTypes = SetBits(m_bookmarkMenuTypes, menu_type, val); }
    void SetPrefsMenuType( long menu_type, bool val )    { m_prefsMenuTypes    = SetBits(m_prefsMenuTypes, menu_type, val); }
    void SetWindowMenuType( long menu_type, bool val )   { m_windowMenuTypes   = SetBits(m_windowMenuTypes, menu_type, val); }
    void SetToolbarToolType( long tool_type, bool val )  { m_toolBarTypes      = SetBits(m_toolBarTypes, tool_type, val); }

    // implementation
    long SetBits(long value, long bit, bool set) { return set ? value | bit : (value & (~bit)); }
    
    long m_menuOptions;
    long m_fileMenuTypes;
    long m_editMenuTypes;
    long m_toolsMenuTypes;
    long m_viewMenuTypes;
    long m_bookmarkMenuTypes;
    long m_prefsMenuTypes;
    long m_windowMenuTypes;
    long m_toolBarTypes;
};

//-----------------------------------------------------------------------------
// Editor and window options for StyledTextEditor and friends
//-----------------------------------------------------------------------------

// Options for the StyledTextEditor
enum STE_EditorOptionsType
{
    STE_QUERY_SAVE_MODIFIED = 0x0001, // popup dialog to ask to save if modified
    STE_CREATE_POPUPMENU    = 0x0002, // create a rightclick popupmenu at startup 
                                      // uses items in StyledTextEditorMenuOptions
    
    STE_DEFAULT_OPTIONS     = STE_QUERY_SAVE_MODIFIED|STE_CREATE_POPUPMENU
};

// Options for the StyledTextSplitter
enum STE_SplitterOptionsType
{
    STS_MENU_SPLITVIEW  = 0x0001, // right-click menu for setting splitting
    STS_NO_EDITOR       = 0x0002, // don't initialize with an editor
    
    STS_DEFAULT_OPTIONS = STS_MENU_SPLITVIEW
};

// Options for the StyledTextNotebook
enum STE_NotebookOptionsType
{
    STN_MENU_NOTEBOOK     = 0x0001, // have a right-click tab menu 
    STN_ALPHABETICAL_TABS = 0x0002, // always sort tabs alphabetically
    STN_UPDATE_TITLES     = 0x0004, // update the titles of the pages
    STN_ALLOW_NO_PAGES    = 0x0008, // allow having no pages
    
    STN_DEFAULT_OPTIONS   = STN_MENU_NOTEBOOK|STN_ALPHABETICAL_TABS|STN_UPDATE_TITLES
};

// Options for the StyledTextFrame
enum STE_FrameOptionsType
{
    // if neither STF_SINGLEPAGE|STF_NOTEBOOK then don't create an editor, don't have both
    STF_SINGLEPAGE      = 0x0001, // create a single text editor
    STF_NOTEBOOK        = 0x0002, // create a StyledTextNotebook for editors
    STF_SIDEBAR         = 0x0004, // create a wxNotebook side panel
                                  // first page is a wxListBox for listing files
    STF_TOOLBAR         = 0x0010, // create the toolbar
    STF_MENUBAR         = 0x0020, // create the menubar
    STF_STATUSBAR       = 0x0040, // create the statusbar
    STF_USECONFIG       = 0x0100, // use wxConfigBase::Get(FALSE) to save prefs
                                  // if config isn't created this is ignored
    STF_DEFAULT_OPTIONS = STF_NOTEBOOK|STF_TOOLBAR|STF_MENUBAR|STF_STATUSBAR|STF_USECONFIG
};

//-----------------------------------------------------------------------------
// StyledTextEditorOptions - ref counted options StyledTextEditor/Splitter/Notebook/Frame
// 
// These options are passed and refed from parent to child. For example if you
// start with a frame and notebook the notebook->splitter->editor(s) share them.
// If you start with a splitter then the splitter shares them with editor(s).
//
// This is done so that you set one of these up and pass it to the frame/notebook
// splitter/editor and it tries to do as much as possible for you.
//
// For a StyledTextFrame you set the options with CreateOptions just after 
// creation.
//
// The default filenames/paths are updated so that when you load/save a file
// the next time you load/save you'll go back to the same dir. 
//
// Do not call wxObject::UnRef on this data since it's always expected to exist
//
// If you don't want an Option - set it to 0, don't want prefs/styles/langs
// set with StyledTextEditorPrefs/Styles/Langs(FALSE) for an uncreated version, 
// and for no menu manager set it to NULL. Remember that this class is refed so 
// that if you change it for one editor it changes for all the others too. To
// "detach" an editor use SetOptions(some other options).
//
// Note: The prefs/styles/langs are ref counted so this class is not very big.
//-----------------------------------------------------------------------------

// A default filename to use wxT("untitled.txt"), change this if you want
extern wxString STE_DefaultFileName; 
// A default set of file extensions to use - change this if you want
// wxT("Any file (*)|*|") wxT("Text file (*.txt)|*.txt|") 
// wxT("C/C++ file (*.c;*.cpp;*.cxx)|*.c;*.cpp;*.cxx|") 
// wxT("H file (*.h)|*.h|") wxT("Html file (*.htm;*.html)|*.htm;*.html|") 
// wxT("Lua file (*.lua)|*.lua|") wxT("Python file (*.py)|*.py"))
extern wxString STE_DefaultFileExtensions; 

class StyledTextEditorOptions : public wxObject
{
public:
    // Default with nothing set at all
    StyledTextEditorOptions();

    // Everything setup, new menu manager and global prefs/styles/langs.
    //   globals refed from StyledTextEditor::GetGlobalEditorPrefs/Styles/Langs
    StyledTextEditorOptions( long editor_opt, //   = STE_DEFAULT_OPTIONS,
                             long splitter_opt = STS_DEFAULT_OPTIONS,
                             long notebook_opt = STN_DEFAULT_OPTIONS,
                             long frame_opt    = STF_DEFAULT_OPTIONS,
                             const StyledTextEditorMenuOptions &menuOpt = StyledTextEditorMenuOptions(0),
                             const wxString& defaultFileName = STE_DefaultFileName,
                             const wxString& defaultFilePath = wxEmptyString,
                             const wxString& defaultFileExt  = STE_DefaultFileExtensions );

    long GetEditorOptions() const;      // STE_EditorOptionsType
    long GetSplitterOptions() const;    // STE_SplitterOptionsType
    long GetNotebookOptions() const;    // STE_NotebookOptionsType
    long GetFrameOptions() const;       // STE_FrameOptionsType
    StyledTextEditorMenuOptions& GetMenuOptions();  
    const StyledTextEditorMenuOptions& GetMenuOptions() const;
    // The default filename to use when creating a new editor
    wxString GetDefaultFileName() const;
    // The default and (updated by filedialog) last path for the the load/save dialog
    wxString GetDefaultFilePath() const;
    // The default extensions to use in the load/save dialog
    wxString GetDefaultFileExtensions() const;
    // Get the prefs/styles/langs to use in the editors (may be !Ok())
    StyledTextEditorPrefs&  GetEditorPrefs() const;
    StyledTextEditorStyles& GetEditorStyles() const;
    StyledTextEditorLangs&  GetEditorLangs() const;
    // Get the menu manager used to create the menu's (may be NULL)
    StyledTextEditorMenuManager* GetMenuManager() const;
    // Get the wxMenuBar to be updated (or NULL for none)
    wxMenuBar* GetMenuBar() const;
    // Get the toolbar to be updated (or NULL for none)
    wxToolBar* GetToolBar() const;

    bool HasEditorOption(long opt) const   { return (opt & GetEditorOptions()) != 0; }
    bool HasSplitterOption(long opt) const { return (opt & GetSplitterOptions()) != 0; }
    bool HasNotebookOption(long opt) const { return (opt & GetNotebookOptions()) != 0; }
    bool HasFrameOption(long opt) const    { return (opt & GetFrameOptions()) != 0; }

    void SetEditorOption( long opt, bool val )   { SetEditorOptions(SetBits(GetEditorOptions(), opt, val)); }
    void SetSplitterOption( long opt, bool val ) { SetSplitterOptions(SetBits(GetSplitterOptions(), opt, val)); }
    void SetNotebookOption( long opt, bool val ) { SetNotebookOptions(SetBits(GetNotebookOptions(), opt, val)); }
    void SetFrameOption( long opt, bool val )    { SetFrameOptions(SetBits(GetFrameOptions(), opt, val)); }
    
    void SetEditorOptions( long editOptions );
    void SetSplitterOptions( long splitterOptions );
    void SetNotebookOptions( long notebookOptions );
    void SetFrameOptions( long frameOptions );
    void SetMenuOptions( const StyledTextEditorMenuOptions& menuOptions );
    void SetDefaultFileName( const wxString& fileName );
    void SetDefaultFilePath( const wxString& filePath );
    void SetDefaultFileExtensions( const wxString& fileExt );
    void SetEditorPrefs(const StyledTextEditorPrefs& prefs);
    void SetEditorStyles(const StyledTextEditorStyles& styles);
    void SetEditorLangs(const StyledTextEditorLangs& langs);
    // Ref the global prefs/styles/langs see StyledTextEditor::GetGlobalEditorXXX
    void SetUseGlobalPrefsStylesLangs();
    // Set a "new" menu manager to use, if !is_static it'll be deleted, NULL for none
    void SetMenuManager(StyledTextEditorMenuManager* steMM, bool is_static);
    void SetMenuBar(wxMenuBar* menuBar);
    void SetToolBar(wxToolBar* toolBar);
    
    // operators
    StyledTextEditorOptions& operator = (const StyledTextEditorOptions& steOpts)
    {
        if ( (*this) != steOpts )
            Ref(steOpts);
        return *this;
    }

    bool operator == (const StyledTextEditorOptions& steOpts) const
        { return m_refData == steOpts.m_refData; }
    bool operator != (const StyledTextEditorOptions& steOpts) const
        { return m_refData != steOpts.m_refData; }       

    // implementation
    long SetBits(long value, long bit, bool set) { return set ? value | bit : (value & (~bit)); }
};

//-----------------------------------------------------------------------------
// StyledTextEditorMenuManager - a holding place for menu generating code
//
// Get's rid of static members of StyledTextEditor since the Frame
//  creates virtually identical menus as the editor's popup menu.
//-----------------------------------------------------------------------------

class StyledTextEditorMenuManager
{
public:
    StyledTextEditorMenuManager() : m_enabledEditorItems(TRUE) {}
    virtual ~StyledTextEditorMenuManager() {}
    
    // Create a menu, if menu != NULL then append the items, else create a new
    // menu. You must delete the returned menu or attach it to a menubar.
    // returns NULL (if NULL input menu) if no items are added, check for this
    virtual wxMenu* CreatePopupMenu(const StyledTextEditorMenuOptions& menuOptions, 
                                    wxMenu *menu = NULL) const;
    // Create or add items to a menu appropriate for the splitter window's sash
    //   you must delete or attach the menu to a menubar when done
    virtual wxMenu* CreateSplitterPopupMenu(long menu_types = STE_MENU_WINDOW_SPLIT, 
                                            wxMenu *menu = NULL) const;
    // Create or add items to a menu appropriate for the notebook's tabs
    //   you must delete or attach the menu to a menubar when done
    virtual wxMenu* CreateNotebookPopupMenu(wxMenu *menu = NULL) const;

    // Create a menubar for a wxFrame, menuBar may be null to create a new one
    //  the options will append the menus as necessary
    //  style is the wxMenuBar style if it needs to be created 
    //   you must delete or attach the menu to a wxFrame when done
    virtual wxMenuBar* CreateFrameMenuBar(const StyledTextEditorMenuOptions& menuOptions, 
                                          wxMenuBar *menuBar = NULL, int style = 0) const;
    // fill the toolbar with items, the toolBar must not be NULL
    virtual void CreateToolBar(long tool_types, wxToolBar *toolBar) const;

    // All of these create and/or append items to the menu
    // returns NULL (if NULL input menu) if no items are added, check for this
    
    // Create menu items where menu_types = enum STE_FileMenuType
    virtual wxMenu* CreateFileMenu(long menu_types = STE_MENU_FILE, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_EditMenuType
    virtual wxMenu* CreateEditMenu(long menu_types = STE_MENU_EDIT, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_ToolsMenuType
    virtual wxMenu* CreateToolsMenu(long menu_types = STE_MENU_TOOLS, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_ViewMenuType
    virtual wxMenu* CreateViewMenu(long menu_types = STE_MENU_VIEW, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_BookmarkMenuType
    virtual wxMenu* CreateBookmarkMenu(long menu_types = STE_MENU_BOOKMARK, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_PrefMenuType
    virtual wxMenu* CreatePreferenceMenu(long menu_types = STE_MENU_PREFS, wxMenu *menu = NULL) const;
    // Create menu items where menu_types = enum STE_WindowMenuType
    virtual wxMenu* CreateWindowMenu(long menu_types = STE_MENU_WINDOW, wxMenu *menu = NULL) const;

    // delete an item in the menu, if clean_sep delete any extra separators
    //   use this to customize the popupmenu even more than than what you
    //   can do with CreatePopupMenu
    void DestroyMenuItem(wxMenu *menu, int menu_id, bool clean_sep=TRUE) const;

    // create a new wxMenuItem for the menu with a bitmap in a single line, 
    //  doesn't attach to menu, use menu->Append/Insert(stemenumanager.MenuItem(menu, ...));
    wxMenuItem *MenuItem(wxMenu *menu, wxWindowID win_id, 
                         const wxString &text, 
                         const wxString &help = wxEmptyString, 
                         wxItemKind kind = wxITEM_NORMAL, 
                         const wxBitmap &bitmap = wxNullBitmap) const;

    // Add items from a wxMenu and/or wxMenuBar (either can be NULL) to a 
    //  wxArrayPtrVoid array of wxAcceleratorEntries. 
    //  Returns true if any were added.
    //  You must delete the entries when done with them
    bool GetAcceleratorEntries(const wxMenu* menu, const wxMenuBar* menuBar, 
                               wxArrayPtrVoid& entries) const;
    // Create an wxAcceleratorTable from array of wxAcceleratorEntries
    wxAcceleratorTable CreateAcceleratorTable(wxArrayPtrVoid& entries);
    // Create an wxAcceleratorTable from a wxMenu and/or wxMenuBar
    wxAcceleratorTable CreateAcceleratorTable(const wxMenu* menu, const wxMenuBar* menuBar);

    // enable/disable all items that are associated with the editor.
    //  for example, if the notebook has no pages call with enable FALSE
    virtual void EnableEditorItems(bool enable, wxMenu *menu, 
                                   wxMenuBar *menuBar, wxToolBar *toolBar);
    // remembers last value of the call to EnableEditorItems (initially TRUE)
    bool HasEnabledEditorItems() const { return m_enabledEditorItems; }

    // Fail-safe ways to enable menu/tool items, returns sucess
    // menu, menuBar, and/or toolBar can be NULL, ids don't have to exist
    static bool DoEnableItem(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar, 
                             wxWindowID menu_id, bool val);
    static bool DoCheckItem(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar, 
                            wxWindowID menu_id, bool val);
    static bool DoSetTextItem(wxMenu *menu, wxMenuBar *menuBar, 
                              wxWindowID menu_id, const wxString &val);       
    static bool DoEnableMenuItem(wxMenu *menu, wxWindowID menu_id, bool val);
    static bool DoCheckMenuItem(wxMenu *menu, wxWindowID menu_id, bool val);
    static bool DoSetTextMenuItem(wxMenu *menu, wxWindowID menu_id, const wxString &val);    
    static bool DoEnableMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, bool val);
    static bool DoCheckMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, bool val);
    static bool DoSetTextMenuBarItem(wxMenuBar *menuBar, wxWindowID menu_id, const wxString &val);    
    static bool DoEnableToolBarTool(wxToolBar *toolBar, wxWindowID tool_id, bool val);
    static bool DoToggleToolBarTool(wxToolBar *toolBar, wxWindowID tool_id, bool val);
    
    // implementation
    bool m_enabledEditorItems;
};

//-----------------------------------------------------------------------------
// StyledTextEditorRefData - ref counted data to share with refed editors
//-----------------------------------------------------------------------------
class StyledTextEditorRefData : public wxObjectRefData
{
public:
    StyledTextEditorRefData();
    virtual ~StyledTextEditorRefData();

    // Find/Add/Remove editors that share this data
    int GetEditorCount() const { return m_editors.GetCount(); }
    bool HasEditor(StyledTextEditor* editor) const { return FindEditor(editor) != wxNOT_FOUND; }
    int FindEditor(StyledTextEditor* editor) const { return m_editors.Index(editor); }
    StyledTextEditor *GetEditor(int n) const { return (StyledTextEditor*)m_editors.Item(n); }
    void AddEditor(StyledTextEditor* editor) { if (!HasEditor(editor)) m_editors.Add(editor); }
    void RemoveEditor(StyledTextEditor* editor) { int n = FindEditor(editor);
                                                  if (n != wxNOT_FOUND)
                                                      m_editors.RemoveAt(n); }

    wxArrayPtrVoid m_editors; // editors that share this data
    
    wxString   m_fileName;
    wxDateTime m_modifiedTime;

    wxMenu    *m_popupMenu;
    bool       m_popupMenu_static;

    int        m_languageId;

    StyledTextEditorOptions m_options;
    // we have our own copy of prefs/styles/langs in addition to options
    // ref counted so they're small, but also so that we can detach an editor
    StyledTextEditorPrefs  m_stePrefs;
    StyledTextEditorStyles m_steStyles;
    StyledTextEditorLangs  m_steLangs;   
};

//-----------------------------------------------------------------------------
// StyledTextEditor
//-----------------------------------------------------------------------------

class StyledTextEditor : public wxStyledTextCtrl
{
public :

    // wxStyledTextCtrl doesn't have Create method in 2.4.x
#if wxMINOR_VERSION > 4  
    StyledTextEditor() : wxStyledTextCtrl() { Init(); } 
#endif // wxMINOR_VERSION > 4 

    StyledTextEditor(wxWindow *parent, wxWindowID id,
                     const wxPoint& pos = wxDefaultPosition,
                     const wxSize& size = wxDefaultSize,
                     long style = 0, // wxStyledTextCtrl ors this with defaults
                     const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                     const wxString& name = wxT("StyledTextEditor"));

    // This is not bool since wxStyledTextCtrl isn't bool
    void Create( wxWindow *parent, wxWindowID id,
                 const wxPoint& pos = wxDefaultPosition,
                 const wxSize& size = wxDefaultSize, 
                 long style = 0, // wxStyledTextCtrl ors this with defaults
                 const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                 const wxString& name = wxT("StyledTextEditor"));

    virtual ~StyledTextEditor();

    // Intercept wxWindow::Destroy to help shut us down (kill errant focus evts)
    virtual bool Destroy();    
    // ************************************************************************
    // IMPORTANT! In your wxApp::OnExit or wxFrame's EVT_CLOSE handler
    // make sure you call this to ensure that any extraneous focus events
    // are blocked. GTK 2.0 for example sends them, MSW has been known to do it
    // as well (but that was for a different control)
    void ShutDown();
    // ************************************************************************

    enum MarginType                               // predefined margin types
    {
        marginNumber = 0,
        marginMarker,
        marginFold
    };

    enum BookmarkMarkerType
    {
        bookmarkMarker = 1
    };
    
    // ------------------------------------------------------------------------
    // wxTextCtrl methods
    void AppendText(const wxString &text) { AddText(text); GotoPos(GetLength()); }
    bool CanCopy()                        { return GetSelectionEnd() != GetSelectionStart(); }
    bool CanCut()                         { return CanCopy() && !GetReadOnly(); }
    
    // FIXME gtk runs evt loop during can paste check causing a crash in 
    //   scintilla's drawing code, for now let's just assume you can always paste
#ifdef __WXGTK__    
    bool CanPaste() { return TRUE; } 
#endif // __WXGTK__
    
    // void Clear() { ClearAll(); } // wxSTC uses Clear to clear selection
    void DiscardEdits()                   { SetSavePoint(); }
    int GetInsertionPoint()               { return GetCurrentPos(); }
    int GetLineLength(int iLine)          { return LineLength(iLine); }
    wxString GetLineText(int line)        { return GetLine(line); }
    long GetNumberOfLines()               { return GetLineCount(); }
    void GetSelection(long *iStart, long *iEnd) { int s=0,e=0; wxStyledTextCtrl::GetSelection(&s, &e); if (iStart) *iStart=s; if (iEnd) *iEnd=e; }
    wxString GetValue()                   { return GetText(); }
    bool IsModified()                     { return GetModify(); }
    void SetInsertionPoint(int pos)       { GotoPos(pos); }
    void SetInsertionPointEnd()           { SetInsertionPoint(GetLength()); }
    void ShowPosition(int pos)            { GotoPos(pos); }
    void WriteText(const wxString &text)  { InsertText(GetCurrentPos(), text); SetCurrentPos(GetCurrentPos() + text.Len()); }
    long XYToPosition(long x, long y)     { return x + PositionFromLine(y); }
    // Remove this section of text between markers
    void Remove(int iStart, int iEnd)     { SetSelection(iStart, iEnd); ReplaceSelection(wxEmptyString); }

    // Get the row/col representation of the position
    bool PositionToXY(long pos, long *x, long *y);

    // ------------------------------------------------------------------------    
    // Convenience functions - other useful functions
    
    void GotoStartOfCurrentLine() { GotoLine(LineFromPosition(GetInsertionPoint())); }

    // Get the number of words, counts words as contiguous isalnum 
    int GetWordCount();
    // Get the EOL count for each EOL type (also tabs), each and all types can be NULL
    void GetEOLCount(int *crlf, int *cr, int *lf, int *tabs = NULL);

    // Expand or collapse all the folds in the document
    void ExpandAllFolds(bool expand);
    
    // Set the indentation of a line or set of lines, width is usually GetIndent()
    // if top_line == bottom_line == -1 then use top/bottom of selection or cursor line
    void SetIndentation(int width, int top_line = -1, int bottom_line = -1);

    // Convert tab characters to spaces uses GetTabWidth for # spaces to use
    //  if to_spaces then tabs to spaces else spaces to tabs
    //  if start_pos == end_pos == -1 use current selection or if none whole document
    //  if start_pos == end_pos do whole document
    void ConvertTabsToSpaces(bool to_spaces, int start_pos = -1, int end_pos = -1);
    // Remove all trailing spaces and tabs from the document
    bool RemoveTrailingWhitespace();
    // Remove chars before and after the position until char not in remove found
    //  only works on a single line, if pos == -1 then use GetCurrentPos()
    bool RemoveCharsAroundPos(int pos = -1, const wxString& remove = wxT(" \t"));
    
    // Show a convert EOL dialog to allow the user to select one
    bool ShowConvertEOLModeDialog();
    
    // Show a dialog to allow the user to select a text size zoom to use
    bool ShowSetZoomDialog();

    // Simple dialog to goto a particular line in the text
    bool ShowGotoLineDialog();

    // ------------------------------------------------------------------------    
    // Load/Save methods
    
    // Can/Should this document be saved (has filename and is modified)
    bool CanSave() { return GetModify() && !GetFileName().IsEmpty(); }
    
    // Load a file, if filename is wxEmptyString then use wxFileSelector
    //   if using wxFileSelector then if extensions is wxEmptyString use
    //   GetDefaultFileExtensions() else the ones supplied
    virtual bool LoadFile( const wxString &filename = wxEmptyString,
                           const wxString &extensions = wxEmptyString );
    // Save current file, if use_dialog or GetFileName() is empty use wxFileSelector
    virtual bool SaveFile( bool use_dialog = TRUE, 
                           const wxString &extensions = wxEmptyString );
    // clear everything to a blank page
    //   if title is empty then pop up a dialog to ask the user what name to use
    virtual bool NewFile(const wxString &title = wxEmptyString);
    // If IsModified show a message box asking if the user wants to save the file
    //   returns wxYES, wxNO, wxCANCEL, if the users does wxYES then file is
    //   automatically saved if save_file, wxCANCEL implies that the user wants 
    //   to continue editing
    //   note: not good to call in destructor since frame may be hidden, 
    //         use EVT_CLOSE in frame before hiding frame
    int QuerySaveIfModified(bool save_file);

    // Get/Set the current filename, including path
    wxString GetFileName() const;
    void SetFileName(const wxString &fileName, bool send_event=FALSE);

    // Get/Set the default filename used on creation "untitled.txt"
    wxString GetDefaultFileName() const { return GetOptions().GetDefaultFileName(); }
    void SetDefaultFileName(const wxString &fileName) { GetOptions().SetDefaultFileName(fileName); }
    // Get/Set the default file extensions to use in the open/save dialogs
    wxString GetDefaultFileExtensions() const { return GetOptions().GetDefaultFileExtensions(); }
    void SetDefaultFileExtensions(const wxString &extensions) { GetOptions().SetDefaultFileExtensions(extensions); }
    // Get/Set the default path to load/save documents from in the file dialog
    //   this is updated every time a file is loaded or saved to bring the 
    //   filedialog back to that location
    wxString GetDefaultPath() const { return GetOptions().GetDefaultFilePath(); }
    void SetDefaultPath(const wxString &path) { GetOptions().SetDefaultFilePath(path); }
    
    // if there's a valid filename, return FALSE if it's modification time is before the current doc's
    //   if show_reload_dialog then ask user if they want to reload
    //   if yes then the file is reloaded else modified time is set to an 
    //   invalid time so that the user won't be asked again
    bool IsAlteredOnDisk(bool show_reload_dialog);
    // Get/Set the last modification time of the file on the disk (internal use)
    //   doesn't read/write to/from disk
    void SetFileModificationTime(const wxDateTime &dt);
    wxDateTime GetFileModificationTime() const;

    // ------------------------------------------------------------------------    
    // Find/Replace methods
    
    // A note about the find dialog system.
    // 
    // When you create a find/replace dialog this checks if the grandparent is
    // a StyledTextNotebook and uses that as a parent. Else, if the parent is
    // a StyledTextSplitter then use that as a parent to avoid this being 2nd
    // window and user unsplits. Finally this is used as a parent.
    // 
    // Find/Replace events from the dialog are sent to the parent (see above).
    // If in a  notebook and STE_FR_ALLDOCS is set the notebook handles the event 
    // and switches pages automatically to find the next occurance, else the 
    // current editor handles the event. If the splitter is the parent, it does
    // nothing and passes the event to the current editor.
    //
    // ShowFindReplaceDialog(true...) will Destroy a previously made dialog by
    // checking if a window exists with the name 
    // StyledTextEditorFindReplaceDialogNameStr and create a new one.
    
    // Find the string using the flags (see STEFindReplaceFlags)
    //   start_pos is the starting position, -1 uses GetCursorPos()
    //   if flags = -1 uses GetFindFlags()
    //   hilight selects the text
    //   returns starting position of the found string
    int FindString(const wxString &findString, int start_pos = -1, 
                   int flags = -1, bool hilight = TRUE);
    // Replace all occurances of the find string with the replace string
    //   if flags = -1 uses GetFindFlags()
    //   returns the number of replacements
    int ReplaceAllStrings(const wxString &findString, 
                          const wxString &replaceString, int flags = -1);
    // Finds all occurances of the string and returns their starting positions
    //   if flags = -1 uses GetFindFlags()
    //   returns the starting position of each found string in an array
    wxArrayInt FindAllStrings(const wxString &findString, int flags = -1); 
    
    // if show then show it, else hide it, if find then find dialog, else replace dialog
    void ShowFindReplaceDialog(bool show, bool find = TRUE);

    // Get the global find replace data used for all editors
    static StyledTextEditorFindReplaceData *GetFindReplaceData();
    // Get the current string to find
    wxString GetFindString() const { return GetFindReplaceData()->GetFindString(); }
    // Get the current replace string
    wxString GetReplaceString() const { return GetFindReplaceData()->GetReplaceString(); }
    // set the current string to find, only sends wxEVT_STE_CANFIND_CHANGED if value changes
    void SetFindString(const wxString &str, bool send_evt = FALSE);
    // Get the flags used to find a string
    int GetFindFlags() const { return GetFindReplaceData()->GetFlags(); }
    // set the current find flags, only sends wxEVT_STE_CANFIND_CHANGED if flags change
    void SetFindFlags(long flags, bool send_evt = FALSE);
    // get the direction of search
    bool GetFindDown() const { return (GetFindFlags() & wxFR_DOWN) != 0; }
    // FALSE if the last search failed and the flags or findstr hasn't changed
    bool CanFind() const { return HasState(STE_CANFIND); }
    // reset the canfind variable in case you change something else
    void SetCanFind(bool can_find) { SetStateSingle(STE_CANFIND, can_find); }

    // ------------------------------------------------------------------------    
    // Set/ClearIndicator methods
    
    // Indicate a section of text starting at pos to len, of indic type wxSTC_INDIC(0,1,2)_MASK
    void SetIndicator(int pos, int len, int indic);
    // Indicates all strings using indic type wxSTC_INDIC(0,1,2)_MASK
    //   if str = wxEmptyString use GetFindString(), if flags = -1 use GetFindFlags()|STE_FR_WHOLEDOC
    bool IndicateAllStrings(const wxString &str=wxEmptyString, int flags = -1, int indic=wxSTC_INDIC0_MASK); 
    // clear a single character of indicated text of indic type wxSTC_INDIC(0,1,2)_MASK or -1 for all
    bool ClearIndicator(int pos, int indic = wxSTC_INDIC0_MASK);
    // clear an indicator starting at any position within the indicated text of 
    //   indic type wxSTC_INDIC(0,1,2)_MASK or -1 for all
    //   returns position after last indicated text or -1 if nothing done
    int ClearIndication(int pos, int indic = wxSTC_INDIC0_MASK);
    // clears all the indicators of type wxSTC_INDIC(0,1,2)_MASK or -1 for all
    void ClearAllIndicators(int indic = -1);

    // ------------------------------------------------------------------------    
    // Printing methods

    // Show the wxWidgets print dialog
    bool ShowPrintDialog();
    // Show the wxWidgets print preview dialog
    bool ShowPrintPreviewDialog();
    // Show the wxWidgets printer setup dialog (papersize, orientation...)
    bool ShowPrintSetupDialog();
    // Show the wxWidgets print page setup dialog (papersize, margins...)
    bool ShowPrintPageSetupDialog();
    // Show a STC specific options dialog (Wrapmode, magnification, colourmode)
    bool ShowPrintOptionsDialog();

    // ------------------------------------------------------------------------    
    // Menu/MenuBar/Toolbar management

    // Create a generic popup menu to use, replace the original SetPopupMenu(CreatePop...
    //   these are also used to initially create the menu,
    //   later calls to SetEditorOptions with changes to these are ignored
    //   the input menu will have the items appended to it or a new one created if NULL
    //   you must delete the returned menu or call SetPopupMenu(menu, FALSE)
    wxMenu *CreatePopupMenu(const StyledTextEditorMenuOptions& menuOptions, wxMenu *menu=NULL);
    // This is the right click popup menu - may be NULL if not created or set
    wxMenu *GetPopupMenu() const;
    // Set the popup menu to use, if !is_static then it'll be deleted in destructor
    //   if you don't want a popup menu at all set it to NULL
    void SetPopupMenu(wxMenu *menu, bool is_static);
    // Get/Set a MenuBar to be updated as necessary, doesn't take ownership of it
    wxMenuBar *GetMenuBar() const { return GetOptions().GetMenuBar(); }
    void SetMenuBar(wxMenuBar *menuBar) { GetOptions().SetMenuBar(menuBar); }
    // Get/Set a ToolBar to to be updated as necessary, doesn't take ownership of it
    wxToolBar *GetToolBar() const { return GetOptions().GetToolBar(); }
    void SetToolBar(wxToolBar *toolBar) { GetOptions().SetToolBar(toolBar); }
    
    // en/disables menu items : wxID_CUT/COPY/PASTE/UNDO/REDO...
    //   These are for enabling ALL the various items and if SetMenuBar/ToolBar
    //   is called then these only need to be called when different editors have focus
    //   such as when a wxNotebook page changes.
    virtual void UpdateMenuItems(wxMenu *menu);
    // Same as UpdateMenuItems, if menuBar=NULL uses GetMenuBar as the menuBar
    virtual void UpdateMenuBarItems(wxMenuBar *menuBar=NULL);
    // Same as UpdateMenuBarItems, if toolBar=NULL uses GetToolBar as the toolBar
    virtual void UpdateToolBarTools(wxToolBar *toolBar=NULL);
    // Update all the known items for a menu, menubar, toolbar, if they're NULL
    //  then they're not updated 
    virtual void UpdateItems(wxMenu *menu=NULL, wxMenuBar *menuBar=NULL, wxToolBar *toolBar=NULL);
                             
        
    // Get a HTML representation of the text, w/ styles
    //  code originally from wxHatch by Chris Elliott
    wxString RenderAsHTML();

    // GetEditorOptions, use this to change editor option values
    const StyledTextEditorOptions& GetOptions() const;
    StyledTextEditorOptions& GetOptions();
    // Set the options, the options will now be refed copies of the ones you send
    // in. This can be used to detach the options for a particular editor from
    // the rest of them.
    void SetOptions(const StyledTextEditorOptions& options);

    // goes through each StyledTextEditorPrefs/Styles/Langs and loads/saves the config    
    void LoadConfig( wxConfigBase &config, 
                     const wxString& configRoot = wxT("/StyledTextEditor"));
    void SaveConfig( wxConfigBase &config, 
                     const wxString& configRoot = wxT("/StyledTextEditor")) const;
    
    // Setup colouring and lexing based on StyledTextEditorLangs type
    bool SetLanguage(int lang);
    bool SetLanguage(const wxString &filename);
    int GetLanguageId() const; // index into StyledTextEditorLangs
    
    // ------------------------------------------------------------------------
    // Editor preferences, styles, languages
    //   
    // There are global versions that meny editors can share and they're ref
    // counted so you don't need to keep any local versions around.
    // You should use the globals in at least one editor to not let them go 
    // to waste. There's nothing special about them, it's just that if you're 
    // bothering to use this class you'll probably want at least one of each.
    //
    // example usage :
    //    editor->RegisterPreferences(StyledTextEditorPrefs()); // no prefs
    //
    //    StyledTextEditorPrefs myPrefs(TRUE);           // create on stack 
    //    myPrefs.SetPrefBool(STE_PREF_VIEWEOL, TRUE);   // adjust as necessary
    //    editor->RegisterPreferences(myPrefs);          // assign to editor
    
    // register this editor to use these preferences
    //   the default is to use the static global GetGlobalEditorPrefs()
    //   set prefs = NULL to not use any preferences
    void RegisterPrefs(const StyledTextEditorPrefs& prefs);
    const StyledTextEditorPrefs& GetEditorPrefs() const;
    StyledTextEditorPrefs& GetEditorPrefs();
    // An instance of the editor preferences for many editors to share
    //   Use this in at least one editor to not let it go to waste.
    static StyledTextEditorPrefs& GetGlobalEditorPrefs();
    
    // register this editor to use these styles
    //   the default is to use the static global GetGlobalEditorStyles()
    //   set styles = NULL to not use any styles
    void RegisterStyles(const StyledTextEditorStyles& styles);
    const StyledTextEditorStyles& GetEditorStyles() const;
    StyledTextEditorStyles& GetEditorStyles();
    // An instance of the editor preferences for many editors to share
    //   Use this in at least one editor to not let it go to waste.
    static StyledTextEditorStyles& GetGlobalEditorStyles();

    // register this editor to use these languages
    //   the default is to use the static global GetGlobalEditorLangs()
    //   set langs = NULL to not use any languages
    void RegisterLangs(const StyledTextEditorLangs& langs);
    const StyledTextEditorLangs& GetEditorLangs() const;
    StyledTextEditorLangs& GetEditorLangs();
    // An instance of the editor languages for many editors to share
    //   Use this in at least one editor to not let it go to waste.
    static StyledTextEditorLangs& GetGlobalEditorLangs();
    
    // ------------------------------------------------------------------------
    // Get the ref counted data for the editor (ref counted for splitting)
    //  The ref data is ALWAYS expected to exist, do NOT call wxObject::UnRef
    
    StyledTextEditorRefData* GetSTERefData() const { return (StyledTextEditorRefData*)GetRefData(); }
    
    // ------------------------------------------------------------------------
    // implementation
    void OnKeyDown(wxKeyEvent& event);

    void OnRightUp(wxMouseEvent &event);
    void OnMenu(wxCommandEvent &event);
    // handle menu events of known types, returns sucess, FALSE for unknown id
    virtual bool HandleMenuEvent(wxCommandEvent &event);
    void OnFindDialog(wxFindDialogEvent& event);
    // handle the find dialog event 
    virtual void HandleFindDialogEvent(wxFindDialogEvent& event);

    void OnSTCUpdateUI(wxStyledTextEvent &event);
    void OnSTCCharAdded(wxStyledTextEvent &event);
    void OnSTCMarginClick(wxStyledTextEvent &event);
    void OnSetFocus(wxFocusEvent &event);
    void OnSTEState(StyledTextEditorEvent &event);
    void OnSTEFocus(StyledTextEditorEvent &event);
    void OnEraseBackground(wxEraseEvent &event) { event.Skip(FALSE); }
    void OnMouseWheel( wxMouseEvent& event ); // FIXME - only for wxGTK 2.0
    
    // Update all the CanSave, CanXXX functions to see if they've changed and
    //   and send appropriate events as to what has changed for updating UI
    //   this is called in OnSTCUpdateUI, but Saving doesn't generate an event
    //   but CanSave becomes FALSE. Make sure to call this in odd cases like this.
    //   if send_event is FALSE don't send events just update internal values
    void UpdateCanDo(bool send_event);
    
    // Get/Set combinations STE_StateType 
    long GetState() const;
    void SetState(long state);
    bool HasState(long ste_statetype) const { return (GetState() & ste_statetype) != 0; }
    void SetStateSingle(long state, bool set) { if (set) SetState(GetState() | state); else SetState(GetState() & ~state); }
    
    // These are not currently used
    int IsLinePreprocessorCondition(const wxString &line);
    bool FindMatchingPreprocessorCondition(int &curLine, int direction,              
                                           int condEnd1, int condEnd2);
    bool FindMatchingPreprocCondPosition(bool isForward, int &mppcAtCaret,int &mppcMatch);
    
    // for brace matching and highlighting other brace
    bool DoFindMatchingBracePosition(int &braceAtCaret, int &braceOpposite, bool sloppy);
    void DoBraceMatch();
    
    // For forcing col width
    void ForceColWidth();
    // if the line length is < col and it's marked for wrapping then wrap
    bool WrapLine(int line, int col);
    
    // Note for a wxEVT_STE_STATE_CHANGED event evt_int is the changed state and
    //   extra_long is the state values. Otherwise they are for the wxCommandEvent
    bool SendEvent(wxEventType eventType, int evt_int = 0, long extra_long = 0,
                   const wxString &evtStr = wxEmptyString );

    // If this editor is going to use a Refed document, run this after construction
    //  to have this mirror the original StyledTextEditor, origEditor isn't modified
    virtual void RefEditor(StyledTextEditor *origEditor);
    
protected:
    bool m_sendEvents;
    bool m_activating;
    long m_state; 

private:
    void Init();
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(StyledTextEditor)
};

//-----------------------------------------------------------------------------
// StyledTextSplitter - allows for two different views of the same doc
//                      the first editor is always valid
// 
//                      do not call wxSplitterWindow::Unsplit/Split methods
//                      as this control has it's own customized methods
//
// note: having the STC in another window seems to solve this problem when switching notebook pages
// Gtk-CRITICAL **: file gtkstyle.c: line 2308 (gtk_default_draw_flat_box): assertion `window != NULL' failed.
// Gdk-CRITICAL **: file gdkgc.c: line 713 (gdk_gc_set_clip_region): assertion `gc != NULL' failed.
//-----------------------------------------------------------------------------
class StyledTextSplitter : public wxSplitterWindow
{
public:    
    StyledTextSplitter() : wxSplitterWindow() { Init(); }
    StyledTextSplitter( wxWindow *parent, wxWindowID id = wxID_ANY,
                        const wxPoint& pos = wxDefaultPosition,
                        const wxSize& size = wxDefaultSize,
                        long style = wxSP_3D,
                        const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                        const wxString& name = wxT("StyledTextSplitter") )
    {
        Init();
        Create(parent, id, pos, size, style, options, name);
    }

    virtual ~StyledTextSplitter();

    bool Create( wxWindow *parent, wxWindowID id = wxID_ANY,
                 const wxPoint& pos = wxDefaultPosition,
                 const wxSize& size = wxDefaultSize,
                 long style = wxSP_3D,
                 const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                 const wxString& name = wxT("StyledTextSplitter"));

    virtual bool Destroy();    
    void ShutDown();
    
    // Set the editor to use for the splitter, use STS_NO_EDITOR as option 
    // and add one just after creation. Will delete old editor if necessary.
    // You must make this this parent of the editor.
    void Initialize(StyledTextEditor* editor);
    
    // Get the editor that last had the focus or editor 1, always valid
    StyledTextEditor *GetEditor();
    // Get a pointer to the first (left or top) editor, always valid
    StyledTextEditor *GetEditor1() const { return m_editorOne; }
    // Get a pointer to the second (right or bottom) editor, NULL when unsplit
    StyledTextEditor *GetEditor2() const { return m_editorTwo; }
    
    // Use these methods to control splitting/unsplitting NOT wxSplitterWindow's
    // They handle resplitting and switching orientation so you don't need to 
    // unsplit before changing orientation
    virtual bool SplitVertically(int pos = 0)   { return DoSplit(wxSPLIT_VERTICAL, pos); }
    virtual bool SplitHorizontally(int pos = 0) { return DoSplit(wxSPLIT_HORIZONTAL, pos); }
    virtual bool Unsplit() { return wxSplitterWindow::Unsplit(m_editorTwo); }

    // Create a right click menu on the tabs, you must attach it with SetPopupMenu
    //   or delete it when done.
    wxMenu *CreatePopupMenu();
    // Get the right-click popup menu
    wxMenu* GetPopupMenu() const { return m_popupMenu; }
    // Set the popup menu to use on right-click on tabs
    void SetPopupMenu(wxMenu *menu, bool is_static);
    // Get/Set a menuBar to be updated at necessary
    wxMenuBar* GetMenuBar() const { return GetOptions().GetMenuBar(); }
    void SetMenuBar(wxMenuBar *menuBar) { GetOptions().SetMenuBar(menuBar); }
    // Get/Set a toolbar to to be updated as necessary
    wxToolBar *GetToolBar() const { return GetOptions().GetToolBar(); }
    void SetToolBar(wxToolBar *toolBar) { GetOptions().SetToolBar(toolBar); }
    
    // Update the menu items
    virtual void UpdateMenuItems(wxMenu *menu);
    // Same as UpdateMenuItems, if menuBar=NULL uses GetMenuBar as the menuBar
    virtual void UpdateMenuBarItems(wxMenuBar *menuBar=NULL);
    // Same as UpdateMenuBarItems, if toolBar=NULL uses GetToolBar as the toolBar
    virtual void UpdateToolBarTools(wxToolBar *toolBar=NULL);
    // Update popupmenu, menubar, toolbar if any
    virtual void UpdateItems(wxMenu *menu=NULL, wxMenuBar *menuBar=NULL, wxToolBar *toolBar=NULL);
    
    // GetEditorOptions, use this to change editor option values
    const StyledTextEditorOptions& GetOptions() const { return m_options; }
    StyledTextEditorOptions& GetOptions() { return m_options; }
    // Set the options, the options will now be refed copies of the ones you send
    // in. This can be used to detach the options for a particular editor from
    // the rest of them.
    void SetOptions(const StyledTextEditorOptions& options) { m_options = options; }

    // implementation
    StyledTextEditor *CreateEditor(wxWindowID id = wxID_ANY);

    virtual void OnUnsplit( wxWindow *removed );
    
    bool DoSplit(wxSplitMode mode, int sashPosition);
    
    void OnMenu(wxCommandEvent &event);
    virtual bool HandleMenuEvent(wxCommandEvent &event);

    void OnSTEFocus(StyledTextEditorEvent &event);
    void OnRightUp(wxMouseEvent &event);
    
    void OnFindDialog(wxFindDialogEvent &event);
    
protected:
    StyledTextEditorOptions m_options;
    bool m_is_resplitting;
    bool m_focus_one;
    StyledTextEditor *m_editorOne;    
    StyledTextEditor *m_editorTwo;    
    wxMenu* m_popupMenu;
    bool m_popupMenu_static;
    
private:
    void Init();
    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(StyledTextSplitter)    
};

//-----------------------------------------------------------------------------
// StyledTextNotebook - a wxNotebook of StyledTextSplitters
//                      updates the tab names and can keep them sorted
//                      provides a menu to add, close, goto, save, pages
//-----------------------------------------------------------------------------

class StyledTextNotebook : public wxNotebook
{
public:
    StyledTextNotebook() : wxNotebook() { Init(); }
    StyledTextNotebook( wxWindow *parent, wxWindowID id,
                        const wxPoint& pos = wxDefaultPosition,
                        const wxSize& size = wxDefaultSize,
                        long style = wxCLIP_CHILDREN,
                        const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                        const wxString& name = wxT("StyledTextNotebook") )
                        : wxNotebook()
    {
        Init();
        Create( parent, id, pos, size, style, options, name );
    }

    virtual ~StyledTextNotebook();

    virtual bool Destroy();    
    void ShutDown();
    
    bool Create( wxWindow *parent, wxWindowID id,
                 const wxPoint& pos = wxDefaultPosition,
                 const wxSize& size = wxDefaultSize,
                 long style = wxCLIP_CHILDREN,
                 const StyledTextEditorOptions& options = StyledTextEditorOptions(),
                 const wxString& name = wxT("StyledTextNotebook") );   
    
    // Get the editor at the page (last focused), if -1 then get the current editor, else NULL
    StyledTextEditor *GetEditor(int page = -1);
    // Get the splitter at this page, if -1 then get current splitter, else NULL
    StyledTextSplitter *GetSplitter( int page = -1);

    // Find the page that this editor is in or -1 for none
    int FindEditorPage(StyledTextEditor *editor);
    int FindEditorPageById(wxWindowID win_id);
    
    // Insert a blank StyledTextSplitter into the notebook
    //  nPage = -1 means at end or if sorted then alphabetically
    StyledTextSplitter* InsertSplitter(int nPage, wxWindowID win_id, const wxString& title, 
                                       bool bSelect = FALSE);
    // Insert a splitter of your own creation
    bool InsertSplitter(int nPage, StyledTextSplitter* splitter, bool bSelect = FALSE);

    // strip the path off the StyledTextEditor::GetFileName to use as tab name
    wxString FileNameToTabName(const wxString& fileName) const;

    // Delete a page and if query_save_if_modified & modified call 
    //   StyledTextEditor::QuerySaveIfModified()
    //   returns sucess - not canceled and anything done
    //   if !STN_ALLOW_NO_PAGES then add back a new blank page
    bool ClosePage(int n, bool query_save_if_modified = TRUE);
    // Delete all pages and if query_save_if_modified & modified call 
    //   StyledTextEditor::QuerySaveIfModified()
    //   returns sucess - not canceled and anything done
    //   if !STN_ALLOW_NO_PAGES then add back a new blank page
    bool CloseAllPages(bool query_save_if_modified = TRUE);

    // Load a single file into a new page, if fileName is empty use wxFileSelector
    virtual bool LoadFile( const wxString &fileName,
                           const wxString &extensions = wxEmptyString );
    // Load file(s) into new page(s), if filenames is NULL, use wxFileDialog
    virtual bool LoadFiles( wxArrayString *fileNames = NULL,
                            const wxString &extensions = wxEmptyString  );
    // Save all the opened files if modified
    virtual void SaveAllFiles();

    // Runs through all pages and if IsModified popup a message box asking if the user wants to save the file
    //   returns false if wxCANCEL was pressed, else true
    //   if the user presses wxID_YES the file is automatically saved
    //   note: not good to call in destructor since frame may be hidden, use EVT_CLOSE in frame
    bool QuerySaveIfModified();

    // Tests StyledTextEditor::CanSave for each page
    bool CanSaveAll();

    // Create a right click menu on the tabs, you must attach it with SetPopupMenu
    //   or delete it when done.
    wxMenu *CreatePopupMenu();
    // Get the right-click popup menu
    wxMenu* GetPopupMenu() const { return m_popupMenu; }
    // Set the popup menu to use on right-click on tabs
    void SetPopupMenu(wxMenu *menu, bool is_static);
    // Get/Set a menuBar to be updated at necessary
    wxMenuBar* GetMenuBar() const { return GetOptions().GetMenuBar(); }
    void SetMenuBar(wxMenuBar *menuBar) { GetOptions().SetMenuBar(menuBar); }
    // Get/Set a toolbar to to be updated as necessary
    wxToolBar *GetToolBar() const { return GetOptions().GetToolBar(); }
    void SetToolBar(wxToolBar *toolBar) { GetOptions().SetToolBar(toolBar); }
    
    // Update the menu items
    virtual void UpdateMenuItems(wxMenu *menu);
    // Same as UpdateMenuItems, if menuBar=NULL uses GetMenuBar as the menuBar
    virtual void UpdateMenuBarItems(wxMenuBar *menuBar=NULL);
    // Same as UpdateMenuBarItems, if toolBar=NULL uses GetToolBar as the toolBar
    virtual void UpdateToolBarTools(wxToolBar *toolBar=NULL);
    // Update popupmenu, menubar, toolbar if any
    virtual void UpdateItems(wxMenu *menu=NULL, wxMenuBar *menuBar=NULL, wxToolBar *toolBar=NULL);

    // GetEditorOptions, use this to change editor option values
    const StyledTextEditorOptions& GetOptions() const { return m_options; }
    StyledTextEditorOptions& GetOptions() { return m_options; }
    // Set the options, the options will now be refed copies of the ones you send
    // in. This can be used to detach the options for a particular editor from
    // the rest of them.
    void SetOptions(const StyledTextEditorOptions& options) { m_options = options; }

    // Find a string starting at the current page and incrementing pages
    //   until one is found or -1 for none found
    int FindString(const wxString &str, int start_pos, int flags, bool hilight);
    // Replace all occurances of the find string with the replace string in all pages
    //   if flags = -1 uses StyledTextEditor::GetFindFlags()
    //   pages will be filled with the number of different pages that have been modified
    //   returns the number of replacements   
    int ReplaceAllStrings(const wxString &findString, const wxString &replaceString, int flags=-1, int *pages=NULL);
        
    // implementation
    virtual StyledTextSplitter *CreateSplitter(wxWindowID id = wxID_ANY);

    void SortTabs(int style = STN_ALPHABETICAL_TABS);
    
    void UpdateGotoCloseMenu(wxMenu* menu, int startID);
    
    // overridden wxNotebook methods to send EVT_STN_PAGE_CHANGED events 
    //  to help update UI (these just call base class)
    virtual bool AddPage(wxWindow *page, const wxString& text, 
                         bool bSelect = false, int imageId = -1)
        { bool ret = wxNotebook::AddPage(page, text, bSelect, imageId); UpdatePageState(); return ret; } 
    virtual bool InsertPage(int nPage, wxNotebookPage *pPage, 
                            const wxString& strText, bool bSelect = FALSE,
                            int imageId = -1)
        { bool ret = wxNotebook::InsertPage(nPage, pPage, strText, bSelect, imageId); UpdatePageState(); return ret; }                            
    virtual int  SetSelection(int nPage) { int  ret = wxNotebook::SetSelection(nPage); UpdatePageState(); return ret; }
    virtual bool DeletePage(int nPage)   { bool ret = wxNotebook::DeletePage(nPage); UpdatePageState(); return ret; }
    virtual bool RemovePage(int nPage)   { bool ret = wxNotebook::RemovePage(nPage); UpdatePageState(); return ret; }
    virtual bool DeleteAllPages()        { bool ret = wxNotebook::DeleteAllPages(); UpdatePageState(); return ret; }
    
    void OnMenu(wxCommandEvent &event);
    virtual bool HandleMenuEvent(wxCommandEvent &event);
    void OnSTEState(StyledTextEditorEvent &event);
    void OnRightUp(wxMouseEvent &event);
    void OnPageChanged(wxNotebookEvent &event);
    void OnFindDialog(wxFindDialogEvent& event);
    void UpdatePageState();

protected:
    StyledTextEditorOptions m_options;
    wxMenu *m_popupMenu;
    bool m_popupMenu_static;
    int m_selection;
    int m_page_count;

private:
    void Init();
    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(StyledTextNotebook)
};

//-----------------------------------------------------------------------------
// StyledTextFrame
//-----------------------------------------------------------------------------

class StyledTextFrame : public wxFrame
{
public:
    StyledTextFrame() : wxFrame() { Init(); }
    StyledTextFrame(wxWindow *parent, wxWindowID id,
                    const wxString& title,
                    const wxPoint& pos = wxDefaultPosition,
                    const wxSize& size = wxSize(400, 400),
                    long style = wxDEFAULT_FRAME_STYLE,
                    const wxString& name = wxT("StyledTextFrame"))
                    : wxFrame()
    {
        Init();
        Create(parent, id, title, pos, size, style, name);
    }

    virtual ~StyledTextFrame();

    virtual bool Destroy();    
    void ShutDown();
    
    bool Create(wxWindow *parent, wxWindowID id, const wxString& title,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                long style = wxDEFAULT_FRAME_STYLE,
                const wxString& name = wxT("StyledTextFrame"));

    // Create and set the StyledTextEditorOptions
    // Since MSVS doesn't like you to call virtual functions from the constructor
    // call this after creating your frame. It sets all the options up by
    // creating the toolbar, menubar, notebook/editor...
    void CreateOptions(const StyledTextEditorOptions& options);

    // returns either the single editor for STF_SINGLEPAGE or
    // the editor at page, if page = -1 get the current editor
    // override these in your frame for more complex scenarios
    virtual StyledTextEditor *GetEditor(int page = -1) const;
    virtual StyledTextSplitter *GetSplitter(int page = -1) const;
    // Get the notebook containing the editor, NULL if style STF_SINGLEPAGE
    virtual StyledTextNotebook *GetNotebook() const { return m_notebook; }
    
    // Get the splitter between sidebar notebook and editors, NULL if not style STF_SIDEBAR
    virtual wxSplitterWindow* GetSideSplitter() const { return m_sideSplitter; }
    // Get the sidebar notebook, NULL if not style STF_SIDEBAR
    virtual wxNotebook *GetSideNotebook() const { return m_sideNotebook; }
    // Get the file listbox in the sidebar notebook, NULL if not style STF_SIDEBAR
    virtual wxListBox *GetFileListBox() const { return m_fileListBox; }
    
    // Create a menubar filled with the STE_MenuOptionsType or NULL if none.
    //  if input menuBar is NULL create a new one, style is wxMenuBar style
    //  you must attach it to the frame
    wxMenuBar* CreateMenuBar(const StyledTextEditorMenuOptions& menuOptions, wxMenuBar *menuBar = NULL, int style = 0);
    // Create a toolbar filled with the STE_MenuOptionsType or NULL if none.
    //  if input toolBar is NULL create a new one attached to the frame, 
    wxToolBar* CreateToolBar(long tool_types, wxToolBar *toolBar=NULL);

    // Update the menu items
    virtual void UpdateMenuItems(wxMenu *menu);
    // Same as UpdateMenuItems, if menuBar=NULL uses GetMenuBar as the menuBar
    virtual void UpdateMenuBarItems(wxMenuBar *menuBar=NULL);
    // Same as UpdateMenuBarItems, if toolBar=NULL uses GetToolBar as the toolBar
    virtual void UpdateToolBarTools(wxToolBar *toolBar=NULL);
    // Update popupmenu, menubar, toolbar if any
    virtual void UpdateItems(wxMenu *menu=NULL, wxMenuBar *menuBar=NULL, wxToolBar *toolBar=NULL);
    // Update Editor's popup menu's items
    virtual void UpdateEditorMenuItems();
    
    // Get/Set the base of the title (default is title set in constructor) 
    // Title is "titleBase - [*] editor fileName", * used to denote modified
    wxString GetTitleBase() const { return m_titleBase; }
    void SetTitleBase( const wxString& titleBase ) { m_titleBase = titleBase; }
    
    // Load/Save the config for StyledTextEditorPrefs/Styles/Langs
    //   uses currently opened editor to get their values
    void LoadConfig( wxConfigBase &config, 
                     const wxString &configRoot = wxT("/StyledTextEditor"));
    void SaveConfig( wxConfigBase &config, 
                     const wxString &configRoot = wxT("/StyledTextEditor"));
    // Load/Save the wxFileHistory files (recently opened files)
    void LoadFileConfig( wxConfigBase &config, 
                         const wxString &configRoot = wxT("/StyledTextEditor/Files"));
    void SaveFileConfig( wxConfigBase &config, 
                         const wxString &configRoot = wxT("/StyledTextEditor/Files"));
    
    // GetEditorOptions, use this to change editor option values
    const StyledTextEditorOptions& GetOptions() const { return m_options; }
    StyledTextEditorOptions& GetOptions() { return m_options; }
    // Set the options, the options will now be refed copies of the ones you send
    // in. This can be used to detach the options for a particular editor from
    // the rest of them.
    void SetOptions(const StyledTextEditorOptions& options) { m_options = options; }
    
    // implementation
    void OnNotebookPageChanged(wxNotebookEvent &event);
    void OnFileListBox(wxCommandEvent &event);
    void OnSTECreated(wxCommandEvent &event);
    void OnSTEState(StyledTextEditorEvent &event);
    void OnSTEPopupMenu(StyledTextEditorEvent &event);
    void OnSTCUpdateUI(wxStyledTextEvent &event);
    void OnMenuOpen(wxMenuEvent &event);
    void OnMenuEvent(wxCommandEvent &event);
    virtual bool HandleMenuEvent(wxCommandEvent &event);
    virtual void UpdateFileListBox();
    
    void OnClose(wxCloseEvent &event);

protected:
    StyledTextEditorOptions m_options;
    wxString m_titleBase;

    StyledTextNotebook *m_notebook;
    StyledTextSplitter *m_editor;
    wxSplitterWindow   *m_sideSplitter;
    wxNotebook         *m_sideNotebook;
    wxListBox          *m_fileListBox;

    wxFileHistory      *m_fileHistory;

private:
    void Init();
    DECLARE_EVENT_TABLE()
    DECLARE_DYNAMIC_CLASS(StyledTextFrame)
};

//-----------------------------------------------------------------------------
// StyledTextEditorEvent
//
// helper events to update the gui only when items change (avoids UpdateUI overkill)
//-----------------------------------------------------------------------------
class StyledTextEditorEvent : public wxCommandEvent
{
public:
    StyledTextEditorEvent() : wxCommandEvent() {}
    StyledTextEditorEvent(const StyledTextEditorEvent& event) : wxCommandEvent(event) {}
    StyledTextEditorEvent( int id, wxEventType type, wxObject* obj,
                           int stateChange, int stateValues, 
                           const wxString& fileName );

    // Has the state of the editor changed see STE_StateType for different states.
    //   can OR states together to see if any of them have changed
    bool HasStateChange(int stateChange) const { return (GetStateChange() & stateChange) != 0; }
    bool GetStateValue(STE_StateType stateValue) const { return (GetStateValues() & stateValue) != 0; }
    
    int GetStateChange() const { return GetInt(); }
    int GetStateValues() const { return int(GetExtraLong()); }
    void SetStateChange(int stateChange) { SetInt(stateChange); }
    void SetStateValues(int stateValues) { SetExtraLong(stateValues); }

    wxString GetFileName() const { return GetString(); }
    void SetFileName( const wxString& fileName ) { SetString( fileName ); }
    
    StyledTextEditor* GetEditor() const { return wxDynamicCast(GetEventObject(), StyledTextEditor); }

    // implementation
    virtual wxEvent *Clone() const { return new StyledTextEditorEvent(*this); }

    DECLARE_DYNAMIC_CLASS_NO_ASSIGN(StyledTextEditorEvent)
};

BEGIN_DECLARE_EVENT_TYPES()
    // editor created, event.GetEventObject is the editor, use to setup after constructor
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STE_CREATED, 0) 
    // splitter created, event.GetEventObject is the splitter, use to setup after constructor
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STS_CREATED, 0) 
    // notebook created, event.GetEventObject is the notebook, use to setup after constructor
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STN_CREATED, 0) 

    // The state of the editor has changed see STE_StateType for the different
    // types of changes, this is a StyledTextEditorEvent
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STE_STATE_CHANGED, 0) 
    // This editor has the focus now, (serves to pass EVT_SET_FOCUS to parents)
    // this is a StyledTextEditorEvent
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STE_SET_FOCUS, 0) 
    // The popup menu for the StyledTextEditor is about to be shown, update it
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STE_POPUPMENU, 0) 

    // A StyledTextEditor is about to be created for the StyledTextSplitter.
    // event.GetEventObject is the parent StyledTextSplitter.
    // You can set the event.SetEventObject to a "new StyledTextEditor" or a
    // subclassed one of your own and this editor will be used instead. 
    // Make sure that the parent of your editor is the splitter 
    //    (ie. the original event.GetEventObject)
    // event.GetInt is the preferred id (probably wxID_ANY)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STS_CREATE_EDITOR, 0)      
    
    // A StyledTextSplitter is about to be created for the StyledTextNotebook.
    // event.GetEventObject is the parent StyledTextNotebook.
    // You can set the event.SetEventObject to a "new StyledTextSplitter" or a
    // subclassed one of your own and this splitter will be used instead. 
    // Make sure that the parent of your splitter is the notebook 
    //    (ie. the original event.GetEventObject)
    // event.GetInt is the preferred id (probably wxID_ANY)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STN_CREATE_SPLITTER, 0)
    // The wxNotebook doesn't always send enough events to follow it's state.
    //  This event is sent whenever the selection or page count changes
    //  eg. When all the pages are deleted, gtk doesn't notify you that the 
    //  selection is now -1
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_STN_PAGE_CHANGED,    0)
    
END_DECLARE_EVENT_TYPES()

typedef void (wxEvtHandler::*StyledTextEditorEventFunction)(StyledTextEditorEvent&);

#define EVT_STE_CREATED(id, fn)          DECLARE_EVENT_TABLE_ENTRY(wxEVT_STE_CREATED,         id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxCommandEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STS_CREATED(id, fn)          DECLARE_EVENT_TABLE_ENTRY(wxEVT_STS_CREATED,         id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxCommandEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STN_CREATED(id, fn)          DECLARE_EVENT_TABLE_ENTRY(wxEVT_STN_CREATED,         id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxCommandEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STE_STATE_CHANGED(id, fn)    DECLARE_EVENT_TABLE_ENTRY(wxEVT_STE_STATE_CHANGED,   id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) (wxCommandEventFunction) wxStaticCastEvent(StyledTextEditorEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STE_SET_FOCUS(id, fn)        DECLARE_EVENT_TABLE_ENTRY(wxEVT_STE_SET_FOCUS,       id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) (wxCommandEventFunction) wxStaticCastEvent(StyledTextEditorEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STE_POPUPMENU(id, fn)        DECLARE_EVENT_TABLE_ENTRY(wxEVT_STE_POPUPMENU,       id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) (wxCommandEventFunction) wxStaticCastEvent(StyledTextEditorEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STS_CREATE_EDITOR(id, fn)    DECLARE_EVENT_TABLE_ENTRY(wxEVT_STS_CREATE_EDITOR,   id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxCommandEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STN_CREATE_SPLITTER(id, fn)  DECLARE_EVENT_TABLE_ENTRY(wxEVT_STN_CREATE_SPLITTER, id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxCommandEventFunction, &fn), (wxObject *) NULL ),
#define EVT_STN_PAGE_CHANGED(id, fn)     DECLARE_EVENT_TABLE_ENTRY(wxEVT_STN_PAGE_CHANGED,    id, wxID_ANY, (wxObjectEventFunction) (wxEventFunction) wxStaticCastEvent(wxNotebookEventFunction, &fn), (wxObject *) NULL ),

//-----------------------------------------------------------------------------
// StyledTextFrameFileDropTarget
//-----------------------------------------------------------------------------
#if wxUSE_DRAG_AND_DROP
class StyledTextFrameFileDropTarget : public wxFileDropTarget
{
public:
    StyledTextFrameFileDropTarget(StyledTextFrame *owner) : m_owner(owner) {}
    virtual bool OnDropFiles(wxCoord x, wxCoord y, const wxArrayString& filenames);

    StyledTextFrame *m_owner;
};
#endif //wxUSE_DRAG_AND_DROP

//-----------------------------------------------------------------------------
// StyledTextEditorPrintout
//-----------------------------------------------------------------------------

class StyledTextEditorPrintout : public wxPrintout 
{
public:
    StyledTextEditorPrintout( StyledTextEditor *editor, 
                              const wxString& title = wxEmptyString );

    bool OnPrintPage(int page);
    bool OnBeginDocument(int startPage, int endPage);

    bool HasPage(int page); // wxWin starts at page 1
    void GetPageInfo(int *minPage, int *maxPage, int *selPageFrom, int *selPageTo);

    // Get/Set the wxPrintData/wxPageSetupData that will be used
    //   if NULL then one will be created on first use and deleted when the 
    //   program exits.
    static wxPrintData *GetPrintData(bool create_on_demand = FALSE);
    static wxPageSetupData *GetPageSetupData(bool create_on_demand = FALSE);
    static bool GetPrintDataStatic();
    static bool GetPageSetupDataStatic();
    // Set the wxPrintData/PageSetupData, if !is_static then it will be deleted
    //   when the program exits
    static void SetPrintData( wxPrintData *printData, bool is_static );
    static void SetPageSetupData( wxPageSetupData *pageSetupData, bool is_static );

protected :
    bool PrintScaling(wxDC *dc);

    StyledTextEditor *m_editor;

    wxArrayInt m_pages;
    wxRect m_pageRect;
    wxRect m_printRect;

    static wxPrintData *s_STE_printData;
    static wxPageSetupData *s_STE_pageSetupData;
    static bool s_STE_printdata_static;
    static bool s_STE_pagesetupdata_static;

private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrintout)
};

#endif  // _STEDIT_H_
