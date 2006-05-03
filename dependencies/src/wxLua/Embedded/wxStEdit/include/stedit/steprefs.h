///////////////////////////////////////////////////////////////////////////////
// File:        steprefs.h
// Purpose:     StyledTextEditor Preferences/Styles/Languages initialization
// Maintainer:  
// Created:     2003-04-04
// RCS-ID:      $Id: steprefs.h,v 1.61 2004/07/24 20:07:37 john Exp $
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _STEPREFS_H_
#define _STEPREFS_H_

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma interface "steprefs.h"
#endif

class wxConfigBase;

#include "stedit/stedefs.h"

class StyledTextEditor;
class StyledTextEditorPrefs;
class StyledTextEditorStyles;
class StyledTextEditorLangs;

//----------------------------------------------------------------------------
// StyledTextEditorPrefBase - base for prefs/styles/langs, mangages editors
//----------------------------------------------------------------------------
class StyledTextEditorPrefBase : public wxObject
{
public:
    StyledTextEditorPrefBase() : wxObject() {}
    virtual ~StyledTextEditorPrefBase() {}
    bool Ok() const { return m_refData != NULL; }

    int GetEditorCount() const;
    bool HasEditor(StyledTextEditor* editor) const { return FindEditor(editor) != wxNOT_FOUND; }
    int FindEditor(StyledTextEditor* editor) const;
    StyledTextEditor *GetEditor(int n) const;
    
    virtual void UpdateEditor(StyledTextEditor *WXUNUSED(editor))=0;
    void UpdateAllEditors();

    void RegisterEditor(StyledTextEditor *editor);
    void RemoveEditor(StyledTextEditor *editor);
};

//----------------------------------------------------------------------------
// StyledTextEditorPrefs - ref counted preferences for the StyledTextEditor
//                         see STE_PrefType, stores all int/bool pref values
//
// Attach to an editor using StyledTextEditor::RegisterPreferences 
//----------------------------------------------------------------------------

class StyledTextEditorPrefs : public StyledTextEditorPrefBase
{
public:
    StyledTextEditorPrefs(bool create=FALSE) { if (create) Create(); }
    StyledTextEditorPrefs(const StyledTextEditorPrefs &prefs) { Create(prefs); }
    virtual ~StyledTextEditorPrefs() {}
    bool Ok() const { return m_refData != NULL; }
    bool Create();                                   // (re)create as new
    bool Create(const StyledTextEditorPrefs &other); // make a Refed copy of other
    bool Create(StyledTextEditor *editor);           // initialize from editor values (doesn't modify editor)
    void Copy(const StyledTextEditorPrefs &other);   // make a full copy, create if necessary
    void Reset();                                    // reset to default vals
    void Destroy() { UnRef(); }

    // Get the number of stored preferences (=STE_PREF_COUNT unless you added some)
    int GetPrefCount() const;

    // Get/Set preferences (pref is of type enum STE_PrefType unless you added some)
    int  GetPref(int pref) const;
    bool GetPrefBool(int pref) const { return GetPref(pref) != 0; }
    bool SetPref(int pref, int value, bool update = TRUE);
    bool SetPrefBool(int pref, bool value, bool update = TRUE) { return SetPref(pref, value ? 1 : 0, update); }
    
    // Get/Set preferences, win_id = ID_STE_PREF__FIRST ... ID_STE_PREF__LAST
    int  GetPrefByID(int win_id) const { return GetPref(win_id - ID_STE_PREF__FIRST); }
    bool GetPrefByIDBool(int win_id) const { return GetPrefByID(win_id) != 0; }
    bool SetPrefByID(int win_id, int value, bool update = TRUE) { return SetPref(win_id - ID_STE_PREF__FIRST, value, update); }
    bool SetPrefByIDBool(int win_id, bool value, bool update = TRUE) { return SetPrefByID(win_id, value ? 1 : 0, update); }   
    
    //-------------------------------------------------------------------------
    // Setup the initial values this class is initialized with

    // get a human readable name for the pref (all prefs share same names)
    wxString GetPrefName(int pref) const;
    // Get/Set initial pref values, values this class is initialized with
    int GetInitPrefValue(int pref) const;
    void SetInitPrefValue(int pref, int value) const;
    // Add a initial pref, doesn't modify already created StyledTextEditorPrefs
    //  returns the index of the added pref
    int AddInitPref(const wxString &pref, int value) const;
    // get the number of initial preferences
    int GetInitPrefCount() const;
    
