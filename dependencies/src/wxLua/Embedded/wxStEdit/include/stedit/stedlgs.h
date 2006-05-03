///////////////////////////////////////////////////////////////////////////////
// File:        stedlgs.h
// Purpose:     Preferences dialog
// Maintainer:  
// Created:     2003-04-28
// RCS-ID:      $Id: stedlgs.h,v 1.58 2004/07/24 20:07:37 john Exp $
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#ifndef _STEDLGS_H_
#define _STEDLGS_H_

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma interface "stedlgs.h"
#endif

class StyledTextEditor;
class wxSpinCtrl;
class wxSpinEvent;

#include "stedit/stedefs.h"
#include "stedit/stedit.h"

class StyledTextEditorPrefDialog;

//-----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPage
//-----------------------------------------------------------------------------
class StyledTextEditorPrefDialogPageBase: public wxPanel
{
public:    
    StyledTextEditorPrefDialogPageBase( StyledTextEditorPrefDialog *owner,
                                        wxWindow *parent, 
                                        wxWindowID winid = -1 )
                            : wxPanel(parent, winid), m_owner(owner) {}
    
    virtual ~StyledTextEditorPrefDialogPageBase() {}

    virtual void GetControlValues() = 0;
    virtual void SetControlValues() = 0;
        
    StyledTextEditorPrefDialog *m_owner;
        
private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageBase);
};

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPagePrefs
//----------------------------------------------------------------------------

class StyledTextEditorPrefDialogPagePrefs: public StyledTextEditorPrefDialogPageBase
{
public:    
    StyledTextEditorPrefDialogPagePrefs( StyledTextEditorPrefDialog *owner,
                                         const StyledTextEditorPrefs& prefs,
                                         wxWindow *parent, 
                                         wxWindowID winid = -1 );
    
    virtual ~StyledTextEditorPrefDialogPagePrefs() {}

    virtual void GetControlValues();
    virtual void SetControlValues();

    wxArrayInt m_prefsToIds;
    StyledTextEditorPrefs m_prefs;

private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrefDialogPagePrefs);
    DECLARE_EVENT_TABLE();
};

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPageStyles
//----------------------------------------------------------------------------

class StyledTextEditorPrefDialogPageStyles: public StyledTextEditorPrefDialogPageBase
{
public:    
    StyledTextEditorPrefDialogPageStyles( StyledTextEditorPrefDialog *owner,
                                          const StyledTextEditorStyles& styles,
                                          const StyledTextEditorLangs& langs, // may be null
                                          wxWindow *parent, 
                                          wxWindowID winid = -1 );
    
    virtual ~StyledTextEditorPrefDialogPageStyles();

    virtual void GetControlValues();
    virtual void SetControlValues();

    void UpdateStyleEditor();
    void OnEvent(wxCommandEvent &event);
    void OnSpinEvent(wxSpinEvent &event);
    void OnMarginClick(wxStyledTextEvent &event);

    wxArrayInt m_styleArray;
    int m_style_max_len;
    int m_current_style;
    int m_last_language_ID;
    wxColourData *m_colourData;
    StyledTextEditor *m_styleEditor;
    int m_style_editor_marker_handle;
    wxComboBox *m_styleComboBox;
    wxCheckBox *m_fontCheckBox;
        wxButton *m_fontButton;
        wxComboBox *m_fontComboBox;
    wxCheckBox *m_fontSizeCheckBox;
        wxSpinCtrl *m_fontSizeSpin;
    wxCheckBox *m_attributesCheckBox;
        wxCheckBox *m_boldCheckBox;
        wxCheckBox *m_underlineCheckBox;
        wxCheckBox *m_italicsCheckBox;
    wxCheckBox *m_fontForeCheckBox;
        wxButton *m_fontForeButton;
    wxCheckBox *m_fontBackCheckBox;
        wxButton *m_fontBackButton;
        
