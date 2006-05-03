///////////////////////////////////////////////////////////////////////////////
// Name:        wxstedit.cpp
// Purpose:     Simple StyledTextEditor app
// Author:      John Labenski
// Modified by:
// Created:     04/01/98
// RCS-ID:      $Id: wxstedit.cpp,v 1.55 2004/07/15 15:58:57 john Exp $
// Copyright:   (c) John Labenski
// Licence:     wxWidgets licence
///////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

// for all others, include the necessary headers 
#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "wx/cmdline.h"
#include "wx/config.h"
#include "wx/fileconf.h"
#include "stedit/stedit.h"

// Visual C debug memory leak check code
#if defined(__VISUALC__)
    #ifdef _DEBUG
    #define new DEBUG_NEW
    #endif
#endif // __VISUALC__

// load icon for frame, in MSW use wxstedit.rc to load pencil.ico
#if defined(__WXGTK__) || defined(__WXMOTIF__) || defined(__WXMAC__) || defined(__WXMGL__) || defined(__WXX11__)
    #include "bitmaps/pencil16.xpm"
#endif

// ----------------------------------------------------------------------------
// wxCmdLineParser functions
// ----------------------------------------------------------------------------
static const wxCmdLineEntryDesc cmdLineDesc[] =
{
    { wxCMD_LINE_PARAM,  wxT(""),  wxT(""),       wxT("input file(s)"), wxCMD_LINE_VAL_STRING, wxCMD_LINE_PARAM_MULTIPLE|wxCMD_LINE_PARAM_OPTIONAL },
    { wxCMD_LINE_SWITCH, wxT("h"), wxT("help"),   wxT("help on command line switches"), wxCMD_LINE_VAL_NONE, wxCMD_LINE_PARAM_OPTIONAL },
    { wxCMD_LINE_SWITCH, wxT("1"), wxT("single"), wxT("single file mode"), wxCMD_LINE_VAL_NONE, wxCMD_LINE_PARAM_OPTIONAL },
    { wxCMD_LINE_NONE }
};

// ----------------------------------------------------------------------------
// wxStEditApp - the application class
// ----------------------------------------------------------------------------
class wxStEditApp : public wxApp
{
public:
    virtual bool OnInit();
    virtual int OnExit();
};

IMPLEMENT_APP(wxStEditApp)

#include "wx/dataobj.h"

