///////////////////////////////////////////////////////////////////////////////
// File:        stcdlgs.cpp
// Purpose:     Preferences dialog
// Maintainer:  
// Created:     2003-04-28
// RCS-ID:      $Id: stedlgs.cpp,v 1.91 2004/07/24 20:07:37 john Exp $
// Copyright:   (c) John Labenski, Otto Wyss
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
    #pragma implementation "stedlgs.h"
#endif

// For compilers that support precompilation, includes <wx/wx.h>.
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

//#include "wx/accel.h"    // accelerator support
//#include "wx/string.h"   // strings support
#include "wx/fontenum.h"   // font support
#include "wx/colordlg.h"
#include "wx/fontdlg.h"

#include "stedit/stedlgs.h"
#include "stedlgs_wdr.h"

#include "wx/datetime.h"
#include "wx/filename.h"    // wxFileName
#include <sys/types.h>      // to get filesize
#include <sys/stat.h>

// Visual C debug memory leak check code
#if defined(__VISUALC__)
    #ifdef _DEBUG
    #define new DEBUG_NEW
    #endif
#endif // __VISUALC__

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPageBase
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageBase, wxPanel);

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPagePrefs
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrefDialogPagePrefs, StyledTextEditorPrefDialogPageBase);

BEGIN_EVENT_TABLE(StyledTextEditorPrefDialogPagePrefs, StyledTextEditorPrefDialogPageBase)
END_EVENT_TABLE()

StyledTextEditorPrefDialogPagePrefs::StyledTextEditorPrefDialogPagePrefs( StyledTextEditorPrefDialog *owner,
                                                                          const StyledTextEditorPrefs& prefs,
                                                                          wxWindow *parent, 
                                                                          wxWindowID winid )
                              : StyledTextEditorPrefDialogPageBase(owner, parent, winid) 
{
    m_prefs = prefs;
    wxCHECK_RET(m_prefs.Ok(), wxT("Invalid preferences"));
    
    StyledTextEditorPrefPanel(this, TRUE, TRUE);
    
    // The IDs are from wxDesigner, may be out of order, use lookup table
    m_prefsToIds.Add(-1, STE_PREF_MAX);       // may be -1 for not handled
    m_prefsToIds[STE_PREF_SYNTAXHILIGHT]      = ID_STEDLG_SYNTAXHILIGHT_CHECKBOX;
    m_prefsToIds[STE_PREF_WRAPMODE]           = ID_STEDLG_WRAPLINES_CHECKBOX;
    m_prefsToIds[STE_PREF_ZOOM]               = ID_STEDLG_ZOOM_SPINCTRL;
    m_prefsToIds[STE_PREF_VIEWEOL]            = ID_STEDLG_VIEWEOL_CHECKBOX;
    m_prefsToIds[STE_PREF_VIEWWHITESPACE]     = ID_STEDLG_VIEWWHITESPACE_CHECKBOX;
    m_prefsToIds[STE_PREF_INDENTGUIDES]       = ID_STEDLG_INDENTGUIDES_CHECKBOX;
    m_prefsToIds[STE_PREF_EDGEMODE]           = ID_STEDLG_EDGEMODE_CHECKBOX;
    m_prefsToIds[STE_PREF_EDGECOLUMN]         = ID_STEDLG_EDGECOLUMN_SPINCTRL;
    m_prefsToIds[STE_PREF_VIEWLINEMARGIN]     = ID_STEDLG_VIEWLINEMARGIN_CHECKBOX;
    m_prefsToIds[STE_PREF_VIEWMARKERMARGIN]   = ID_STEDLG_VIEWMARKERMARGIN_CHECKBOX;
    m_prefsToIds[STE_PREF_VIEWFOLDMARGIN]     = ID_STEDLG_VIEWFOLDMARGIN_CHECKBOX;
    m_prefsToIds[STE_PREF_USETABS]            = ID_STEDLG_USETABS_CHECKBOX;
    m_prefsToIds[STE_PREF_TABINDENTS]         = ID_STEDLG_TABINDENTS_CHECKBOX;
    m_prefsToIds[STE_PREF_TABWIDTH]           = ID_STEDLG_TABWIDTH_SPINCTRL;
    m_prefsToIds[STE_PREF_INDENTWIDTH]        = ID_STEDLG_INDENTWIDTH_SPINCTRL;
    m_prefsToIds[STE_PREF_BACKSPACEUNINDENTS] = ID_STEDLG_BACKSPACEUNINDENTS_CHECKBOX;
    m_prefsToIds[STE_PREF_AUTOINDENT]         = ID_STEDLG_AUTOINDENT_CHECKBOX;
    m_prefsToIds[STE_PREF_CARETLINEVISIBLE]   = ID_STEDLG_CARETLINEVISIBLE_CHECKBOX;
    m_prefsToIds[STE_PREF_CARETWIDTH]         = ID_STEDLG_CARETWIDTH_SPINCTRL;
    m_prefsToIds[STE_PREF_CARETPERIOD]        = ID_STEDLG_CARETPERIOD_SPINCTRL;
    m_prefsToIds[STE_PREF_EOLMODE]            = ID_STEDLG_EOLMODE_COMBO;
    m_prefsToIds[STE_PREF_PRINTMAGNIFICATION] = ID_STEDLG_PRINTMAGNIFICATION_SPINCTRL;
    m_prefsToIds[STE_PREF_PRINTCOLOURMODE]    = ID_STEDLG_PRINTCOLOURMODE_COMBO;
    m_prefsToIds[STE_PREF_PRINTWRAPMODE]      = ID_STEDLG_PRINTWRAPMODE_CHECKBOX;
    m_prefsToIds[STE_PREF_FOLDCOMPACT]        = ID_STEDLG_FOLDCOMPACT_CHECKBOX;
    m_prefsToIds[STE_PREF_FOLDSTYLE]          = ID_STEDLG_FOLDSTYLE_COMBO;
    
    SetControlValues();
}

void StyledTextEditorPrefDialogPagePrefs::GetControlValues()
{
    for (int n=0; n<STE_PREF_MAX; n++)
    {
        if (m_prefsToIds[n] < 0) // may be -1 for not handled
            continue;
        
        wxWindow *win = FindWindowById(m_prefsToIds[n], this);

        if (win == NULL)
            continue;
        
        if (wxDynamicCast(win, wxCheckBox))
            m_prefs.SetPrefBool(n, ((wxCheckBox*)win)->GetValue());
        else if (wxDynamicCast(win, wxSpinCtrl))
            m_prefs.SetPref(n, ((wxSpinCtrl*)win)->GetValue());
        else if (wxDynamicCast(win, wxComboBox))
            m_prefs.SetPref(n, ((wxComboBox*)win)->GetSelection());
        else
            wxFAIL_MSG(wxT("Unknown control in StyledTextEditorPrefDialogPagePrefs::GetControlValues"));
    }
}

void StyledTextEditorPrefDialogPagePrefs::SetControlValues()
{
    for (int n=0; n<STE_PREF_MAX; n++)
    {
        if (m_prefsToIds[n] < 0) // may be -1 for not handled
            continue;
        
        wxWindow *win = FindWindowById(m_prefsToIds[n], this);
        
        if (win == NULL)
            continue;
        
        if (wxDynamicCast(win, wxCheckBox))
            ((wxCheckBox*)win)->SetValue(m_prefs.GetPrefBool(n));
        else if (wxDynamicCast(win, wxSpinCtrl))
            ((wxSpinCtrl*)win)->SetValue(m_prefs.GetPref(n));
        else if (wxDynamicCast(win, wxComboBox))
            ((wxComboBox*)win)->SetSelection(m_prefs.GetPref(n));
        else
            wxFAIL_MSG(wxT("Unknown control in StyledTextEditorPrefDialogPagePrefs::SetControlValues"));
    }
}

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPageStyles
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageStyles, StyledTextEditorPrefDialogPageBase);