    // append initial prefs that may have been added using AddInitPref
    //   after this was instance was created
    void AppendAddedInitPrefs();
    
    //-------------------------------------------------------------------------
    // update editors
    virtual void UpdateEditor(StyledTextEditor *editor);
    // update menu items (ID_STE_PREF__FIRST ... ID_STE_PREF__LAST)
    void UpdateMenuToolItems(wxMenu *menu, wxMenuBar *menuBar, wxToolBar *toolBar);
    
    // Set the fold style of the editor STE_FOLDSTYLE_XXX (doesn't set preference)
    //   returns sucess (known fold style)
    bool SetEditorFoldStyle(StyledTextEditor *editor, int fold_style) const;

    // ------------------------------------------------------------------------
    // configuration load & save
    void LoadConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/Preferences"));
    void SaveConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/Preferences")) const;
                    
    // ------------------------------------------------------------------------
    // operators
    StyledTextEditorPrefs& operator = (const StyledTextEditorPrefs& prefs)
    {
        if ( (*this) != prefs )
            Ref(prefs);
        return *this;
    }

    bool operator == (const StyledTextEditorPrefs& prefs) const
        { return m_refData == prefs.m_refData; }
    bool operator != (const StyledTextEditorPrefs& prefs) const
        { return m_refData != prefs.m_refData; }    
};

//----------------------------------------------------------------------------
// StyledTextEditorStyles - ref counted styles for the StyledTextEditor
//                          wxSTC::StyleSetForeground/Back/Face/Size/Bold...
//                          see STE_StyleType 
//
// Requests for unset styles return STE_StyleType::STE_STYLE_TEXT use HasStyle()
//
// Also contains styles for other GUI elements starting at STE_STYLE_GUI_FIRST
//  and the 3 indicator styles and colours.
//
// Attach to an editor using StyledTextEditor::RegisterStyles 
//----------------------------------------------------------------------------

class StyledTextEditorStyles : public StyledTextEditorPrefBase
{
public:
    StyledTextEditorStyles(bool create = FALSE) { if (create) Create(); }
    StyledTextEditorStyles(const StyledTextEditorStyles &styles) { Create(styles); }
    virtual ~StyledTextEditorStyles() {}
    bool Ok() const { return m_refData != NULL; }
    bool Create();                                    // (re)create as new
    bool Create(const StyledTextEditorStyles &other); // make a Refed copy of other
    //bool Create(StyledTextEditor *editor);          // can't get styles from wxSTC
    void Copy(const StyledTextEditorStyles &other);   // make a full copy
    void Reset();                                     // reset to default vals
    void Destroy() { UnRef(); }

    // Is this style set
    bool HasStyle(int style_n) const { return FindNthStyle(style_n) != wxNOT_FOUND; }
    // Get style_n (index) from the name of the style
    int GetStyleIndex(const wxString &name) const;
    // Get the list of styles in sorted numerical order to iterate through styles
    //  if get_all_styles then get the GUI and indicator styles too.
    //  use : wxArrayInt styles = GetStylesArray(); 
    //        for (size_t n=0; n<styles.GetCount(); n++) { wxFont f=GetFont(styles[n]); ... }
    wxArrayInt GetStylesArray(bool get_all_styles = FALSE) const;

    // ------------------------------------------------------------------------
    // Styles - Get/Set style settings - Set different values for each style
    //   styles store their own values, but can be set to use the default value
    //   from the 0 index (STE_StyleType::STE_STYLE_TEXT) eg. all styles can share the same font
    //   int style_n is in the range of STE_StyleType, unless you have added some
    //   getting an unset style returns STE_StyleType::STE_STYLE_TEXT
    //   setting an unset style inits style with STE_StyleType::STE_STYLE_TEXT and sets new value
    
    wxString GetStyleName(int style_n) const { return GetStyleStringVal(style_n, STE_STYLE_IDX_NAME, FALSE); }

    wxColour GetForegroundColour(int style_n, bool use_default = TRUE) const;
      int GetForegroundColourInt(int style_n, bool use_default = TRUE) const { return GetStyleIntVal(style_n, STE_STYLE_IDX_FORE, use_default); }
    wxColour GetBackgroundColour(int style_n, bool use_default = TRUE) const;
      int GetBackgroundColourInt(int style_n, bool use_default = TRUE) const { return GetStyleIntVal(style_n, STE_STYLE_IDX_BACK, use_default); }

