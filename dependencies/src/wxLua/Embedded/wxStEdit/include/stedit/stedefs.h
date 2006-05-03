///////////////////////////////////////////////////////////////////////////////
// File:        stedefs.h
// Purpose:     StyledTextEditor definitions, constants and globals
// Maintainer:  
// Created:     2003-04-04
// RCS-ID:      $Id: stedefs.h,v 1.23 2004/07/24 20:07:37 john Exp $
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _STEDEFS_H_
#define _STEDEFS_H_

// Include backward compatibility macros with wx2.4
#include "stedit/wx24defs.h"

//-----------------------------------------------------------------------------
// This is to let us get to the private wxStyledTextEditor::OnPaint
//   don't need to do that anymore since the bug is fixed in Scintilla now

//#define Platform Platform; friend class StyledTextEditor;
    #include "wx/stc/stc.h"
//#undef Platform

//-----------------------------------------------------------------------------
// Visual C memory leak code for debug mode
#if defined(__VISUALC__)
    #ifdef _DEBUG
        #include <crtdbg.h>
        #define DEBUG_NEW new(_NORMAL_BLOCK ,__FILE__, __LINE__)
    #else
        #define DEBUG_NEW new
    #endif
#endif // __VISUALC__

//-----------------------------------------------------------------------------
// This is to let us get to the private wxFileConfig::m_strLocalFile
//   I like to show the location of the ini file to the user so they can 
//   clean up if they want to delete the program.

#define m_linesTail m_linesTail; public:
#include "wx/confbase.h"
#include "wx/fileconf.h"
#undef m_linesTail

//-----------------------------------------------------------------------------
// Maximum number of notebook pages, should be enough?

#define STN_MAX_NOTEBOOK_PAGES 99

//-----------------------------------------------------------------------------
// STE_StateType - State of the STE editor see StyledTextEditor::GetState
//-----------------------------------------------------------------------------

enum STE_StateType
{
    STE_MODIFIED   = 0x0001,
    STE_CANCUT     = 0x0002,
    STE_CANCOPY    = 0x0004,
    STE_CANPASTE   = 0x0008,
    STE_CANUNDO    = 0x0010,
    STE_CANREDO    = 0x0020,
    STE_CANSAVE    = 0x0040,
    STE_CANFIND    = 0x0080,
    
    STE_FILENAME   = 0x0100  // not really a state, flag for StyledTextEditorEvent
};

//-----------------------------------------------------------------------------
// IDs of all the menus, toolbar tools, windows
//-----------------------------------------------------------------------------
enum
{
    // ------------------------------------------------------------------------
    // ID's of StyledTextEditorPrefs menu items, same order as enum STE_PrefType
    // note: starts at 100, see scintilla/src/ScintillaBase.h need to skip over idcmdCopy...
    ID_STE_PREF__FIRST = 100, 
    ID_STE_PREF_SYNTAXHILIGHT = ID_STE_PREF__FIRST,   
    ID_STE_PREF_WRAPMODE,
    ID_STE_PREF_ZOOM,
    ID_STE_PREF_VIEWEOL,           
    ID_STE_PREF_VIEWWHITESPACE, 
    ID_STE_PREF_INDENTGUIDES,      
    ID_STE_PREF_EDGEMODE,
    ID_STE_PREF_EDGECOLUMN,
    ID_STE_PREF_VIEWLINEMARGIN,
    ID_STE_PREF_VIEWMARKERMARGIN,
    ID_STE_PREF_VIEWFOLDMARGIN,    
    ID_STE_PREF_USETABS,  
    ID_STE_PREF_TABINDENTS,        
    ID_STE_PREF_TABWIDTH,
    ID_STE_PREF_INDENTWIDTH,       
    ID_STE_PREF_BACKSPACEUNINDENTS,
    ID_STE_PREF_AUTOINDENT,
    ID_STE_PREF_CARETLINEVISIBLE,   // not a menu item
    ID_STE_PREF_CARETWIDTH,         // not a menu item
    ID_STE_PREF_CARETPERIOD,        // not a menu item
    ID_STE_PREF_EOLMODE,            // not a menu item
    ID_STE_PREF_PRINTMAGNIFICATION, // not a menu item
    ID_STE_PREF_PRINTCOLOURMODE,    // not a menu item
    ID_STE_PREF_PRINTWRAPMODE,      // not a menu item
    ID_STE_PREF_FOLDCOMPACT,        // not a menu item
    ID_STE_PREF_FOLDSTYLE,          // not a menu item
    ID_STE_PREF__LAST = ID_STE_PREF_FOLDSTYLE,