BEGIN_EVENT_TABLE(StyledTextEditorPrefDialogPageStyles, StyledTextEditorPrefDialogPageBase)
    EVT_BUTTON  ( -1, StyledTextEditorPrefDialogPageStyles::OnEvent )
    EVT_COMBOBOX( -1, StyledTextEditorPrefDialogPageStyles::OnEvent )
    EVT_CHECKBOX( -1, StyledTextEditorPrefDialogPageStyles::OnEvent )
    EVT_SPINCTRL( -1, StyledTextEditorPrefDialogPageStyles::OnSpinEvent )

    EVT_STC_MARGINCLICK(ID_STEDLG_STYLE_EDITOR, StyledTextEditorPrefDialogPageStyles::OnMarginClick)
END_EVENT_TABLE()

StyledTextEditorPrefDialogPageStyles::StyledTextEditorPrefDialogPageStyles(
                                        StyledTextEditorPrefDialog *owner,
                                        const StyledTextEditorStyles& styles,
                                        const StyledTextEditorLangs& langs, // may be null 
                                        wxWindow *parent, 
                                        wxWindowID winid )
                      : StyledTextEditorPrefDialogPageBase(owner, parent, winid) 
{
    m_styles = styles;
    m_langs = langs;
    wxCHECK_RET(m_styles.Ok(), wxT("Invalid styles")); // langs may be NULL
    
    m_last_language_ID = -1;
    m_style_editor_marker_handle = 0;
    m_style_max_len = 22;
    m_current_style = STE_STYLE_TEXT;

    m_colourData = new wxColourData;
    m_colourData->SetChooseFull(TRUE);
    for (int i = 0; i < 16; i++)
        m_colourData->SetCustomColour(i, wxColour(i*16, i*16, i*16));
    
    StyledTextEditorOptions options;   
    m_styleEditor = new StyledTextEditor(this, ID_STEDLG_STYLE_EDITOR, 
                                         wxDefaultPosition, wxSize(200, 150),
                                         0, options);
#if wxUSE_TOOLTIPS    
    m_styleEditor->SetToolTip(wxT("Choose a style to modify by clicking margin, ")
                              wxT("current style is marked with a red circle, ")
                              wxT("styles used for current language are marked with a +."));
#endif //wxUSE_TOOLTIPS    
    m_styleEditor->SetModEventMask(0);
    m_styleEditor->RegisterStyles(m_styles);

    // setup styles and dummy lexer
    m_styleEditor->SetStyleBits(7);
    m_styleEditor->SetLexer(wxSTC_LEX_CONTAINER);
    // line numbers
    //m_styleEditor->SetMarginType(StyledTextEditor::marginNumber, wxSTC_MARGIN_NUMBER);
    m_styleEditor->SetMarginWidth(StyledTextEditor::marginNumber, m_styleEditor->TextWidth(wxSTC_STYLE_LINENUMBER, wxT("_199")));
    // marker magin
    //m_styleEditor->SetMarginType(StyledTextEditor::marginMarker, wxSTC_MARGIN_SYMBOL);
    m_styleEditor->SetMarginWidth(StyledTextEditor::marginMarker, 16);
    m_styleEditor->MarkerDefine(0, wxSTC_MARK_CIRCLE, *wxBLACK, *wxRED);
    m_styleEditor->MarkerDefine(1, wxSTC_MARK_PLUS, *wxBLACK, *wxWHITE);
    //m_styleEditor->MarkerDefine(1, wxSTC_MARK_SHORTARROW, *wxBLACK, *wxWHITE);
    m_styleEditor->SetMarginSensitive(StyledTextEditor::marginMarker, TRUE);
    // fold margin
    //m_styleEditor->SetMarginType(StyledTextEditor::marginFold, wxSTC_MARGIN_SYMBOL);
    //m_styleEditor->SetMarginMask(StyledTextEditor::marginFold, wxSTC_MASK_FOLDERS);
    m_styleEditor->SetMarginWidth(StyledTextEditor::marginFold, 16);
    // edge colour
    m_styleEditor->SetEdgeMode(wxSTC_EDGE_LINE);
    m_styleEditor->SetEdgeColumn(80);
    // add marker
    m_style_editor_marker_handle = m_styleEditor->MarkerAdd(0, 0);
    
    StyledTextEditorStylePanel( this, TRUE, TRUE );

    m_styleComboBox      = (wxComboBox *)FindWindowById(ID_STEDLG_STYLE_COMBO, this);
    m_fontCheckBox       = (wxCheckBox *)FindWindowById(ID_STEDLG_FONT_CHECKBOX, this);
    m_fontButton         = (wxButton   *)FindWindowById(ID_STEDLG_FONT_BUTTON, this);
    m_fontComboBox       = (wxComboBox *)FindWindowById(ID_STEDLG_FONT_COMBO, this);
    m_fontSizeCheckBox   = (wxCheckBox *)FindWindowById(ID_STEDLG_FONTSIZE_CHECKBOX, this);
    m_fontSizeSpin       = (wxSpinCtrl *)FindWindowById(ID_STEDLG_FONTSIZE_SPINCTRL, this);
    m_attributesCheckBox = (wxCheckBox *)FindWindowById(ID_STEDLG_ATTRIBUTES_CHECKBOX, this);
    m_boldCheckBox       = (wxCheckBox *)FindWindowById(ID_STEDLG_BOLD_CHECKBOX, this);
    m_underlineCheckBox  = (wxCheckBox *)FindWindowById(ID_STEDLG_UNDERLINE_CHECKBOX, this);
    m_italicsCheckBox    = (wxCheckBox *)FindWindowById(ID_STEDLG_ITALICS_CHECKBOX, this);
    m_fontForeCheckBox   = (wxCheckBox *)FindWindowById(ID_STEDLG_FONTFORE_CHECKBOX, this);
    m_fontForeButton     = (wxButton   *)FindWindowById(ID_STEDLG_FONTFORE_BUTTON, this);
    m_fontBackCheckBox   = (wxCheckBox *)FindWindowById(ID_STEDLG_FONTBACK_CHECKBOX, this);
    m_fontBackButton     = (wxButton   *)FindWindowById(ID_STEDLG_FONTBACK_BUTTON, this);

    m_styleComboBox->Clear();

    m_styleArray = m_styles.GetStylesArray(TRUE);
    wxArrayString styleStrings;
    size_t n = 0, count = m_styleArray.GetCount();
    m_style_max_len = 10;

    // find max length of a style name
    for (n = 0; n < count; n++)
    {
        styleStrings.Add(m_styles.GetStyleName(m_styleArray[n]));
        if ((int)styleStrings[n].Len() > m_style_max_len - 2)
            m_style_max_len = styleStrings[n].Len() + 2;
    }        

    for (n = 0; n < count; n++)
    {
        m_styleComboBox->Append(styleStrings[n]);

        m_styleEditor->AddText(styleStrings[n] + 
                               wxString(wxT(' '), m_style_max_len - styleStrings[n].Length()) +
                               m_styles.CreateConfigLine(m_styleArray[n]) + 
                               wxT("\n"));

        if (n == STE_STYLETYPE_LANG_LAST)
            m_styleEditor->AddText(wxT("\n"));
    }
    
    m_styleComboBox->SetSelection(0);
    m_current_style = m_styleArray[0];
    m_styleEditor->SetReadOnly(TRUE);

    m_fontComboBox->Clear();
    wxFontEnumerator fontEnum;
    fontEnum.EnumerateFacenames(wxFONTENCODING_SYSTEM, TRUE);
    wxArrayString *faceNames = fontEnum.GetFacenames();
    faceNames->Sort();
    for (n = 0; n < faceNames->GetCount(); n++) 
        m_fontComboBox->Append(wxT("*") + faceNames->Item(n));
    
    SetControlValues();
}

StyledTextEditorPrefDialogPageStyles::~StyledTextEditorPrefDialogPageStyles() 
{
    if (m_colourData) delete m_colourData;
}