    wxFont GetFont(int style_n, bool use_default = TRUE) const;
    wxString GetFaceName(int style_n, bool use_default = TRUE) const { return GetStyleStringVal(style_n, STE_STYLE_IDX_FACE, use_default); }
    int  GetSize(int style_n, bool use_default = TRUE) const         { return GetStyleIntVal(style_n, STE_STYLE_IDX_SIZE, use_default); }
    // Get the attributes as STE_FontAttrType 
    int  GetFontAttr(int style_n, bool use_default = TRUE) const    { return GetStyleIntVal(style_n, STE_STYLE_IDX_STYLE, use_default); }
      bool GetBold(int style_n, bool use_default = TRUE) const       { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_BOLD)      != 0; }
      bool GetItalic(int style_n, bool use_default = TRUE) const     { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_ITALIC)    != 0; }
      bool GetUnderlined(int style_n, bool use_default = TRUE) const { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_UNDERL)    != 0; }
      bool GetHidden(int style_n, bool use_default = TRUE) const     { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_HIDDEN)    != 0; }
      bool GetEOLFilled(int style_n, bool use_default = TRUE) const  { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_EOLFILLED) != 0; }
      bool GetHotSpot(int style_n, bool use_default = TRUE) const    { return (GetFontAttr(style_n, use_default) & STE_STYLE_FONT_HOTSPOT)   != 0; }
      // returns wxSTC_CASE_MIXED/UPPER/LOWER
      int  GetCase(int style_n, bool use_default = TRUE) const;
    // the style may have a value, but if set to use default then override that
    //   using the value from STE_STYLE_TEXT, mask is STE_STYLE_USEDEFAULT_XXX
    bool GetUseDefault(int style_n, int mask) const                  { return (mask & GetStyleIntVal(style_n, STE_STYLE_IDX_USEDEF, FALSE)) != 0; }
    // not all styles use all values returns ored STE_STYLE_USES_XXX
    //   this is really only used for saving into wxConfig
    //   note:all styles internally store all values regardless of this setting
    int GetStyleUsage(int style_n) const                             { return GetStyleIntVal(style_n, STE_STYLE_IDX_USEINFO, FALSE); }

    // Get the whole style, returns if style exists
