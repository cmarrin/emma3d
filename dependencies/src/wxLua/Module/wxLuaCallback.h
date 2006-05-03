/////////////////////////////////////////////////////////////////////////////
// Purpose:     Class to let hook back wx events to Lua
// Author:      Francis Irving
// Created:     21/01/2002
// Copyright:   (c) 2002 Creature Labs. All rights reserved.
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#ifndef WX_LUA_CALLBACK_H
#define WX_LUA_CALLBACK_H

extern "C" 
{
    typedef struct lua_State lua_State;
}

// ----------------------------------------------------------------------------
// LuaCallback - proxy class to pass a reference to a lua function
//               through the wxWindows event system.
// ----------------------------------------------------------------------------

class wxLuaCallback : public wxEvtHandler
{   
    DECLARE_CLASS(wxLuaCallback)
    
public:
    wxLuaCallback( lua_State    *state, 
                   int           theRoutine, 
                   int           id, 
                   wxEventType   eventType, 
                   wxEvtHandler *pHandler);

    virtual ~wxLuaCallback();

    void ClearState() { m_state = NULL; }

    // central event handler
    void EventHandler(wxEvent& event);

protected:
    // event handler dispatcher back to Lua
    void CallFunction(wxEvent *pEvent);

private:
    // reference to the routine to call
    int	      m_routine;
    // Lua state instance
    lua_State *m_state;
};

// ----------------------------------------------------------------------------
// LuaDestroyCallback - proxy class to handle the destruction of wxWindow 
//                      derived objects
// ----------------------------------------------------------------------------

class wxLuaDestroyCallback : public wxEvtHandler 
{   
    DECLARE_CLASS(wxLuaDestroyCallback)
    
public:
    wxLuaDestroyCallback( lua_State    *state, 
                          wxEvtHandler *pHandler,
                          int           iTag);

    virtual ~wxLuaDestroyCallback();

    // central event handler
    void EventHandler(wxEvent& event);

protected:
    void OnDestroy();
    
private:
    // Lua state instance
    lua_State    *m_state;
    wxEvtHandler *m_pHandler;
};

#endif //WX_LUA_CALLBACK_H