bool wxStEditApp::OnInit()
{       
    // set the options up however you want (see below for single editor)
    // for this simple editor we'll basicly use the defaults for everything
    StyledTextEditorOptions options(STE_DEFAULT_OPTIONS); 
  
    // -----------------------------------------------
    // Things that you might do to change the behavior

    options.SetNotebookOption(STN_ALLOW_NO_PAGES, TRUE);
    options.GetMenuOptions().SetToolbarToolType(STE_TOOLBAR_EDIT_FINDCOMBO, TRUE);
    
    // use your own menu manager
    //options.SetMenuManager(new myStyledTextEditorMenuManager, FALSE);
    // no bookmark menu or bookmark items on toolbar
    //options.GetMenuOptions().SetBookmarkMenuType(STE_MENU_BOOKMARK, FALSE);
    //options.GetMenuOptions().SetToolbarToolsTypes(STE_MENU_BOOKMARK, FALSE);
    // etc...
    
    // -----------------------------------------------
    
    wxArrayString files;
    wxCmdLineParser parser(cmdLineDesc, argc, argv);
    
    // FIXME - I don't really understand wxCmdLineParser, this seems to work...
    switch ( parser.Parse() )
    {
        case -1 :
        {
            //wxLogMessage(wxT("Help was given, terminating."));
            wxPrintf(wxT("I never get here, is the command line parser broken?\n"));
            break;
        }
        case 0:
        {
            if (parser.Found(wxT("h")))
            {
                parser.Usage();
                return FALSE;
            }
            else if (parser.Found(wxT("1")))
            {
                // use single page, turn off notebook options
                options.SetFrameOption(STF_NOTEBOOK, FALSE);
                options.SetFrameOption(STF_SINGLEPAGE, TRUE);
                options.GetMenuOptions().SetMenuOption(STE_MENU_NOTEBOOK, FALSE);
            }
            else
            {
                options.GetMenuOptions().SetMenuOption(STE_MENU_NOTEBOOK, TRUE);
                options.SetFrameOption(STF_SIDEBAR, TRUE);
                options.GetMenuOptions().SetWindowMenuType(STE_MENU_WINDOW_FILECHOOSER, TRUE);
            }
            
            size_t n, count = parser.GetParamCount();
            for (n = 0; n < count; n++)
                files.Add(parser.GetParam(n));
            
            break;
        }
        default:
        {
            //wxLogMessage(wxT("Syntax error detected, aborting."));
            break;
        }
    }

    // Always use a wxFileConfig since I don't care for registry entries.
    wxFileConfig *config = new wxFileConfig(wxT("wxStEdit"), wxT("wxWidgets"));
    wxConfigBase::Set((wxConfigBase*)config);
    
    StyledTextFrame *frame = new StyledTextFrame( NULL, -1, wxT("wxStEditor"),
                                                  wxDefaultPosition, wxSize(500,400), 
                                                  wxDEFAULT_FRAME_STYLE );
    
    // must call this if you want any of the options, else blank frame
    frame->CreateOptions(options);
    frame->SetIcon(wxICON(pencil16));

    // if the files have *, ? or other junk then don't try to load them
    wxArrayString badFileNames;
    size_t n;
    for (n=0; n < files.GetCount(); n++)
    {
        if (wxIsWild(files[n]))
        {
            badFileNames.Add(files[n]);
            files.RemoveAt(n);
            n--;
        }
    }
  
    // If there are any good files left, try to load them
    if (files.GetCount() > 0u)
    {
        if (wxFileExists(files[0]))
            frame->GetEditor()->LoadFile( files[0] );
        else
            frame->GetEditor()->SetFileName( files[0], TRUE );
        
        files.RemoveAt(0);
        if (options.HasFrameOption(STF_NOTEBOOK) && files.GetCount())
            frame->GetNotebook()->LoadFiles( &files );
    } 

    frame->Show(TRUE);

    // filenames had *, ? or other junk so we didn't load them
    if (badFileNames.GetCount())
    {
        wxString msg(wxT("There was a problem trying to load file(s):\n"));
        for (n=0; n < badFileNames.GetCount(); n++)
            msg += wxT("'") + badFileNames[n] + wxT("'\n");

        wxMessageBox(msg, wxT("Unable to load file(s)"), wxOK|wxICON_ERROR,
                     frame);
    }
    
/*    
    // TEST CODE
    wxClientDC dc(frame);
    wxString str(wxT("How are you and I like cheese and stuff to eat all the time"));
    //"// Each element of the array will be the width of the string up to and "
    //"// including the coresoponding character in text.  This is the generic "
    //"// implementation, the port-specific classes should do this with native APIs "
    //"// if available."));
    str = wxT("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890"); //62
    
    int a[128];
    wxArrayInt arr;
    wxStartTimer();
    
    // chrome.physics GTK2 62 unique chars and different font to defeat cache (1000runs) = 893ms -> 14.4ms/call
    
    for (int i=0; i<1000; i++)
    {
        //memset(a, 0, sizeof(int)*128);
        dc.SetFont((i%2)==0 ? *wxNORMAL_FONT : *wxSWISS_FONT);
        dc.GetPartialTextExtents(str, arr);
    }
    
    //wxPrintf(wxT("Counting %d time %d\n"), 0, wxGetElapsedTime());
    wxLogError(wxT("Counting %d time %d\n"), 0, wxGetElapsedTime());
*/

    return TRUE;
}

int wxStEditApp::OnExit()
{
    delete wxConfigBase::Set(NULL);
    return 0;
}