//    bool GetStyle( int style_n, bool do_use_default,
//                   wxString &name,
//                   int *fore_colour, int *back_colour,
//                   wxString &faceName,
//                   int *font_size, int *ste_font_attr,
//                   int *use_default,
//                   int *use_info ) const;

    // Set the whole style
    void SetStyle( int style_n, const wxString &name, 
                   int fore_colour, int back_colour, 
                   const wxString &faceName = STE_DEF_FACENAME, 
                   int font_size = STE_DEF_FONTSIZE, int ste_font_attr = 0,
                   int use_default = STE_STYLE_USEDEFAULT_ALL, 
                   int use_info = STE_STYLE_USES_ALL );
    
    void SetForegroundColour(int style_n, const wxColour &colour);
      void SetForegroundColourInt(int style_n, int colour)         { SetStyleIntVal(style_n, STE_STYLE_IDX_FORE, colour); }
    void SetBackgroundColour(int style_n, const wxColour &colour);
      void SetBackgroundColourInt(int style_n, int colour)         { SetStyleIntVal(style_n, STE_STYLE_IDX_BACK, colour); }

    void SetFont(int style_n, const wxFont &font);
    void SetFaceName(int style_n, const wxString &faceName) { SetStyleStringVal(style_n, STE_STYLE_IDX_FACE, faceName); }
    void SetSize(int style_n, int size)                     { SetStyleIntVal(style_n, STE_STYLE_IDX_SIZE, size); }
    // Set the attributes using STE_FontAttrType 
    void SetFontAttr(int style_n, int ste_font_attr)        { SetStyleIntVal(style_n, STE_STYLE_IDX_STYLE, ste_font_attr); }
      void SetBold(int style_n, bool bold)                  { int s = GetFontAttr(style_n); SetFontAttr(style_n, bold      ? s|STE_STYLE_FONT_BOLD      : s & ~STE_STYLE_FONT_BOLD); }
      void SetItalic(int style_n, bool ital)                { int s = GetFontAttr(style_n); SetFontAttr(style_n, ital      ? s|STE_STYLE_FONT_ITALIC    : s & ~STE_STYLE_FONT_ITALIC); }
      void SetUnderlined(int style_n, bool undl)            { int s = GetFontAttr(style_n); SetFontAttr(style_n, undl      ? s|STE_STYLE_FONT_UNDERL    : s & ~STE_STYLE_FONT_UNDERL); }
      void SetHidden(int style_n, bool hid)                 { int s = GetFontAttr(style_n); SetFontAttr(style_n, hid       ? s|STE_STYLE_FONT_HIDDEN    : s & ~STE_STYLE_FONT_HIDDEN); }
      void SetEOLFilled(int style_n, bool eolfilled)        { int s = GetFontAttr(style_n); SetFontAttr(style_n, eolfilled ? s|STE_STYLE_FONT_EOLFILLED : s & ~STE_STYLE_FONT_EOLFILLED); }
      void SetHotSpot(int style_n, bool hotspot)            { int s = GetFontAttr(style_n); SetFontAttr(style_n, hotspot   ? s|STE_STYLE_FONT_HOTSPOT   : s & ~STE_STYLE_FONT_HOTSPOT); }
      // set case with wxSTC_CASE_MIXED/UPPER/LOWER      
      void SetCase(int style_n, int lcase);

    void SetUseDefault(int style_n, int mask, bool use_default);

    // ------------------------------------------------------------------------
    // Indicators - Set/Get the style and foreground colour of the 3 indicators
    //  note: uses only foreground colour and puts it's style in the FontStyle
    //  style_n = STE_STYLE_INDIC_[0,1,2]
    //  style = wxSTC_INDIC_PLAIN...wxSTC_INDIC_MAX
    int GetIndicatorStyle(int indic) const           { return GetFontAttr(indic, FALSE); }
    wxColour GetIndicatorForeground(int indic) const { return GetForegroundColour(indic, FALSE); }
      int GetIndicatorForegroundInt(int indic) const { return GetForegroundColourInt(indic, FALSE); }
    
    void SetIndicatorStyle(int indic, int style)                   { SetFontAttr(indic, style); }
    void SetIndicatorForeground(int indic, const wxColour &colour) { SetForegroundColour(indic, colour); }
      void SetIndicatorForegroundInt(int indic, int colour)        { SetForegroundColourInt(indic, colour); }
    
    //-------------------------------------------------------------------------
    // Set or add new initial styles that this class is initialized with

    // add/set an initial style, doesn't update already created StyledTextEditorStyles
    void SetInitStyle( int ste_style, const wxString &name, 
                       int fore_colour, int back_colour, 
                       const wxString &faceName = STE_DEF_FACENAME, 
                       int font_size = STE_DEF_FONTSIZE, 
                       int ste_font_attr = 0,
                       int use_default = STE_STYLE_USEDEFAULT_ALL, 
                       int use_info = STE_STYLE_USES_ALL ) const;

    // set the inital indicators used to initialize this class
    void SetInitIndicator( int ste_indic, const wxString &name, 
                           int fore_colour, int style ) const;

    // append initial styles that may have been added using AddInitStyle
    //   after this was instance was created
    void AppendAddedInitStyles();

    // ------------------------------------------------------------------------
    // helper function to setup the colours for a particular style
    //   usage: stc_style is style for wxStyledTextControl 0...wxSTC_STYLE_MAX
    //          ste_style is style STE_StyleType
    //  (see this function to get a good understanding of this class)
    void SetEditorStyle( int stc_style, int ste_style,
                         const StyledTextEditorStyles& steStyles,
                         StyledTextEditor *editor ) const;

    // ------------------------------------------------------------------------
    // update editors
    virtual void UpdateEditor(StyledTextEditor *editor);

    // ------------------------------------------------------------------------
    // configuration load & save, returns a string filled with error messages (if any)
    wxString LoadConfig(wxConfigBase &config, 
                        const wxString &configRoot  = wxT("/StyledTextEditor"),
                        const wxString &configGroup = wxT("/Styles"));
    void SaveConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/Styles")) const;
    
    // creates a human readable config line, used for SaveConfig
    wxString CreateConfigLine(int style_n) const;
    // reads back config line setting values, returns error message or ""
    //    key is the style name with spaces replaced with '_' and the value is
    //    of the form CreateConfigLine
    wxString ParseConfigLine(const wxString &key, const wxString &value);
    
    // ------------------------------------------------------------------------
    // operators
    StyledTextEditorStyles& operator = (const StyledTextEditorStyles& styles)
    {
        if ( (*this) != styles )
            Ref(styles);
        return *this;
    }

    bool operator == (const StyledTextEditorStyles& styles) const
        { return m_refData == styles.m_refData; }
    bool operator != (const StyledTextEditorStyles& styles) const
        { return m_refData != styles.m_refData; }    
    
    // write the internal style strings to a file (not for general usage)
    void DumpInternalStyleStrings(const wxString &fileName) const;
        