    StyledTextEditorStyles m_styles;
    StyledTextEditorLangs  m_langs;
        
private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageStyles);
    DECLARE_EVENT_TABLE();
};

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPageLangs
//----------------------------------------------------------------------------

class StyledTextEditorPrefDialogPageLangs: public StyledTextEditorPrefDialogPageBase
{
public:    
    StyledTextEditorPrefDialogPageLangs( StyledTextEditorPrefDialog *owner,
                                         const StyledTextEditorLangs& langs, 
                                         const StyledTextEditorStyles& styles, // may be !Ok
                                         wxWindow *parent, 
                                         wxWindowID winid = -1 );
    
    virtual ~StyledTextEditorPrefDialogPageLangs() {}

    virtual void GetControlValues();
    virtual void SetControlValues();

    void OnLanguageChoose(wxCommandEvent &event);
    void OnKeywordsChange(wxCommandEvent &event);

    void SetKeywordTextCtrl();
        
    wxComboBox *m_languageCombo;
    wxTextCtrl *m_filepatternTextCtrl;
    wxListBox  *m_styleListBox;
    wxTextCtrl *m_keywordsTextCtrl;

    StyledTextEditorLangs  m_langs;
    StyledTextEditorStyles m_styles;

private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageLangs);
    DECLARE_EVENT_TABLE();
};

//-----------------------------------------------------------------------------
// StyledTextEditorPrefDialog
//
// A dialog to show notebook pages for the prefs, styles, langs. They can be 
// !Ok which will not make that page shown, but at least one must be valid.
//
// If the parent is derived from a StyledTextEditor then you can change the 
// language of the editor.
// The Apply/Ok button updates all editors attached to the prefs/styles/langs.
//-----------------------------------------------------------------------------
class StyledTextEditorPrefDialog: public wxDialog
{
public:

    StyledTextEditorPrefDialog( wxWindow *parent,
                                wxWindowID win_id,
                                int languageID, // your STE::GetLanguageId()
                                const StyledTextEditorPrefs& prefs,
                                const StyledTextEditorStyles& styles,
                                const StyledTextEditorLangs& langs,
                                long style = wxDEFAULT_DIALOG_STYLE );

    virtual ~StyledTextEditorPrefDialog() {}

    // Get the resultant prefs/styles/langs
    StyledTextEditorPrefs  GetEditorPrefs()  const { return m_prefs; }
    StyledTextEditorStyles GetEditorStyles() const { return m_styles; }
    StyledTextEditorLangs  GetEditorLangs()  const { return m_langs; }
    // Get the language they selected
    int GetLanguageId() const { return m_languageID; }
    void SetLanguageId(int lanuageID) { m_languageID = lanuageID; }
    
    // implementation
    void OnApply(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnOk(wxCommandEvent& event);
    void OnReset(wxCommandEvent& event);
    void OnNotebookPageChanged(wxNotebookEvent &event);

    StyledTextEditorPrefs  m_prefs;         // local copy to modify
    StyledTextEditorStyles m_styles;
    StyledTextEditorLangs  m_langs;

    StyledTextEditorPrefs  m_editorPrefs;   // editor's copy
    StyledTextEditorStyles m_editorStyles;
    StyledTextEditorLangs  m_editorLangs;

    int m_languageID;
    
    wxNotebook *m_noteBook;

private:
    DECLARE_EVENT_TABLE()
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrefDialog)
};

//-----------------------------------------------------------------------------
// StyledTextEditorPropertiesDialog - display info about editor session
//
// File name, size, modified time, language, # lines/chars/words/tabs, LF type
//-----------------------------------------------------------------------------

class StyledTextEditorPropertiesDialog: public wxDialog 
{
public:
    StyledTextEditorPropertiesDialog(StyledTextEditor *editor, long style = 0);

private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPropertiesDialog);
};