void StyledTextEditorPrefDialogPageStyles::OnEvent(wxCommandEvent &event)
{
    switch (event.GetId())
    {
        case ID_STEDLG_STYLE_COMBO :
        {
            int sel = event.GetInt();
            m_styleEditor->GotoLine(sel <= STE_STYLETYPE_LANG_LAST ? sel : sel+1);
            break;
        }
        // Font facename ------------------------------------------------------
        case ID_STEDLG_FONT_CHECKBOX :
        {
            m_styles.SetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FACENAME, event.IsChecked());
            break;
        }
        case ID_STEDLG_FONT_BUTTON :
        {
            wxFontData data;
            data.EnableEffects(FALSE);
            data.SetAllowSymbols(FALSE);
            data.SetInitialFont(m_styles.GetFont(m_current_style));
            wxFontDialog dialog(this, data);
            if (dialog.ShowModal() == wxID_OK)
            {
                m_styles.SetFont(m_current_style, dialog.GetFontData().GetChosenFont());
            }
            break;
        }
        case ID_STEDLG_FONT_COMBO :
        {
            m_styles.SetFaceName(m_current_style, m_fontComboBox->GetStringSelection().AfterLast(wxT('*')));
            break;
        }
        // Font size  ---------------------------------------------------------
        case ID_STEDLG_FONTSIZE_CHECKBOX :
        {
            m_styles.SetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FONTSIZE, event.IsChecked());
            break;
        }
        case ID_STEDLG_FONTSIZE_SPINCTRL :
        {
            m_styles.SetSize(m_current_style, event.GetInt());
            break;
        }
        // Font attributes ----------------------------------------------------
        case ID_STEDLG_ATTRIBUTES_CHECKBOX :
        {
            m_styles.SetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FONTSTYLE, event.IsChecked());
            break;
        }
        case ID_STEDLG_BOLD_CHECKBOX :
        {
            m_styles.SetBold(m_current_style, event.IsChecked());
            break;
        }
        case ID_STEDLG_ITALICS_CHECKBOX :
        {
            m_styles.SetItalic(m_current_style, event.IsChecked());
            break;
        }
        case ID_STEDLG_UNDERLINE_CHECKBOX :
        {
            m_styles.SetUnderlined(m_current_style, event.IsChecked());
            break;
        }
        // Font colours -------------------------------------------------------
        case ID_STEDLG_FONTFORE_CHECKBOX :
        {
            m_styles.SetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FORECOLOUR, event.IsChecked());
            break;
        }
        case ID_STEDLG_FONTFORE_BUTTON :
        {
            m_colourData->SetColour(m_styles.GetForegroundColour(m_current_style));
            wxColourDialog dialog(this, m_colourData);
            dialog.SetTitle(_T("Choose the font's foreground colour"));
            if (dialog.ShowModal() == wxID_OK)
            {
                *m_colourData = dialog.GetColourData();
                m_styles.SetForegroundColour(m_current_style, m_colourData->GetColour());
            }
            break;
        }
        case ID_STEDLG_FONTBACK_CHECKBOX :
        {
            m_styles.SetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_BACKCOLOUR, event.IsChecked());
            break;
        }
        case ID_STEDLG_FONTBACK_BUTTON :
        {
            m_colourData->SetColour(m_styles.GetBackgroundColour(m_current_style));
            wxColourDialog dialog(this, m_colourData);
            dialog.SetTitle(_T("Choose the font's background colour"));
            if (dialog.ShowModal() == wxID_OK)
            {
                *m_colourData = dialog.GetColourData();
                m_styles.SetBackgroundColour(m_current_style, m_colourData->GetColour());
            }
            break;
        }
        
        default : break;
    }
    
    GetControlValues();
    SetControlValues();
}

void StyledTextEditorPrefDialogPageStyles::OnSpinEvent( wxSpinEvent &event )
{
    OnEvent( *((wxCommandEvent*)&event) );
}

void StyledTextEditorPrefDialogPageStyles::OnMarginClick( wxStyledTextEvent &event )
{
    if (event.GetMargin() != StyledTextEditor::marginMarker)
        return;
    
    int line = m_styleEditor->LineFromPosition(event.GetPosition());
    //int line = event.GetLine();   - not implemented in wxSTC

    if (line > (int)m_styleArray.GetCount()+1)
        return;
    
    if (m_styleEditor->MarkerLineFromHandle(m_style_editor_marker_handle) != line)
    {
        m_styleEditor->MarkerDeleteHandle(m_style_editor_marker_handle);
        m_style_editor_marker_handle = m_styleEditor->MarkerAdd(line, 0);
        int style_n = line <= STE_STYLETYPE_LANG_LAST ? line : line - 1;
        m_styleComboBox->SetSelection(style_n);
    
        GetControlValues();
        SetControlValues();
    }
}

void StyledTextEditorPrefDialogPageStyles::UpdateStyleEditor()
{
    //m_styleEditor->ClearAllIndicators(); see below 
    
    for (int n = 0; n < (int)m_styleArray.GetCount(); n++)
    {
        int style = m_styleArray[n];
        m_styles.SetEditorStyle(n, style, m_styles, m_styleEditor);

        int line = (n <= STE_STYLETYPE_LANG_LAST) ? n : n + 1;
    
        int pos = m_styleEditor->PositionFromLine(line);
        int line_len = m_styleEditor->GetLine(line).Length();
        
        wxString oldConfig = m_styleEditor->GetTextRange(pos + m_style_max_len, pos + line_len - 1);
        wxString curConfig = wxT("AaBbCcDdEeFfGg 1234567890 ~`!@#$%^&*()[]{},./;'<>?:\"");
        //m_styles->CreateConfigLine(style);
        
        if (oldConfig != curConfig)
        {
            m_styleEditor->SetTargetStart(pos + m_style_max_len);
            m_styleEditor->SetTargetEnd(pos + line_len - 1);
            m_styleEditor->ReplaceTarget(curConfig);
            line_len = m_styleEditor->GetLine(line).Length();
        }
        
        if (line == STE_STYLETYPE_LANG_LAST+1)
            line_len += m_styleEditor->GetLine(line++).Length();

        m_styleEditor->StartStyling(pos, 0xff);
        m_styleEditor->SetStyling(line_len, n);
        
/*      // Can't do this since using 7 style bits
        if ( (style == STE_STYLE_INDIC_0) || (style == STE_STYLE_INDIC_1) ||
             (style == STE_STYLE_INDIC_2) )
        {
            m_styleEditor->SetIndicator(pos, line_len, wxSTC_INDIC0_MASK+(style-STE_STYLE_INDIC_0));
        }
*/
    }
}

void StyledTextEditorPrefDialogPageStyles::GetControlValues()
{
    int sel = m_styleComboBox->GetSelection();
    if (sel >= 0)
        m_current_style = m_styleArray[sel];
}