    // ------------------------------------------------------------------------
    // List of ID's for the menu items in the order they're used
   
    // File menu items --------------------------------------------------------
    //wxID_NEW,
    //ID_STN_NEW_PAGE             STE_MENU_NOTEBOOK
    //wxID_OPEN,
    //ID_STN_OPEN_PAGE            STE_MENU_NOTEBOOK
    //wxID_SAVE,
    //wxID_SAVEAS,
    //ID_STN_SAVE_ALL             STE_MENU_NOTEBOOK
    //ID_STN_CLOSE_PAGE,          STE_MENU_NOTEBOOK
    //ID_STN_CLOSE_ALL,           STE_MENU_NOTEBOOK
    ID_STE_PROPERTIES,
    //wxID_PRINT,               
    //wxID_PREVIEW,
    //wxID_PRINT_SETUP,
    ID_STE_PRINT_PAGE_SETUP,
    ID_STE_PRINT_OPTIONS,
    //wxID_EXIT 
    // Edit menu items --------------------------------------------------------
    //wxID_CUT,
    //wxID_COPY,
    //wxID_PASTE,
    //wxID_SELECTALL,          
    //wxID_FIND,
    ID_STE_FIND_NEXT,
    ID_STE_FIND_DOWN,
    ID_STE_REPLACE,
    ID_STE_GOTO_LINE,
    //wxID_UNDO,
    //wxID_REDO,
    // Tools menu items -------------------------------------------------------
    ID_STE_UPPERCASE,
    ID_STE_LOWERCASE,
    ID_STE_INCREASE_INDENT,     
    ID_STE_DECREASE_INDENT,
    ID_STE_LINES_JOIN,
    ID_STE_LINES_SPLIT,
    ID_STE_TABS_TO_SPACES,      
    ID_STE_SPACES_TO_TABS,
    ID_STE_CONVERT_EOL,
    ID_STE_TRAILING_WHITESPACE,
    // View Menu items  -------------------------------------------------------
    //ID_STE_PREF_WRAPLINES
    //ID_STE_PREF_VIEWEOL           
    //ID_STE_PREF_VIEWWHITESPACE 
    //ID_STE_PREF_INDENTGUIDES      
    //ID_STE_PREF_EDGEMODE
    //ID_STE_PREF_EDGECOLUMN
    //ID_STE_PREF_VIEWLINEMARGIN
    //ID_STE_PREF_VIEWMARKERMARGIN
    //ID_STE_PREF_VIEWFOLDMARGIN
    ID_STE_COLLAPSE_FOLDS,      
    ID_STE_EXPAND_FOLDS,
    //ID_STE_PREF_SYNTAXHILIGHT - FIXME this should be removed?
    //ID_STE_PREF_ZOOM
    // Bookmark menu items  ---------------------------------------------------
    ID_STE_BOOKMARK_TOGGLE,
    ID_STE_BOOKMARK_FIRST,
    ID_STE_BOOKMARK_PREVIOUS,
    ID_STE_BOOKMARK_NEXT,
    ID_STE_BOOKMARK_LAST,
    ID_STE_BOOKMARK_CLEAR,
    // Preference menu items  -------------------------------------------------
    ID_STE_PREFERENCES,
    //ID_STE_PREF_USETABS  
    //ID_STE_PREF_TABINDENTS        
    //ID_STE_PREF_BACKSPACEUNINDENTS
    //ID_STE_PREF_AUTOINDENT
    //ID_STE_PREF_TABWIDTH
    //ID_STE_PREF_INDENTWIDTH       
    //ID_STE_PREF_EOLMODE
    ID_STE_SAVE_PREFERENCES,
    // Window menu items  -----------------------------------------------------
    //ID_STS_UNSPLIT,
    //ID_STS_SPLIT_HORIZ,
    //ID_STS_SPLIT_VERT,
    //ID_STF_SHOW_SIDEBAR,