protected:
    // functions to work with internal representation of style string
    int FindNthVal(int n, const wxString &style) const;
    wxString GetStringVal(int n, const wxString &style) const;
    int GetIntVal(int n, const wxString &style) const;
    void SetStringVal(int n, const wxString &val, wxString &style) const;
    void SetIntVal(int n, int val, wxString &style) const;
    
    // functions to get/set styles as generic types
    int FindNthStyle(int style_n) const;

    wxString GetStyleString(int style_n, bool use_default=TRUE) const;
    wxString GetStyleStringVal(int style_n, int nth, bool use_default = TRUE) const;
    int GetStyleIntVal(int style_n, int nth, bool use_default = TRUE) const;
    void SetStyleString(int style_n, const wxString &style);
    void SetStyleStringVal(int style_n, int nth, const wxString &val);
    void SetStyleIntVal(int style_n, int nth, int val);

    wxString CreateInternalStyleString( const wxString &name, 
                                        int fore_colour, int back_colour, 
                                        const wxString &faceName = STE_DEF_FACENAME, 
                                        int font_size = STE_DEF_FONTSIZE, 
                                        int ste_font_attr = 0,
                                        int use_default = STE_STYLE_USEDEFAULT_ALL, 
                                        int use_info = STE_STYLE_USES_ALL) const;
};

//----------------------------------------------------------------------------
// StyledTextEditorLanguage - base class for storing language information
// for the Scintilla lexers
//----------------------------------------------------------------------------

// Word lists and their styles of the words for the lexers
typedef struct STE_LexerWords    
{
    int style;            // wxSTC style used for the words
    const wxChar* words;  // A list of words, for cpp "and and_eq asm auto..."
} STE_LexerWords;
// Block start and end (ie. {}) and the styles for the start/end blocks
typedef struct STE_LexerBlock  
{
    int start_style;      // wxSTC style to use for block start
    const wxChar* start;  // for cpp "{"
    int end_style;        // wxSTC style to use for block end
    const wxChar* end;    // for cpp "}"
} STE_LexerBlock;
// Comments for the lexers or NULL for none
typedef struct STE_LexerComments
{
    int blockAtLineStart;
    const wxChar* block;       // for cpp "//"
    const wxChar* boxStart;    // for cpp "/*"
    const wxChar* boxMiddle;   // for cpp "*"
    const wxChar* boxEnd;      // for cpp "*/"
    const wxChar* streamStart; // for cpp "/*"
    const wxChar* streamEnd;   // for cpp "*/"
} STE_LexerComments;
// Preprocessor symbols used for the lexers or NULL for none
typedef struct STE_LexerPreproc
{
    const wxChar* symbol;      // for cpp "#"
    const wxChar* boxStart;    // for cpp "if ifdef ifndef"
    const wxChar* boxMiddle;   // for cpp "else elif"
    const wxChar* boxEnd;      // for cpp "endif"
} STE_LexerPreproc;
// A complete description for the lexer languages 
typedef struct STE_Language
{
    const wxChar* name;               // readable name of the language
    int lexer;                        // wxSTC lexer number eg. wxSTC_LEX_CPP 
    const wxChar* filePattern;        // file extensions, "*.c;*.cc;*.cpp..."
    int* styles;                      // map Scintilla styles to STE, styles[STC] = STE
    int  styles_count;                // number of styles mapped
    const STE_LexerWords* words;      // may be null for no words
    int words_count;                  // number of words
    const STE_LexerComments* comment; // may be null for no comments
    const STE_LexerBlock*    block;   // may be null for no blocks
    const STE_LexerPreproc*  preproc; // may be null for no preprocessor 
    int folds;                        // what folds are available STE_FOLD_XXX
    int flags;                        // user defined flags
    //int m_indent;
    //int m_longline;
} STE_Language;