void StyledTextEditorPrefDialogPageStyles::SetControlValues()
{
    int sel = m_styleComboBox->GetSelection();
    if (sel < 0)
        return;
    
    m_current_style = m_styleArray[sel];

    // enable/disable unused items
    int  use_info = m_styles.GetStyleUsage(m_current_style);
    bool use_font = (use_info & STE_STYLE_USES_FONT) != 0;
    bool use_fore = (use_info & STE_STYLE_USES_FORECOLOUR) != 0;
    bool use_back = (use_info & STE_STYLE_USES_BACKCOLOUR) != 0;

    // font name controls   
    bool def_font = m_styles.GetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FACENAME)
                    && (m_current_style != 0);
    m_fontCheckBox->SetValue(def_font);
    //m_fontButton->SetLabel(m_styles->GetFaceName(m_current_style));
    int font_sel = m_fontComboBox->FindString(m_styles.GetFaceName(m_current_style));
    if (font_sel == wxNOT_FOUND)
        font_sel = m_fontComboBox->FindString(wxT("*")+m_styles.GetFaceName(m_current_style));
    if ((font_sel >= 0) && (font_sel != m_fontComboBox->GetSelection()))
        m_fontComboBox->SetSelection(font_sel);
    else if (font_sel == wxNOT_FOUND)
    {
        m_fontComboBox->Append(m_styles.GetFaceName(m_current_style));
        m_fontComboBox->SetSelection(m_fontComboBox->GetCount()-1);
    }
    m_fontCheckBox->Enable(use_font && (m_current_style != 0));
    m_fontButton->Enable(!def_font && use_font);
    m_fontComboBox->Enable(!def_font && use_font);

    // font size controls   
    bool def_fontsize = m_styles.GetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FONTSIZE)
                        && (m_current_style != 0);
    m_fontSizeCheckBox->SetValue(def_fontsize);
    m_fontSizeSpin->SetValue(m_styles.GetSize(m_current_style));
    m_fontSizeCheckBox->Enable(use_font && (m_current_style != 0));
    m_fontSizeSpin->Enable(!def_fontsize && use_font);
    
    // font attributes controls
    bool def_attr = m_styles.GetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FONTSTYLE)
                    && (m_current_style != 0);
    m_attributesCheckBox->SetValue(def_attr);
    m_boldCheckBox->SetValue(m_styles.GetBold(m_current_style));
    m_underlineCheckBox->SetValue(m_styles.GetUnderlined(m_current_style));
    m_italicsCheckBox->SetValue(m_styles.GetItalic(m_current_style));
    m_attributesCheckBox->Enable(use_font && (m_current_style != 0));
    m_boldCheckBox->Enable(!def_attr && use_font);
    m_underlineCheckBox->Enable(!def_attr && use_font);
    m_italicsCheckBox->Enable(!def_attr && use_font);

    // font foreground controls
    bool def_fore = m_styles.GetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_FORECOLOUR)
                    && (m_current_style != 0);
    m_fontForeCheckBox->SetValue(def_fore);
    m_fontForeButton->SetForegroundColour(m_styles.GetBackgroundColour(m_current_style));
    m_fontForeButton->SetBackgroundColour(m_styles.GetForegroundColour(m_current_style));
    m_fontForeCheckBox->Enable(use_fore && (m_current_style != 0));
    m_fontForeButton->Enable(!def_fore && use_fore);

    // font background controls
    bool def_back = m_styles.GetUseDefault(m_current_style, STE_STYLE_USEDEFAULT_BACKCOLOUR)
                    && (m_current_style != 0);
    m_fontBackCheckBox->SetValue(def_back);
    m_fontBackButton->SetForegroundColour(m_styles.GetForegroundColour(m_current_style));
    m_fontBackButton->SetBackgroundColour(m_styles.GetBackgroundColour(m_current_style));
    m_fontBackCheckBox->Enable(use_back && (m_current_style != 0));
    m_fontBackButton->Enable(!def_back && use_back);
  
    m_styleEditor->SetReadOnly(FALSE);
    m_styles.UpdateEditor(m_styleEditor);

    UpdateStyleEditor();

    // put marker on current style
    int marker_line = m_current_style <= STE_STYLETYPE_LANG_LAST ? sel : sel + 1;
    if (m_styleEditor->MarkerLineFromHandle(m_style_editor_marker_handle) != marker_line)
    {
        m_styleEditor->MarkerDeleteHandle(m_style_editor_marker_handle);
        m_style_editor_marker_handle = m_styleEditor->MarkerAdd(marker_line, 0);
    }
    
    // show what styles are used for this language  
    //   note: could use own StyledTextEditorLangs, but if editor doesn't have one
    //         the user can't change it anyway so pretend not to know what styles are used.
    if (m_langs.Ok() && (m_last_language_ID != m_owner->GetLanguageId()))
    {
        m_last_language_ID = m_owner->GetLanguageId();
        m_styleEditor->MarkerDeleteAll(1);
        
        int style_count = m_langs.GetStyleCount(m_last_language_ID);
        
        for (int s_n=0; s_n<style_count; s_n++)
        {
            int s = m_langs.GetStyleType(m_last_language_ID, s_n);
            if (s >= 0)
                m_styleEditor->MarkerAdd(s, 1);
        }
    }

    // caret
    //if (m_prefs) 
    //    m_styleEditor->SetCaretLineVisible(m_prefs->GetCaretLineVisible());
        
    m_styleEditor->SetReadOnly(TRUE);
}

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialogPageLangs
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrefDialogPageLangs, StyledTextEditorPrefDialogPageBase);

BEGIN_EVENT_TABLE(StyledTextEditorPrefDialogPageLangs, StyledTextEditorPrefDialogPageBase)
    EVT_COMBOBOX(ID_STEDLG_LANG_COMBO,   StyledTextEditorPrefDialogPageLangs::OnLanguageChoose)
    EVT_LISTBOX(ID_STEDLG_STYLE_LISTBOX, StyledTextEditorPrefDialogPageLangs::OnKeywordsChange)
END_EVENT_TABLE()

StyledTextEditorPrefDialogPageLangs::StyledTextEditorPrefDialogPageLangs( 
                                        StyledTextEditorPrefDialog *owner,
                                        const StyledTextEditorLangs& langs, 
                                        const StyledTextEditorStyles& styles, // may be null
                                        wxWindow *parent, 
                                        wxWindowID winid )
                      : StyledTextEditorPrefDialogPageBase(owner, parent, winid) 
{
    m_langs = langs;   
    wxCHECK_RET(m_langs.Ok(), wxT("Invalid languages"));
    
    if (styles.Ok())
        m_styles = styles;
    else
        m_styles.Create();
    
    StyledTextEditorLangPanel(this, TRUE, TRUE);

    m_languageCombo       = (wxComboBox*)FindWindowById(ID_STEDLG_LANG_COMBO, this);
    m_filepatternTextCtrl = (wxTextCtrl*)FindWindowById(ID_STEDLG_FILEPATTERN_TEXTCTRL, this);
    m_styleListBox        = (wxListBox *)FindWindowById(ID_STEDLG_STYLE_LISTBOX, this);
    m_keywordsTextCtrl    = (wxTextCtrl*)FindWindowById(ID_STEDLG_KEYWORD_TEXTCTRL, this);

    m_languageCombo->Clear();
    int count = m_langs.GetCount();
    for (int n=0; n<count; n++)
        m_languageCombo->Append(m_langs.GetName(n));

    m_languageCombo->SetSelection(m_owner->GetLanguageId());
    
    SetControlValues();
}

void StyledTextEditorPrefDialogPageLangs::OnLanguageChoose(wxCommandEvent &WXUNUSED(event))
{
    GetControlValues();
    SetControlValues();
}

void StyledTextEditorPrefDialogPageLangs::OnKeywordsChange(wxCommandEvent &WXUNUSED(event))
{
    SetKeywordTextCtrl();
}

void StyledTextEditorPrefDialogPageLangs::GetControlValues()
{
    m_langs.SetFilePattern(m_owner->GetLanguageId(), m_filepatternTextCtrl->GetValue());
    m_owner->m_languageID = m_languageCombo->GetSelection();
}

void StyledTextEditorPrefDialogPageLangs::SetControlValues()
{
    int lang_n = m_languageCombo->GetSelection();
    m_filepatternTextCtrl->SetValue(m_langs.GetFilePattern(lang_n));

    m_styleListBox->Clear();
    int style_count = m_langs.GetStyleCount(lang_n);
    for (int n = 0; n < style_count; n++)
    {
        int style_type = m_langs.GetStyleType(lang_n, n);
        if (style_type >= 0)
        {
            wxString styleName = m_styles.GetStyleName((STE_StyleType)style_type);
            int word_number = style_type - STE_STYLE_WORD1;
            if ((word_number >= 0) && (word_number < m_langs.GetKeyWordsCount(lang_n)))
                styleName += wxT(" (*)");

            m_styleListBox->Append(styleName);
        }
    }
    m_styleListBox->SetSelection(0);

    SetKeywordTextCtrl();
}

void StyledTextEditorPrefDialogPageLangs::SetKeywordTextCtrl()
{
    int lang_n  = m_languageCombo->GetSelection();
    int style_n = m_styleListBox->GetSelection();
    if ((style_n < 0) || (m_langs.GetStyleCount(lang_n) < 1))
        return;
    int style_type  = m_langs.GetStyleType(lang_n, style_n);
    int word_number = style_type - STE_STYLE_WORD1;
    
    if ((word_number >= 0) && (word_number < m_langs.GetKeyWordsCount(lang_n)))
        m_keywordsTextCtrl->SetValue(m_langs.GetKeyWords(lang_n, word_number));
    else
        m_keywordsTextCtrl->SetValue(wxEmptyString);
}

//----------------------------------------------------------------------------
// StyledTextEditorPrefDialog
//----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrefDialog, wxDialog)