    // Menu items used by the StyledTextSplitter
    ID_STS_UNSPLIT,
    ID_STS_SPLIT_HORIZ,
    ID_STS_SPLIT_VERT,

    // Menu items used for StyledTextNotebook
    ID_STN_NEW_PAGE,       
    ID_STN_SAVE_ALL,
    ID_STN_OPEN_PAGE,
    ID_STN_CLOSE_PAGE,
    ID_STN_CLOSE_ALL,
    ID_STN_GOTO_PAGE_START,
    ID_STN_CLOSE_PAGE_START = ID_STN_GOTO_PAGE_START+STN_MAX_NOTEBOOK_PAGES,

    // Menu items used for StyledTextFrame
    ID_STF_SHOW_SIDEBAR = ID_STN_CLOSE_PAGE_START+STN_MAX_NOTEBOOK_PAGES,

    // ------------------------------------------------------------------------
    // Non menuitem IDs

    ID_STE_TOOLBAR_FIND_COMBO,

    // ------------------------------------------------------------------------
    // wxMenu ID's when attached as a submenu or to a menubar
    
    ID_STE_MENU_FILE,           // id of the File menu
    ID_STE_MENU_EDIT,           // id of the Edit menu
    ID_STE_MENU_TOOLS,          // id of the Tools menu
    ID_STE_MENU_VIEW,           // id of the View menu
    ID_STE_MENU_BOOKMARK,       // id of the Bookmark menu
    ID_STE_MENU_PREF,           // id of the Preferences menu
    ID_STE_MENU_WINDOW,         // id of the Window menu

    // wxMenu ID's for menu's attached to the STN menu
    ID_STN_MENU_GOTO,
    ID_STN_MENU_CLOSE,
    
    // ------------------------------------------------------------------------
    // Dialog and Window IDs
    
    // ID of the find replace dialog
    ID_STE_FINDREPLACE_DIALOG,
    
    // ID of the wxListBox used to display files for the STF
    ID_STF_FILELISTBOX,
    
    ID_STE__LAST = ID_STF_FILELISTBOX
};

//-----------------------------------------------------------------------------
// STE_PrefType - indexes in StyledTextEditorPreferences::Get/SetPref(int pref)
//-----------------------------------------------------------------------------

