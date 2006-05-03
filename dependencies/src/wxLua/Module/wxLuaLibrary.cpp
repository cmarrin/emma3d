/////////////////////////////////////////////////////////////////////////////
// Purpose:     Implements wxLuaApp and the wxGetBaseApp function
// Author:      J Winwood
// Created:     14/11/2001
// Modifications: Thanks to Francis Irving for separating out into
//                Library and Standalone modules.
// Copyright:   (c) 2002 Creature Labs. All rights reserved.
// Copyright:   (c) 2001-2002 Lomtick Software. All rights reserved.
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#ifdef __GNUG__
    #pragma implementation "wxLuaLibrary.h"
#endif

#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "wxLuaLibrary.h"
#include "wxLuaInternals.h"
#include "wxLuaDebugServer.h"
#include "wxLuaStackTree.h"

// ----------------------------------------------------------------------------
// wxLuaApp
// ----------------------------------------------------------------------------

IMPLEMENT_CLASS(wxLuaApp, wxApp)

wxLuaApp::wxLuaApp() : m_pStackFrame(NULL)
{
}

wxLuaApp::~wxLuaApp()
{
}

wxLuaApp* wxGetBaseApp()
{ 
	return (wxLuaApp *)wxTheApp; 
}

BEGIN_EVENT_TABLE(wxLuaApp, wxApp)
    EVT_DEBUG_STACK_ENUM(wxLuaApp::OnDebugStackEnum)
    EVT_DEBUG_STACK_ENTRY_ENUM(wxLuaApp::OnDebugStackEntryEnum)
    EVT_DEBUG_TABLE_ENUM(wxLuaApp::OnDebugTableEnum)
END_EVENT_TABLE()

void wxLuaApp::SetStackFrame(wxLuaStackFrame *pStackFrame)
{
    m_pStackFrame = pStackFrame;
}

void wxLuaApp::OnDebugStackEnum(wxLuaDebugEvent &event)
{
#if wxCHECK_VERSION(2, 3, 0)	
    if (m_pStackFrame != NULL)
        m_pStackFrame->FillStackCombobox(event.GetDebugData());
    else
#endif
        event.Skip();
}

void wxLuaApp::OnDebugStackEntryEnum(wxLuaDebugEvent &event)
{
#if wxCHECK_VERSION(2, 3, 0)	
    if (m_pStackFrame != NULL)
        m_pStackFrame->FillStackEntry(event.GetReference(), event.GetDebugData());
    else
#endif
        event.Skip();
}

void wxLuaApp::OnDebugTableEnum(wxLuaDebugEvent &event)
{
#if wxCHECK_VERSION(2, 3, 0)	
    if (m_pStackFrame != NULL)
        m_pStackFrame->FillTableEntry(event.GetReference(), event.GetDebugData());
    else
#endif
        event.Skip();
}

bool wxLuaApp::OnInit()
{
    return wxApp::OnInit();
}

int  wxLuaApp::OnExit()
{
    return wxApp::OnExit();
}