BEGIN_EVENT_TABLE(StyledTextEditorPrefDialog, wxDialog)
    EVT_BUTTON(wxID_APPLY,  StyledTextEditorPrefDialog::OnApply)
    EVT_BUTTON(wxID_CANCEL, StyledTextEditorPrefDialog::OnCancel)
    EVT_BUTTON(wxID_OK,     StyledTextEditorPrefDialog::OnOk)
    EVT_BUTTON(wxID_RESET,  StyledTextEditorPrefDialog::OnReset)

    EVT_NOTEBOOK_PAGE_CHANGED  (-1, StyledTextEditorPrefDialog::OnNotebookPageChanged)
END_EVENT_TABLE()

StyledTextEditorPrefDialog::StyledTextEditorPrefDialog( wxWindow *parent,
                                                        wxWindowID win_id,
                                                        int languageID,
                                                        const StyledTextEditorPrefs& prefs,
                                                        const StyledTextEditorStyles& styles,
                                                        const StyledTextEditorLangs& langs,
                                                        long style )
                           : wxDialog( parent, win_id, _T("Editor Preferences"),
                                       wxDefaultPosition, wxDefaultSize, style )
{
    m_languageID = languageID;

    wxCHECK_RET(prefs.Ok()||styles.Ok()||langs.Ok(), wxT("At least one page must be added."));

    m_editorPrefs  = prefs;
    m_editorStyles = styles;
    m_editorLangs  = langs;

    if (m_editorPrefs.Ok())
        m_prefs.Copy(m_editorPrefs);
    if (m_editorStyles.Ok())
        m_styles.Copy(m_editorStyles);
    if (m_editorLangs.Ok())
        m_langs.Copy(m_editorLangs);
    
    wxPanel *panel = new wxPanel(this, -1, wxDefaultPosition, wxDefaultSize,
                                 wxTAB_TRAVERSAL|wxCLIP_CHILDREN|wxNO_BORDER);
    m_noteBook = new wxNotebook(panel, -1, wxDefaultPosition, wxDefaultSize,
                                wxNB_FIXEDWIDTH);

    if (m_prefs.Ok())
    {
        m_noteBook->AddPage(new StyledTextEditorPrefDialogPagePrefs(this, m_prefs, m_noteBook, -1),
                            wxT("Preferences"), FALSE);
    }
    if (m_styles.Ok())
    {
        m_noteBook->AddPage(new StyledTextEditorPrefDialogPageStyles(this, m_styles, m_langs, m_noteBook, -1),
                            wxT("Styles"), FALSE);
    }
    if (m_langs.Ok())
    {
        m_noteBook->AddPage(new StyledTextEditorPrefDialogPageLangs(this, m_langs, m_styles, m_noteBook, -1),
                            wxT("Languages"), FALSE);
    }

    m_noteBook->SetSelection(0);

    // layout the buttons
    wxButton *resetButton = new wxButton(panel, wxID_RESET, _("Default"));
#if wxUSE_TOOLTIPS    
    resetButton->SetToolTip(wxT("Reset this page's values to their default"));
#endif //wxUSE_TOOLTIPS    
    wxButton *okButton = new wxButton(panel, wxID_OK, _("OK"));
    okButton->SetDefault();
    wxButton *cancelButton = new wxButton(panel, wxID_CANCEL, _("Cancel"));
    wxButton *applyButton = new wxButton(panel, wxID_APPLY, _("Apply"));

    wxFlexGridSizer *buttonpane = new wxFlexGridSizer(5, 10, 10);
    buttonpane->AddGrowableCol( 1 );
    buttonpane->Add(resetButton,  0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL);
    buttonpane->Add(1, 1, 1);
    buttonpane->Add(okButton,     0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL);
    buttonpane->Add(cancelButton, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL);
    buttonpane->Add(applyButton,  0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL);

    // set sizer
    wxBoxSizer *panelsizer = new wxBoxSizer(wxVERTICAL);
#if wxMINOR_VERSION > 4    
    panelsizer->Add(m_noteBook, 0, wxEXPAND, 0);  // don't need notesizer for 2.5
#else 
    wxNotebookSizer *noteSizer = new wxNotebookSizer(m_noteBook);
    panelsizer->Add(noteSizer, 0, wxEXPAND, 0);
#endif // wxMINOR_VERSION > 4    

    panelsizer->Add(buttonpane, 0, wxEXPAND|wxTOP|wxLEFT|wxRIGHT|wxBOTTOM, 10);

    panel->SetSizer(panelsizer);
    panelsizer->Fit(this);

    Centre(wxBOTH);
}

void StyledTextEditorPrefDialog::OnApply(wxCommandEvent &WXUNUSED(event))
{
    size_t n, count = m_noteBook->GetPageCount();
    for (n=0; n<count; n++)
    {
        if (wxDynamicCast(m_noteBook->GetPage(n), StyledTextEditorPrefDialogPageBase))
            wxDynamicCast(m_noteBook->GetPage(n), StyledTextEditorPrefDialogPageBase)->GetControlValues();
    }
    
    if (m_editorPrefs.Ok())
    {
        m_editorPrefs.Copy(m_prefs);
        m_editorPrefs.UpdateAllEditors();
    }
    if (m_editorStyles.Ok())
    {
        m_editorStyles.Copy(m_styles);
        m_editorStyles.UpdateAllEditors();
    }
    if (m_editorLangs.Ok())
    {
        m_editorLangs.Copy(m_langs);
        if (wxDynamicCast(GetParent(), StyledTextEditor))
            wxDynamicCast(GetParent(), StyledTextEditor)->SetLanguage(m_languageID);
        m_editorLangs.UpdateAllEditors();
    }
}

void StyledTextEditorPrefDialog::OnCancel(wxCommandEvent &WXUNUSED(event))
{
    EndModal(wxID_CANCEL);
}

void StyledTextEditorPrefDialog::OnOk(wxCommandEvent &event)
{
    OnApply(event);
    EndModal(wxID_OK);
}

void StyledTextEditorPrefDialog::OnReset(wxCommandEvent &WXUNUSED(event))
{
    int n = m_noteBook->GetSelection();
    wxWindow *win = m_noteBook->GetPage(n);
    StyledTextEditorPrefDialogPageBase *prefWin = wxDynamicCast(win, StyledTextEditorPrefDialogPageBase);
    
    if (prefWin)
    {
        if (wxDynamicCast(prefWin, StyledTextEditorPrefDialogPagePrefs))
        {
            m_prefs.Reset();
            prefWin->SetControlValues();
        }
        else if (wxDynamicCast(prefWin, StyledTextEditorPrefDialogPageStyles))
        {
            m_styles.Reset();
            prefWin->SetControlValues();
        }
        else if (wxDynamicCast(prefWin, StyledTextEditorPrefDialogPageLangs))
        {
            m_langs.Reset();
            prefWin->SetControlValues();
        }
    }
}

void StyledTextEditorPrefDialog::OnNotebookPageChanged(wxNotebookEvent &)
{
    // give the styles a kick in case the languageID changed
    wxWindow *win = m_noteBook->GetPage(m_noteBook->GetSelection());
    if (wxDynamicCast(win, StyledTextEditorPrefDialogPageStyles))
        wxDynamicCast(win, StyledTextEditorPrefDialogPageStyles)->SetControlValues();
}

//-----------------------------------------------------------------------------
// StyledTextEditorPropertiesDialog - display info about editor session
//-----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPropertiesDialog, wxDialog);

#define SET_STATTEXT(win_id, val) ((wxStaticText*)FindWindowById(win_id, this))->SetLabel(val)