enum STE_PrefType
{
    STE_PREF_SYNTAXHILIGHT = 0,     // TRUE,  bool 
    STE_PREF_WRAPMODE,              // wxSTC_WRAP_NONE, int wxSTC_WRAP_XXX
    STE_PREF_ZOOM,                  // 0,     int -10...20
    STE_PREF_VIEWEOL,               // FALSE, bool
    STE_PREF_VIEWWHITESPACE,        // wxSTC_WS_INVISIBLE, int wxSTC_WS_XXX
    STE_PREF_INDENTGUIDES,          // TRUE,  bool
    STE_PREF_EDGEMODE,              // wxSTC_EDGE_LINE, int wxSTC_EDGE_XXX
    STE_PREF_EDGECOLUMN,            // 80,    int 0...?
    STE_PREF_VIEWLINEMARGIN,        // FALSE, bool
    STE_PREF_VIEWMARKERMARGIN,      // FALSE, bool
    STE_PREF_VIEWFOLDMARGIN,        // TRUE,  bool
    STE_PREF_USETABS,               // FALSE, bool
    STE_PREF_TABINDENTS,            // TRUE,  bool
    STE_PREF_TABWIDTH,              // 4,     int 0...?
    STE_PREF_INDENTWIDTH,           // 4,     int 0...?
    STE_PREF_BACKSPACEUNINDENTS,    // TRUE,  bool
    STE_PREF_AUTOINDENT,            // TRUE,  bool (implemented in StyledTextEditor::OnSTCCharAdded)
    STE_PREF_CARETLINEVISIBLE,      // TRUE,  bool
    STE_PREF_CARETWIDTH,            // 1,     int 0...3
    STE_PREF_CARETPERIOD,           // 500,   int 0...? ms per blink
    STE_PREF_EOLMODE,               // platform dependent, int wxSTC_EOL_CRLF, wxSTC_EOL_CR, wxSTC_EOL_LF
    STE_PREF_PRINTMAGNIFICATION,    // -2,    int -10...10
    STE_PREF_PRINTCOLOURMODE,       // wxSTC_PRINT_COLOURONWHITE, int wxSTC_PRINT_XXX
    STE_PREF_PRINTWRAPMODE,         // wxSTC_WRAP_WORD, int wxSTC_WRAP_XXX
    STE_PREF_FOLDCOMPACT,           // FALSE, 
    STE_PREF_FOLDSTYLE,             // STE_FOLDSTYLE_SQUARES, int STE_FoldTypes::STE_FOLDSTYLE_XXX enums
    
    STE_PREF_MAX                    // number of inital built in preferences
};

//-----------------------------------------------------------------------------
// STE_StyleType - styles for StyledTextEditorStyles controlling how different
//                 text items will appear (not all languages use every one).
//                 Scintilla uses styles 0-127 with 32-37 having special meaning
//
//  Additional "styles" (GUI colours) are stored after STE_STYLE_GUI_FIRST
//     these styles may make use of only some of the information (see below)
//
//  Indicators are also stored
//-----------------------------------------------------------------------------
enum STE_StyleType
{
    STE_STYLE_TEXT = 0,         // 0
    STE_STYLE_WORD1,
    STE_STYLE_WORD2,
    STE_STYLE_WORD3,
    STE_STYLE_WORD4,
    STE_STYLE_WORD5,
    STE_STYLE_WORD6,
    STE_STYLE_COMMENT,
    STE_STYLE_COMMENTDOC,
    STE_STYLE_COMMENTLINE,
    STE_STYLE_COMMENT_SPECIAL,  // 10
    STE_STYLE_CHARACTER,
    STE_STYLE_CHARACTEREOL,
    STE_STYLE_STRING,
    STE_STYLE_STRINGEOL,
    STE_STYLE_DELIMITER,
    STE_STYLE_PUNCTUATION,
    STE_STYLE_OPERATOR,
    STE_STYLE_BRACE,
    STE_STYLE_COMMAND,
    STE_STYLE_IDENTIFIER,       // 20
    STE_STYLE_LABEL,
    STE_STYLE_NUMBER,
    STE_STYLE_PARAMETER,
    STE_STYLE_REGEX,
    STE_STYLE_UUID,
    STE_STYLE_VALUE,
    STE_STYLE_PREPROCESSOR,
    STE_STYLE_SCRIPT,
    STE_STYLE_ERROR,
    STE_STYLE_UNDEFINED,        // 30
    STE_STYLE_UNUSED,           // unused, last user style
    STE_STYLE_DEFAULT,          // 32 = wxSTC_STYLE_DEFAULT, the background

    STE_STYLETYPE_LANG_LAST = STE_STYLE_DEFAULT,
    // above are all styles used for syntax hilighting 
    // ------------------------------------------------------------------------
    
    STE_STYLE_LINENUMBER,                  // 33 wxSTC_STYLE_LINENUMBER
    STE_STYLE_BRACELIGHT,                  // 34 wxSTC_STYLE_BRACELIGHT
    STE_STYLE_BRACEBAD,                    // 35 wxSTC_STYLE_BRACEBAD
    STE_STYLE_CONTROLCHAR,                 // 36 wxSTC_STYLE_CONTROLCHAR
    STE_STYLE_INDENTGUIDE,                 // 37 wxSTC_STYLE_INDENTGUIDE

