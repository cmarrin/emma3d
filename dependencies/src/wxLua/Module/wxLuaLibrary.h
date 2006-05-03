////////////////////////////////////////////////////////////////////////////////
// Purpose:     Provides a wxApp that you should derive yours from to use wxLua
// Author:      Francis Irving
// Created:     16/01/2002
// Modified:    J. Winwood. April 2002. Added debugging interfaces
// Copyright:   (c) 2002 Creature Labs. All rights reserved.
// Copyright:   (c) 2002 Lomtick Software. All rights reserved.
// Licence:     wxWindows licence
////////////////////////////////////////////////////////////////////////////////

#ifndef WX_LUA_LIBRARY_H
#define WX_LUA_LIBRARY_H

#ifdef __GNUG__
    #pragma interface "wxLuaLibrary.h"
#endif

#include "wx/utils.h"
#include "wx/app.h"

// Forward references
class wxLuaDebugEvent;
class wxLuaStackFrame;

// ----------------------------------------------------------------------------
// wxLuaApp
// ----------------------------------------------------------------------------

class wxLuaApp : public wxApp
{
    DECLARE_CLASS(wxLuaApp)
    
public:
    wxLuaApp();
    virtual ~wxLuaApp();

    virtual bool OnInit() = 0;
    virtual int  OnExit() = 0;
    virtual void DisplayError(const wxString &strError) const = 0;

    void OnDebugStackEnum(wxLuaDebugEvent &event);
    void OnDebugStackEntryEnum(wxLuaDebugEvent &event);
    void OnDebugTableEnum(wxLuaDebugEvent &event);

    void SetStackFrame(wxLuaStackFrame *pStackFrame);

    void EnterLuaCriticalSection()
    {
	m_luaCriticalSection.Enter();
    }

    void LeaveLuaCriticalSection()
    {
	m_luaCriticalSection.Leave();
    }

private:
    wxLuaStackFrame   *m_pStackFrame;
    wxCriticalSection  m_luaCriticalSection;

    DECLARE_EVENT_TABLE()
};

/////////////////////////////////////////////////////////////////////////////

wxLuaApp* wxGetBaseApp();

/////////////////////////////////////////////////////////////////////////////

#endif //WX_LUA_LIBRARY_H