StyledTextEditorPropertiesDialog::StyledTextEditorPropertiesDialog(StyledTextEditor *edit,
                                                                   long style)
                                 : wxDialog(edit, -1, _("Document Properties"),
                                            wxDefaultPosition, wxDefaultSize,
                                            style | wxDEFAULT_DIALOG_STYLE  ) 
{
    StyledTextEditorPropertiesPanel(this, TRUE, TRUE);
    
    wxString fileName = edit->GetFileName(); 
    
    wxTextCtrl *textCtrl = (wxTextCtrl*)FindWindowById(ID_STEPROP_FILENAME_TEXTCTRL, this);
    textCtrl->SetValue(fileName);

    wxFileName fName(fileName);    
    bool exists = fName.FileExists();
        
    wxStructStat statstr;
    wxDateTime dtOpened, dtAccessed, dtModified, dtCreated;
    if (exists)
    {
        wxStat(fileName, &statstr);
        fName.GetTimes(&dtAccessed, &dtModified, &dtCreated);
        SET_STATTEXT(ID_STEPROP_FILESIZE_TEXT, wxString::Format(wxT("%ld bytes"), (long)statstr.st_size));
    }
    else
        SET_STATTEXT(ID_STEPROP_FILESIZE_TEXT, wxT("<Unknown>"));
    
    dtOpened = edit->GetFileModificationTime();
    SET_STATTEXT(ID_STEPROP_FILEOPENED_TEXT,   dtOpened.IsValid()   ? dtOpened.FormatTime()   : wxT("Not originally loaded from disk"));
    SET_STATTEXT(ID_STEPROP_FILEMODIFIED_TEXT, dtModified.IsValid() ? dtModified.FormatTime() : wxT("<Unknown>"));
    SET_STATTEXT(ID_STEPROP_FILEACCESSED_TEXT, dtAccessed.IsValid() ? dtAccessed.FormatTime() : wxT("<Unknown>"));
    SET_STATTEXT(ID_STEPROP_FILECREATED_TEXT,  dtCreated.IsValid()  ? dtCreated.FormatTime()  : wxT("<Unknown>"));
    
    SET_STATTEXT(ID_STEPROP_LANGUAGE_TEXT, edit->GetEditorLangs().Ok() ? edit->GetEditorLangs().GetName(edit->GetLanguageId()) : wxT("<Unknown>"));

    SET_STATTEXT(ID_STEPROP_NUMLINES_TEXT, wxString::Format(wxT("%d"), edit->GetLineCount()));
    SET_STATTEXT(ID_STEPROP_NUMCHARS_TEXT, wxString::Format(wxT("%d"), edit->GetTextLength()));
    SET_STATTEXT(ID_STEPROP_NUMWORDS_TEXT, wxString::Format(wxT("%d"), edit->GetWordCount()));

    int crlf = 0, cr = 0, lf = 0, tabs = 0;
    edit->GetEOLCount(&crlf, &cr, &lf, &tabs);    
    SET_STATTEXT(ID_STEPROP_NUMTABS_TEXT, wxString::Format(wxT("%d"), tabs));
    
    wxString eolStr;
    if (crlf > 0) 
        eolStr += wxString::Format(wxT("CRLF (DOS/Win)=%d"), crlf);
    if (cr > 0) 
    {
        if (crlf > 0)
            eolStr += wxT(", ");
        
        eolStr += wxString::Format(wxT("CR (Mac)=%d"), cr);
    }
    if (lf > 0)
    {
        if ((crlf > 0) || (cr > 0))
            eolStr += wxT(", ");
        
        eolStr += wxString::Format(wxT("LF (Unix)=%d"), lf);
    }
    if (eolStr.IsEmpty())
        eolStr = wxT("none");
    
    SET_STATTEXT(ID_STEPROP_EOLCHARS_TEXT, eolStr);

    Centre(wxBOTH);
    ShowModal();
}

//-----------------------------------------------------------------------------
// StyledTextEditorPrintOptionsDialog - display STC printer options
//-----------------------------------------------------------------------------
IMPLEMENT_ABSTRACT_CLASS(StyledTextEditorPrintOptionsDialog, wxDialog);

StyledTextEditorPrintOptionsDialog::StyledTextEditorPrintOptionsDialog(wxWindow *parent)
                                   :wxDialog(parent, -1, _("Printout options"),
                                             wxDefaultPosition, wxDefaultSize,
                                             wxDEFAULT_DIALOG_STYLE|wxDIALOG_MODAL) 
{
    StyledTextEditorPrintOptionsPanel(this, TRUE, TRUE);
    
    if (wxDynamicCast(parent, StyledTextEditor))
    {
        StyledTextEditor *edit = (StyledTextEditor*)parent;
        SetPrintMagnification(edit->GetPrintMagnification());
        SetPrintColourMode(edit->GetPrintColourMode());
        SetPrintWrapMode(edit->GetPrintWrapMode() == wxSTC_WRAP_WORD);
    }
    else
    {
        SetPrintMagnification(-2);
        SetPrintColourMode(wxSTC_PRINT_COLOURONWHITE);
        SetPrintWrapMode(FALSE);
    }
    
    Centre(wxBOTH);
}

void StyledTextEditorPrintOptionsDialog::SetPrintMagnification( int val )
{
    ((wxSpinCtrl*)FindWindow(ID_STEDLG_PRINTMAGNIFICATION_SPINCTRL))->SetValue(val);
}
void StyledTextEditorPrintOptionsDialog::SetPrintColourMode( int val )
{
    wxCHECK_RET((val >= 0) && (val < ((wxComboBox*)FindWindow(ID_STEDLG_PRINTCOLOURMODE_COMBO))->GetCount()),
                wxT("Invalid selection in StyledTextEditorPrintOptionsDialog::SetPrintColourMode"));
    ((wxComboBox*)FindWindow(ID_STEDLG_PRINTCOLOURMODE_COMBO))->SetSelection(val);
}
void StyledTextEditorPrintOptionsDialog::SetPrintWrapMode( bool val )
{
    ((wxCheckBox*)FindWindow(ID_STEDLG_PRINTWRAPMODE_CHECKBOX))->SetValue(val);
}

int StyledTextEditorPrintOptionsDialog::GetPrintMagnification()
{
    return ((wxSpinCtrl*)FindWindow(ID_STEDLG_PRINTMAGNIFICATION_SPINCTRL))->GetValue();
}
int StyledTextEditorPrintOptionsDialog::GetPrintColourMode()
{
    return ((wxComboBox*)FindWindow(ID_STEDLG_PRINTCOLOURMODE_COMBO))->GetSelection();
}
bool StyledTextEditorPrintOptionsDialog::GetPrintWrapMode()
{
    return ((wxCheckBox*)FindWindow(ID_STEDLG_PRINTWRAPMODE_CHECKBOX))->GetValue();
}

//-----------------------------------------------------------------------------
// StyledTextEditorFindReplaceDialog
//-----------------------------------------------------------------------------
const wxString StyledTextEditorFindReplaceDialogNameStr = wxT("StyledTextEditorFindReplaceDialogNameStr");

IMPLEMENT_DYNAMIC_CLASS(StyledTextEditorFindReplaceDialog, wxDialog)

BEGIN_EVENT_TABLE(StyledTextEditorFindReplaceDialog, wxDialog)
    EVT_TEXT     (ID_STEDLG_FIND_COMBO,    StyledTextEditorFindReplaceDialog::OnFindComboText)
    EVT_TEXT     (ID_STEDLG_REPLACE_COMBO, StyledTextEditorFindReplaceDialog::OnFindComboText)
    EVT_CHECKBOX (-1,                      StyledTextEditorFindReplaceDialog::OnCheckBox)
    EVT_RADIOBOX (-1,                      StyledTextEditorFindReplaceDialog::OnCheckBox)
    EVT_RADIOBUTTON (-1,                   StyledTextEditorFindReplaceDialog::OnCheckBox)
    EVT_BUTTON   (-1,                      StyledTextEditorFindReplaceDialog::OnButton)

    EVT_ACTIVATE (StyledTextEditorFindReplaceDialog::OnActivate) 
    EVT_CLOSE    (StyledTextEditorFindReplaceDialog::OnCloseWindow)
END_EVENT_TABLE()

StyledTextEditorFindReplaceDialog::~StyledTextEditorFindReplaceDialog() {}

void StyledTextEditorFindReplaceDialog::Init()
{
    m_flags = 0;
    m_findReplaceData = NULL;
    
    m_findCombo = NULL;
    m_replaceCombo = NULL;
    
    m_findCombo = NULL;
    m_replaceCombo = NULL;
    m_wholewordCheckBox = NULL;
    m_ignorecaseCheckBox = NULL;
    m_backwardsCheckBox = NULL;
    m_wordstartCheckBox = NULL;
    m_regexCheckBox = NULL;
    m_wraparoundCheckBox = NULL;

    m_scopewholeRadioButton = NULL;
    m_scopecursorRadioButton = NULL;
    m_scopealldocsRadioButton = NULL;
    
    m_findButton = NULL;
    m_replaceButton = NULL;
    m_replaceFindButton = NULL;
    m_replaceAllButton = NULL;   
}