//-----------------------------------------------------------------------------
// StyledTextEditorPrintOptionsDialog - show all the STC print options
//   uses the editor to load the current values if parent is of class
//   StyledTextEditor else use SetXXX before calling ShowModal
//   doesn't change the values of the editor on Ok.
//   see StyledTextEditor::ShowPrintOptionsDialog() for usage
//-----------------------------------------------------------------------------

class StyledTextEditorPrintOptionsDialog: public wxDialog 
{
public:
    StyledTextEditorPrintOptionsDialog(wxWindow *parent);

    void SetPrintMagnification( int magnification );
    void SetPrintColourMode( int colour_mode );     // see wxSTC_PRINT_NORMAL...
    void SetPrintWrapMode( bool wrap_lines );

    int  GetPrintMagnification();
    int  GetPrintColourMode();
    bool GetPrintWrapMode();

private:
    DECLARE_ABSTRACT_CLASS(StyledTextEditorPrintOptionsDialog);
};

//-----------------------------------------------------------------------------
// StyledTextEditorFindReplaceDialog - enhanced wxFindReplaceDialog
//-----------------------------------------------------------------------------

extern const wxString StyledTextEditorFindReplaceDialogNameStr;

class StyledTextEditorFindReplaceDialog : public wxDialog
{
public:
    StyledTextEditorFindReplaceDialog() { Init(); }

    StyledTextEditorFindReplaceDialog( wxWindow *parent,
                                       StyledTextEditorFindReplaceData *data,
                                       const wxString& title,
                                       int style = 0, 
                                       const wxString &name = StyledTextEditorFindReplaceDialogNameStr)
    {
        Init();
        (void)Create(parent, data, title, style, name);
    }

    bool Create( wxWindow *parent,
                 StyledTextEditorFindReplaceData *data,
                 const wxString& title,
                 int style = 0,
                 const wxString &name = StyledTextEditorFindReplaceDialogNameStr );

    virtual ~StyledTextEditorFindReplaceDialog();

    // find dialog data access, data should never be NULL
    const StyledTextEditorFindReplaceData *GetData() const { return m_findReplaceData; }
    void  SetData(StyledTextEditorFindReplaceData *data);
    
    // implementation
    void UpdateButtons();            // enable/disable buttons as appropriate
    void SelectFindString();         // select the find string in the combo
    int  GetDialogFindFlags() const { return m_flags; }
    void UpdateDialogFindFlags();
    
    void AddComboBoxString(const wxString &str, wxComboBox *combo);    
    
protected:
    void SendEvent(const wxEventType& evtType);
    void Send(wxFindDialogEvent& event);

    void OnButton(wxCommandEvent& event);
    void OnFindComboText(wxCommandEvent &event);
    void OnCheckBox(wxCommandEvent &event);
    void OnActivate(wxActivateEvent &event);
    void OnCloseWindow(wxCloseEvent& event);

    StyledTextEditorFindReplaceData *m_findReplaceData;

    int m_flags;
    wxString m_lastSearch;

    wxComboBox *m_findCombo;
    wxComboBox *m_replaceCombo;

    wxCheckBox *m_wholewordCheckBox;
    wxCheckBox *m_ignorecaseCheckBox;
    wxCheckBox *m_backwardsCheckBox;
    wxCheckBox *m_wordstartCheckBox;
    wxCheckBox *m_regexCheckBox;
    wxCheckBox *m_wraparoundCheckBox;

    wxRadioButton *m_scopewholeRadioButton;
    wxRadioButton *m_scopecursorRadioButton;
    wxRadioButton *m_scopealldocsRadioButton;

    wxButton *m_findButton;
    wxButton *m_replaceButton;
    wxButton *m_replaceFindButton;
    wxButton *m_replaceAllButton;

private:
    void Init();    
    DECLARE_DYNAMIC_CLASS(StyledTextEditorFindReplaceDialog)
    DECLARE_EVENT_TABLE()
};

#endif // _STEDLGS_H_