    STE_STYLE_MAX,                         // max number of predefined styles

    // ------------------------------------------------------------------------
    // Extra styles/colours for the GUI are stored here

    STE_STYLE_GUI_FIRST = wxSTC_STYLE_MAX + 1,
    STE_STYLE_SELECTION_COLOUR = STE_STYLE_GUI_FIRST, // fore/back colours only
    STE_STYLE_WHITESPACE_COLOUR,                      // fore/back colours only 
    STE_STYLE_EDGE_COLOUR,                            // fore colour only 
    STE_STYLE_CARET_COLOUR,                           // fore/back colours only
    STE_STYLE_FOLD_COLOUR,                            // fore/back colours only
    STE_STYLE_GUI_LAST = STE_STYLE_FOLD_COLOUR,
    
    // ------------------------------------------------------------------------
    // Indicators for hilighting text (only 3) uses fore colour and style only
    STE_STYLE_INDIC_0 = 1000,
    STE_STYLE_INDIC_1,
    STE_STYLE_INDIC_2,
};

//-----------------------------------------------------------------------------
// STE_StylesTypes - styles for each STE_StyleType in StyledTextEditorStyles
//                   default, means value points to STE_STYLE_TEXT
//-----------------------------------------------------------------------------

// A smallish font size that is nicely readable (your mileage may vary)
#ifndef STE_DEF_FONTSIZE
    #ifdef __WXGTK__
        #define STE_DEF_FONTSIZE 12
    #else
        #define STE_DEF_FONTSIZE 10
    #endif
#endif // #ifndef STE_DEF_FONTSIZE

#ifndef STE_DEF_FACENAME
    #define STE_DEF_FACENAME wxT("courier")
#endif // #ifndef STE_DEF_FACENAME

// ----------------------------------------------------------------------------
// STE_StyleIDXType - Index of the style values (for internal use)
enum STE_StyleIDXType
{
    STE_STYLE_IDX_NAME = 0,
    STE_STYLE_IDX_FORE,
    STE_STYLE_IDX_BACK,
    STE_STYLE_IDX_FACE,
    STE_STYLE_IDX_SIZE,
    STE_STYLE_IDX_STYLE,
    STE_STYLE_IDX_USEDEF,
    STE_STYLE_IDX_USEINFO
};

// ----------------------------------------------------------------------------
// STE_FontAttrType - Font attributes for a style 
// see StyledTextEditorStyle::Get/SetFontAttr(style_n, STE_STYLE_FONT_BOLD|...)
enum STE_FontAttrType
{
    STE_STYLE_FONT_BOLD       = 0x0001,
    STE_STYLE_FONT_ITALIC     = 0x0002,
    STE_STYLE_FONT_UNDERL     = 0x0004,
    STE_STYLE_FONT_HIDDEN     = 0x0008,
    STE_STYLE_FONT_EOLFILLED  = 0x0010,
    STE_STYLE_FONT_HOTSPOT    = 0x0020,
    // only one of these, wxSTC_CASE_MIXED/UPPER/LOWER
    STE_STYLE_FONT_CASEMIXED  = 0,      // default
    STE_STYLE_FONT_CASEUPPER  = 0x0080,
    STE_STYLE_FONT_CASELOWER  = 0x0100,
    
    STE_STYLE_FONT_MASK       = (STE_STYLE_FONT_BOLD|STE_STYLE_FONT_ITALIC|STE_STYLE_FONT_UNDERL|STE_STYLE_FONT_HIDDEN|STE_STYLE_FONT_EOLFILLED|STE_STYLE_FONT_HOTSPOT|STE_STYLE_FONT_CASEMIXED|STE_STYLE_FONT_CASEUPPER|STE_STYLE_FONT_CASELOWER)
};