#if wxMINOR_VERSION < 5 
typedef wxList wxSizerItemList;
#endif

wxSizer *FindSizerSizer(wxSizer *sizer, wxSizer *topSizer)
{
    wxSizerItemList &sizerList = topSizer->GetChildren();
    wxNode *node = (wxNode*)sizerList.GetFirst();
    
    while (node)
    {
        wxSizerItem *item = (wxSizerItem*)node->GetData();
        if (item->IsSizer())
        {
            if (item->GetSizer() == sizer)
                return topSizer;
            else
            {
                wxSizer *foundSizer = FindSizerSizer(sizer, item->GetSizer());
                if (foundSizer)
                    return foundSizer;
            }
        }
            
        node = node->GetNext();
    }
    
    return NULL;
}

wxSizer *FindSizerWindow(wxWindow *win, wxSizer *topSizer)
{
    wxSizerItemList &sizerList = topSizer->GetChildren();
    wxNode *node = (wxNode*)sizerList.GetFirst();
    
    while (node)
    {
        wxSizerItem *item = (wxSizerItem*)node->GetData();
        if (item->IsWindow() && (item->GetWindow() == win))
            return topSizer;
        else if (item->IsSizer())
        {
            wxSizer *foundSizer = FindSizerWindow(win, item->GetSizer());
            if (foundSizer)
                return foundSizer;
        }
            
        node = node->GetNext();
    }
    
    return NULL;
}

bool StyledTextEditorFindReplaceDialog::Create(wxWindow *parent,
                                               StyledTextEditorFindReplaceData *data,
                                               const wxString& title,
                                               int style, const wxString &name)
{
    if ( !wxDialog::Create(parent, ID_STE_FINDREPLACE_DIALOG, title,
                           wxDefaultPosition, wxDefaultSize, 
                           wxDEFAULT_DIALOG_STYLE | wxSTAY_ON_TOP | style, name) )
    {
        return FALSE;
    }   
    
    SetData(data);

    wxCHECK_MSG( m_findReplaceData, FALSE,
                 _T("can't create dialog without find replace data") );

    StyledTextEditorFindReplacePanel(this, TRUE, TRUE);

    m_findCombo = (wxComboBox*)FindWindowById(ID_STEDLG_FIND_COMBO);
    m_replaceCombo = (wxComboBox*)FindWindowById(ID_STEDLG_REPLACE_COMBO);

    m_wholewordCheckBox  = (wxCheckBox*)FindWindowById(ID_STEDLG_WHOLEWORD_CHECKBOX);
    m_ignorecaseCheckBox = (wxCheckBox*)FindWindowById(ID_STEDLG_IGNORECASE_CHECKBOX);
    m_backwardsCheckBox  = (wxCheckBox*)FindWindowById(ID_STEDLG_BACKWARDS_CHECKBOX);
    m_wordstartCheckBox  = (wxCheckBox*)FindWindowById(ID_STEDLG_WORDSTART_CHECKBOX);
    m_regexCheckBox      = (wxCheckBox*)FindWindowById(ID_STEDLG_REGEX_CHECKBOX);
    m_wraparoundCheckBox = (wxCheckBox*)FindWindowById(ID_STEDLG_WRAP_CHECKBOX);

    m_scopewholeRadioButton   = (wxRadioButton*)FindWindowById(ID_STEDLG_SCOPEWHOLE_RADIOBUTTON);
    m_scopecursorRadioButton  = (wxRadioButton*)FindWindowById(ID_STEDLG_SCOPECURSOR_RADIOBUTTON);
    m_scopealldocsRadioButton = (wxRadioButton*)FindWindowById(ID_STEDLG_SCOPEALLDOCS_RADIOBUTTON);

    m_findButton        = (wxButton*)FindWindowById(ID_STEDLG_FIND_BUTTON);
    m_replaceButton     = (wxButton*)FindWindowById(ID_STEDLG_REPLACE_BUTTON);
    m_replaceFindButton = (wxButton*)FindWindowById(ID_STEDLG_REPLACEFIND_BUTTON);
    m_replaceAllButton  = (wxButton*)FindWindowById(ID_STEDLG_REPLACEALL_BUTTON);

    // setup the find/replace comboboxes
    m_findCombo->Clear();
    m_replaceCombo->Clear();
    
    size_t n = 0;
    for (n=0; n<m_findReplaceData->GetFindStrings()->GetCount(); n++)
        m_findCombo->Append(m_findReplaceData->GetFindStrings()->Item(n));
    for (n=0; n<m_findReplaceData->GetReplaceStrings()->GetCount(); n++)
        m_replaceCombo->Append(m_findReplaceData->GetReplaceStrings()->Item(n));

    if ( m_findCombo->GetCount() > 0)    
        m_findCombo->SetSelection(0);
    if ( m_replaceCombo->GetCount() > 0) 
        m_replaceCombo->SetSelection(0);

    if (HasFlag(STE_FR_NOALLDOCS))
    {
        m_scopealldocsRadioButton->Show(FALSE);
        // you can't find in all docs, remove that flag, set find from cursor
        if ( m_findReplaceData->HasFlag(STE_FR_ALLDOCS) ||
            (!m_findReplaceData->HasFlag(STE_FR_WHOLEDOC) &&
             !m_findReplaceData->HasFlag(STE_FR_FROMCURSOR)) )
            m_findReplaceData->SetFlags((m_findReplaceData->GetFlags() & ~STE_FR_SEARCH_MASK) | STE_FR_FROMCURSOR);
    }
    
    if (!HasFlag(wxFR_REPLACEDIALOG))
    {
        wxWindow *win = FindWindowById(ID_STEDLG_REPLACE_COMBO);
        wxSizer *sizer = FindSizerWindow(win, GetSizer());
        if (sizer) 
        {
            wxSizer *winSizer = FindSizerSizer(sizer, GetSizer());
            if (winSizer)
			{
				((wxStaticBoxSizer*)sizer)->GetStaticBox()->Show(FALSE);
				sizer->Hide(((wxStaticBoxSizer*)sizer)->GetStaticBox());
                winSizer->Hide(sizer);
			}
        }
        
        win = FindWindowById(ID_STEDLG_REPLACE_BUTTON);
        wxSizer *replaceSizer = FindSizerWindow(win, GetSizer());
        sizer = FindSizerSizer(replaceSizer, GetSizer());
        if (sizer)
            sizer->Hide(replaceSizer);
        
		GetSizer()->Layout();
        Layout();
        GetSizer()->SetSizeHints( this );
        GetSizer()->Fit( this );
    }

    // setup the options checkboxes    
    int flags = m_findReplaceData->GetFlags();
    
    m_wholewordCheckBox->SetValue((flags & wxFR_WHOLEWORD) != 0);
    m_ignorecaseCheckBox->SetValue((flags & wxFR_MATCHCASE) == 0);
    m_backwardsCheckBox->SetValue((flags & wxFR_DOWN) == 0);
    
    m_wordstartCheckBox->SetValue((flags & STE_FR_WORDSTART) != 0);
    m_regexCheckBox->SetValue((flags & STE_FR_REGEX) != 0);
    m_wraparoundCheckBox->SetValue((flags & STE_FR_WRAPAROUND) != 0);
    
    // setup the scope radio buttons
    if ((flags & STE_FR_FROMCURSOR) != 0)
        m_scopecursorRadioButton->SetValue(TRUE);
    else if ((flags & STE_FR_ALLDOCS) != 0)
        m_scopealldocsRadioButton->SetValue(TRUE);
    else
        m_scopewholeRadioButton->SetValue(TRUE);

    UpdateDialogFindFlags();
    UpdateButtons();
    m_findCombo->SetFocus();
    Centre( wxBOTH );
    
    return TRUE;
}

void StyledTextEditorFindReplaceDialog::SetData(StyledTextEditorFindReplaceData *data)
{ 
    wxCHECK_RET(data, wxT("Invalid find replace data in StyledTextEditorFindReplaceDialog::SetData"));
    m_findReplaceData = data; 
}