//----------------------------------------------------------------------------
// StyledTextEditorLangs - ref counted languages for the StyledTextEditor
//                         probably only want/need one of these
//                         the only thing you can set is the filepatterns
//
//   attach to an editor using StyledTextEditor::RegisterLanguages 
//----------------------------------------------------------------------------

class StyledTextEditorLangs : public StyledTextEditorPrefBase
{
public:
    StyledTextEditorLangs(bool create = FALSE) { if (create) Create(); }
    StyledTextEditorLangs(const StyledTextEditorLangs &langs) { Create(langs); }
    virtual ~StyledTextEditorLangs() {}
    bool Ok() const { return m_refData != NULL; }
    bool Create();                                   // (re)create as new
    bool Create(const StyledTextEditorLangs &other); // make a Refed copy of other
    void Copy(const StyledTextEditorLangs &other);   // make a full copy
    void Reset();                                    // reset to default vals
    void Destroy() { UnRef(); }

    // Get the number of different languages 
    int GetCount() const;
    
    // Find what language has the extension
    int FindLanguageByFilename(const wxString& fileName) const;
        
    // Get the name of the language
    wxString GetName(int lang_n) const;
    // Get the file extensions to use for this language, "*.c;*.cpp;*.h..."
    wxString GetFilePattern(int lang_n) const;
    // Get a file filter for the language "Python (py,pyw) | *.py;*.pyw"
    wxString GetFileFilter(int lang_n) const;
    // Get the lexer to use for wxSTC
    int GetLexer(int lang_n) const;
    // Get the number of styles defined for the lexer
    int GetStyleCount(int lang_n) const;
    // Get what style to use for this language, style_n = 0...GetStyleCount()
    //    returns a style for StyledTextEditorStyles to use or, -1 if not used
    int GetStyleType(int lang_n, int style_n) const;
    // Get the number of keywords for the style
    int GetKeyWordsCount(int lang_n) const;
    // Get the words used for this style or NULL if none
    wxString GetKeyWords(int lang_n, int style_n) const;
    // Get the chararacters used for the start and end of blocks eg, "{}" for c
    wxString GetBlockStart(int lang_n) const;
    wxString GetBlockEnd(int lang_n) const;
    // Get what preprocessor symbols are used
    wxString GetPreprocessorSymbol(int lang_n) const;
    wxString GetPreprocessorStart(int lang_n) const;
    wxString GetPreprocessorMid(int lang_n) const;
    wxString GetPreprocessorEnd(int lang_n) const;
    // Get the folds used for this language
    int GetFolds(int lang_n) const;
    //int GetIndent(int lang_n) const;
    //int GetLongLine(int lang_n) const;
    int GetFlags(int lang_n) const;

    // Set the filepatterns to use for the language
    void SetFilePattern(int lang_n, const wxString &filePattern);

    // ------------------------------------------------------------------------
    // Add languages to this, the language is not deleted when done
    // StyledTextEditor::GetGlobalEditorLangs().AddLanguage(STELanguagePYTHON);
    // The STELanguageText is ALWAYS added when this is created and is first

    void AddLanguage(STE_Language* lang);

    // ------------------------------------------------------------------------
    // update editors
    virtual void UpdateEditor( StyledTextEditor *editor );

    // ------------------------------------------------------------------------
    // configuration load & save
    void LoadConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/Languages"));
    void SaveConfig(wxConfigBase &config, 
                    const wxString &configRoot  = wxT("/StyledTextEditor"),
                    const wxString &configGroup = wxT("/Languages")) const;
                    
    // ------------------------------------------------------------------------
    // operators
    StyledTextEditorLangs& operator = (const StyledTextEditorLangs& langs)
    {
        if ( (*this) != langs )
            Ref(langs);
        return *this;
    }

    bool operator == (const StyledTextEditorLangs& langs) const
        { return m_refData == langs.m_refData; }
    bool operator != (const StyledTextEditorLangs& langs) const
        { return m_refData != langs.m_refData; }
};

#endif // _STEPREFS_H_