// ----------------------------------------------------------------------------
// STE_StyleUseDefaultType - Should the default value be used instead of the set one?
// see StyledTextEditorStyle::Get/SetUseDefault(style_n, STE_STYLE_USEDEFAULT_FORECOLOUR|...)
enum STE_StyleUseDefaultType
{    
    STE_STYLE_USEDEFAULT_FORECOLOUR   = 1<<STE_STYLE_IDX_FORE,
    STE_STYLE_USEDEFAULT_BACKCOLOUR   = 1<<STE_STYLE_IDX_BACK,
    STE_STYLE_USEDEFAULT_FACENAME     = 1<<STE_STYLE_IDX_FACE,
    STE_STYLE_USEDEFAULT_FONTSIZE     = 1<<STE_STYLE_IDX_SIZE,
    STE_STYLE_USEDEFAULT_FONTSTYLE    = 1<<STE_STYLE_IDX_STYLE,
    
    STE_STYLE_USEDEFAULT_MASK         = (STE_STYLE_USEDEFAULT_FORECOLOUR|STE_STYLE_USEDEFAULT_BACKCOLOUR|STE_STYLE_USEDEFAULT_FACENAME|STE_STYLE_USEDEFAULT_FONTSIZE|STE_STYLE_USEDEFAULT_FONTSTYLE),
    
    // All actually means all but fore colour
    STE_STYLE_USEDEFAULT_ALL          = (STE_STYLE_USEDEFAULT_MASK & (~STE_STYLE_USEDEFAULT_FORECOLOUR)),
    STE_STYLE_USEDEFAULT_NOFONTSTYLE  = (STE_STYLE_USEDEFAULT_ALL & (~STE_STYLE_USEDEFAULT_FONTSTYLE)),
    STE_STYLE_USEDEFAULT_NOBACKCOLOUR = (STE_STYLE_USEDEFAULT_ALL & (~STE_STYLE_USEDEFAULT_BACKCOLOUR)),
    
};
// ----------------------------------------------------------------------------
// STE_StyleUsesType - what parts of the style are actually used
// see StyledTextEditorStyle::GetStyleUsage(style_n)
enum STE_StyleUsesType
{
    STE_STYLE_USES_FORECOLOUR = 0x0001,
    STE_STYLE_USES_BACKCOLOUR = 0x0002,
    STE_STYLE_USES_FONT       = 0x0004,
    STE_STYLE_USES_ALL        = (STE_STYLE_USES_FORECOLOUR|STE_STYLE_USES_BACKCOLOUR|STE_STYLE_USES_FONT),
    STE_STYLE_USES_COLOUR     = (STE_STYLE_USES_FORECOLOUR|STE_STYLE_USES_BACKCOLOUR),
    
    STE_STYLE_USES_MASK       = STE_STYLE_USES_ALL
};

//-----------------------------------------------------------------------------
// STE_FoldTypes - different folds that the language supports
//                 see StyledTextEditorLangs::GetFolds
//                 translated into wxSTC::SetProperty(wxT("fold.comment"), ...) 
enum STE_FoldTypes
{
    STE_FOLD_COMMENT   = 0x0001,
    STE_FOLD_COMPACT   = 0x0002,
    STE_FOLD_PREPROC   = 0x0004,
    STE_FOLD_ATELSE    = 0x0008, // c++ only

    STE_FOLD_HTML      = 0x0010,
    STE_FOLD_HTMLPREP  = 0x0020,

    STE_FOLD_COMMENTPY = 0x0040,
    STE_FOLD_QUOTESPY  = 0x0080,

    // different fold margin styles     
    STE_FOLDSTYLE_ARROWS    = 0, // "..." for contracted folders, arrow pointing down for expanded
    STE_FOLDSTYLE_CIRCLES   = 1, // Like a flattened tree control using circular headers and curved joins
    STE_FOLDSTYLE_SQUARES   = 2, // Like a flattened tree control using square headers (default)
    STE_FOLDSTYLE_PLUSMINUS = 3  // Plus for contracted folders, minus for expanded
};

#endif // _STEDEFS_H_
