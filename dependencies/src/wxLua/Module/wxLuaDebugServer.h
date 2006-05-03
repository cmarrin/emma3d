/////////////////////////////////////////////////////////////////////////////
// Purpose:     Implements the debugger end of wxLua debugging session
// Author:      J. Winwood
// Created:     May 2002
// Copyright:   (c) 2002 Lomtick Software. All rights reserved.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef WX_LUA_DEBUG_SERVER_H
#define WX_LUA_DEBUG_SERVER_H

#ifdef __GNUG__
    #pragma interface "wxLuaDebugServer.h"
#endif

#include "wx/process.h"
#include "wxLuaSocket.h"
#include "wxLuaDebugIO.h"

extern "C"
{
    #include "lua.h"
    #include "lualib.h"
    #include "lauxlib.h"
}

// ----------------------------------------------------------------------------
// Forward references
class wxLuaDebugServer;
class wxLuaDebugEvent;
class wxLuaStackFrame;

// ----------------------------------------------------------------------------
// wxLuaThread
// ----------------------------------------------------------------------------

class wxLuaThread : public wxThread
{
public:
    wxLuaThread(wxLuaDebugServer *pServer) :
	    wxThread(wxTHREAD_JOINABLE)
    {
        m_pServer = pServer;
    }

protected:
    // thread execution starts here
    virtual void *Entry();

    // called when the thread exits
    virtual void OnExit();

private:
    wxLuaDebugServer *m_pServer;
};

// ----------------------------------------------------------------------------
// wxLuaDebugServer
// ----------------------------------------------------------------------------

class wxLuaDebugServer : public wxObject, public wxLuaDebugIO
{
public:

    wxLuaDebugServer(int portNumber);
    virtual ~wxLuaDebugServer();

    bool StartServer();
    bool StopServer();
    bool StartClient();
    bool StartServerThread();
    bool WaitForConnect(int timeOut);

    bool AddBreakPoint(const wxString &fileName, int lineNumber);
    bool RemoveBreakPoint(const wxString &fileName, int lineNumber);
    bool ClearAllBreakPoints();
    bool Run(const wxString &fileName, const wxString &buffer);
    bool Step();
    bool StepOver();
    bool StepOut();
    bool Continue();
    bool Break();
    bool Reset();
    bool EnumerateStack();
    bool EnumerateStackEntry(int stackEntry);
    bool EnumerateTable(int tableRef, int nIndex, int nItemNode);
    bool CleanupDebugReferences();
    void ThreadFunction();
#if wxCHECK_VERSION(2, 3, 0)
    bool DisplayStackDialog(wxWindow *pParent);
#endif
    bool EvaluateExpr(int exprRef, const wxString &pExpression);

    static bool Compile(const wxString &fileName, const wxString &buffer);

protected:
    wxLuaSocket      *m_serverSocket;
    wxLuaSocket      *m_acceptedSocket;
    int               m_processID;
    int               m_portNumber;
    wxProcess	     *m_pProcess;
    wxLuaThread      *m_pThread;
    wxLuaStackFrame  *m_pStackFrameDialog;
    bool              m_fShutdown;

private:
    static void NotifyError(const wxString &msg);
    static int LuaCompileError (lua_State *L);
    DECLARE_CLASS(wxLuaDebugServer)
};

// ----------------------------------------------------------------------------
// wxLuaDebugEvent
// ----------------------------------------------------------------------------

class wxLuaDebugEvent : public wxEvent
{
public:
    wxLuaDebugEvent();
    wxLuaDebugEvent(int         eventType);
    wxLuaDebugEvent(int         eventType,
                    int         lineNumber,
                    const wxString &fileName);
    virtual ~wxLuaDebugEvent();

    void               SetMessage(const wxString &message);
    void               SetDebugData(int             nReference,
                                    wxLuaDebugData *pDebugData = NULL);

    int                   GetLineNumber() const;
    wxString              GetFileName() const;
    wxString              GetMessage() const;
    int                   GetReference() const;
    const wxLuaDebugData *GetDebugData() const;

protected:
    virtual wxEvent* Clone() const;

private:
    bool                m_fHasMessage;
    int                 m_lineNumber;
    wxString            m_fileName;
    wxString            m_strMessage;
    int                 m_nReference;
    wxLuaDebugData     *m_pDebugData;

    DECLARE_DYNAMIC_CLASS(wxLuaDebugEvent)
};

typedef void (wxEvtHandler::*wxLuaDebugEventFunction)(wxLuaDebugEvent&);

BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_CLIENT_CONNECTED, 2510)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_BREAK,            2511)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_PRINT,            2512)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_ERROR,            2513)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_EXIT,             2514)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_STACK_ENUM,       2515)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_STACK_ENTRY_ENUM, 2516)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_TABLE_ENUM,       2517)
    DECLARE_LOCAL_EVENT_TYPE(wxEVT_DEBUG_EVALUATE_EXPR,    2518)
END_DECLARE_EVENT_TYPES()

#define EVT_DEBUG_CLIENT_CONNECTED(id, fn) DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_BREAK,            id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_BREAK(id, fn)            DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_BREAK,            id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_PRINT(id, fn)            DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_PRINT,            id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_ERROR(id, fn)            DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_ERROR,            id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_EXIT(id, fn)             DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_EXIT,             id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_STACK_ENUM(fn)           DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_STACK_ENUM,       -1, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_STACK_ENTRY_ENUM(fn)     DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_STACK_ENTRY_ENUM, -1, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_TABLE_ENUM(fn)           DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_TABLE_ENUM,       -1, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),
#define EVT_DEBUG_EVALUATE_EXPR(id, fn)    DECLARE_EVENT_TABLE_ENTRY(wxEVT_DEBUG_EVALUATE_EXPR,    id, -1, (wxObjectEventFunction) (wxEventFunction) (wxLuaDebugEventFunction) & fn, (wxObject *) NULL),

#endif // WX_LUA_DEBUG_SERVER_H