void StyledTextEditorFindReplaceDialog::SendEvent(const wxEventType& evtType)
{
    wxFindDialogEvent event(evtType, GetId());
    event.SetEventObject(this);
    event.SetFindString(m_findCombo->GetValue());
    event.SetFlags(GetDialogFindFlags());    
    
    if (evtType != wxEVT_COMMAND_FIND_CLOSE)
        AddComboBoxString(m_findCombo->GetValue(), m_findCombo);
    
    if ( HasFlag(wxFR_REPLACEDIALOG) )
    {
        AddComboBoxString(m_replaceCombo->GetValue(), m_replaceCombo);
        event.SetReplaceString(m_replaceCombo->GetValue());
    }

    Send(event);
}

void StyledTextEditorFindReplaceDialog::Send(wxFindDialogEvent& event)
{
    // we copy the data to dialog->GetData() as well
    m_findReplaceData->SetFlags(event.GetFlags());
    
    m_findReplaceData->SetFindString(event.GetFindString());
    if (!event.GetFindString().IsEmpty())
        m_findReplaceData->AddFindString(event.GetFindString());
    
    if ( HasFlag(wxFR_REPLACEDIALOG) && 
         (event.GetEventType() == wxEVT_COMMAND_FIND_REPLACE || 
          event.GetEventType() == wxEVT_COMMAND_FIND_REPLACE_ALL) )
    {
        m_findReplaceData->SetReplaceString(event.GetReplaceString());
//        if (!event.GetReplaceString().IsEmpty())
            m_findReplaceData->AddReplaceString(event.GetReplaceString());
    }

    // translate wxEVT_COMMAND_FIND_NEXT to wxEVT_COMMAND_FIND if needed
    if ( event.GetEventType() == wxEVT_COMMAND_FIND_NEXT )
    {
        if ( m_findReplaceData->GetFindString() != m_lastSearch )
        {
            event.SetEventType(wxEVT_COMMAND_FIND);
            m_lastSearch = m_findReplaceData->GetFindString();
        }
    }

    if ( !GetEventHandler()->ProcessEvent(event) && GetParent() )
    {
        // the event is not propagated upwards to the parent automatically
        // because the dialog is a top level window, so do it manually as
        // in 9 cases of 10 the message must be processed by the dialog
        // owner and not the dialog itself
        (void)GetParent()->GetEventHandler()->ProcessEvent(event);
    }
    
    UpdateButtons();
}

void StyledTextEditorFindReplaceDialog::AddComboBoxString(const wxString &str, wxComboBox *combo)
{
    wxCHECK_RET(combo, wxT("Invalid combobox in StyledTextEditorFindReplaceDialog::AddComboBoxString"));

    int pos = combo->FindString(str);
    if (pos == 0)
        return;
    if (pos != wxNOT_FOUND)
        combo->Delete(pos);
    
#if wxMINOR_VERSION > 4
    combo->Insert(str, 0);    
#else
    // note: can use SetString in MSW, but not in GTK
    int n, count = combo->GetCount();
    wxArrayString strings;
    strings.Alloc(count);
    for (n=0; n<count; n++)
        strings.Add(combo->GetString(n));
    
    combo->Clear();
    combo->Append(str);
    
    for (n=0; n<count; n++)
        combo->Append(strings[n]);
#endif

    combo->SetSelection(0);
    
    if (m_findReplaceData->GetMaxStrings() > 0)
    {
        while (combo->GetCount() > m_findReplaceData->GetMaxStrings())
            combo->Delete(combo->GetCount()-1);
    }
}

void StyledTextEditorFindReplaceDialog::OnButton(wxCommandEvent& event)
{
    switch (event.GetId())
    {
        case ID_STEDLG_FIND_BUTTON        : SendEvent(wxEVT_COMMAND_FIND_NEXT); break;
        case ID_STEDLG_REPLACE_BUTTON     : SendEvent(wxEVT_COMMAND_FIND_REPLACE); break;
        case ID_STEDLG_REPLACEFIND_BUTTON : SendEvent(wxEVT_COMMAND_FIND_REPLACE); 
                                            SendEvent(wxEVT_COMMAND_FIND_NEXT); break;
        case ID_STEDLG_REPLACEALL_BUTTON  : SendEvent(wxEVT_COMMAND_FIND_REPLACE_ALL); break;
        case wxID_CANCEL                  : SendEvent(wxEVT_COMMAND_FIND_CLOSE); Show(FALSE); break;
        default : break;
    }
}

void StyledTextEditorFindReplaceDialog::OnCloseWindow(wxCloseEvent &)
{
    SendEvent(wxEVT_COMMAND_FIND_CLOSE);
}

void StyledTextEditorFindReplaceDialog::OnActivate(wxActivateEvent &event)
{
    event.Skip();
    
    if (event.GetActive())
    {
        SelectFindString();
        UpdateButtons();
    }
}

void StyledTextEditorFindReplaceDialog::UpdateDialogFindFlags()
{
    m_flags = 0;
    
    if ( !m_ignorecaseCheckBox->GetValue() )
        m_flags |= wxFR_MATCHCASE;
    if ( m_wholewordCheckBox->GetValue() )
        m_flags |= wxFR_WHOLEWORD;
    if ( !m_backwardsCheckBox->GetValue() )
        m_flags |= wxFR_DOWN;

    if ( m_wordstartCheckBox->GetValue() )
        m_flags |= STE_FR_WORDSTART;
    if ( m_regexCheckBox->GetValue() )
        m_flags |= STE_FR_REGEX;
    if ( m_wraparoundCheckBox->GetValue() )
        m_flags |= STE_FR_WRAPAROUND;
    
    if ( m_scopewholeRadioButton->GetValue() )
        m_flags |= STE_FR_WHOLEDOC;
    else if ( m_scopecursorRadioButton->GetValue() )
        m_flags |= STE_FR_FROMCURSOR;
    else if ( m_scopealldocsRadioButton->GetValue() )
        m_flags |= STE_FR_ALLDOCS;
}

void StyledTextEditorFindReplaceDialog::SelectFindString()
{
    wxString value = m_findCombo->GetValue();
    if (value.Len() > 0u)
        m_findCombo->SetSelection(0, value.Len());
}

void StyledTextEditorFindReplaceDialog::OnFindComboText(wxCommandEvent &WXUNUSED(event))
{
    UpdateButtons();
}

void StyledTextEditorFindReplaceDialog::OnCheckBox(wxCommandEvent &WXUNUSED(event))
{
    UpdateDialogFindFlags();
    UpdateButtons();
}

void StyledTextEditorFindReplaceDialog::UpdateButtons()
{
    if (!GetParent())
        return;
    
    const wxString findStr = m_findCombo->GetValue();
    bool enable = findStr.Length() > 0u;
    
    StyledTextEditor *edit = NULL;
    
    if (wxDynamicCast(GetParent(), StyledTextNotebook))
        edit = wxDynamicCast(GetParent(), StyledTextNotebook)->GetEditor();
    else if (wxDynamicCast(GetParent(), StyledTextSplitter))
        edit = wxDynamicCast(GetParent(), StyledTextSplitter)->GetEditor();
    else if (wxDynamicCast(GetParent(), StyledTextEditor))
        edit = wxDynamicCast(GetParent(), StyledTextEditor);
    
    int flags = GetDialogFindFlags();

    if (enable)
    {
        bool changed = edit ? ((edit->GetFindString() != findStr)||(edit->GetFindFlags() != flags)) : TRUE;
        enable &= ((edit && edit->CanFind()) ? TRUE : changed);
    }

    m_findButton->Enable(enable);
    
    if (HasFlag(wxFR_REPLACEDIALOG))
    {
        // Don't want recursive find
        if (m_findReplaceData->StringCmp(findStr, m_replaceCombo->GetValue(), flags))
            enable = FALSE;

        if (m_replaceAllButton)
            m_replaceAllButton->Enable(enable);
        
        wxString selText = edit ? edit->GetSelectedText() : wxString(wxEmptyString);
        
        // can only replace if already selecting the "find" text
        if (!m_findReplaceData->StringCmp(findStr, selText, flags))
            enable = FALSE;

        m_replaceButton->Enable(enable);
        m_replaceFindButton->Enable(enable);
    }
}
