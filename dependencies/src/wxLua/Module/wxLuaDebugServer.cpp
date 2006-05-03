/////////////////////////////////////////////////////////////////////////////
// Name:        wxLuaDebugServer.cpp
// Purpose:     Provide remote debugging support for wxLua.
// Author:      J. Winwood
// Created:     May 2002.
// Copyright:   (c) 2002 Lomtick Software. All rights reserved.
// Licence:     wxWidgets licence
/////////////////////////////////////////////////////////////////////////////

#ifdef __GNUG__
    #pragma implementation "wxLuaDebugServer.h"
#endif

#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "wx/thread.h"
#include "wxLuaInternals.h"
#include "wxLuaLibrary.h"
#include "wxLuaDebugServer.h"

#if wxCHECK_VERSION(2, 3, 0)	
#include "wxLuaStackTree.h"
#endif

IMPLEMENT_CLASS(wxLuaDebugServer, wxObject)

DEFINE_EVENT_TYPE(wxEVT_DEBUG_CLIENT_CONNECTED)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_BREAK)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_PRINT)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_ERROR)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_EXIT)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_STACK_ENUM)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_STACK_ENTRY_ENUM)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_TABLE_ENUM)
DEFINE_EVENT_TYPE(wxEVT_DEBUG_EVALUATE_EXPR)

extern wxString g_strProgramName;
extern wxString g_strNetworkName;

// ----------------------------------------------------------------------------
// wxLuaDebugServer
// ----------------------------------------------------------------------------

wxLuaDebugServer::wxLuaDebugServer(int portNumber) :
    m_serverSocket(NULL),
    m_acceptedSocket(NULL),
    m_processID(-1),
    m_portNumber(portNumber),
    m_pProcess(NULL),
    m_pThread(NULL),
    m_pStackFrameDialog(NULL),
    m_fShutdown(false)
{
    StartServer();
}

bool wxLuaDebugServer::StartServer()
{
    m_serverSocket = new wxLuaSocket;
    if (m_serverSocket != NULL)
    {
	try
	{
            // listen on the specified port
            m_serverSocket->Listen(m_portNumber);    
        }
        catch(wxLuaSocketException & /*e*/)
        {
            NotifyError(_("Error while opening listening socket"));
            m_fShutdown = true;
        }
    }
    
    return (m_serverSocket != NULL);
}

bool wxLuaDebugServer::StartClient()
{    
    if (m_pProcess == NULL && StartServerThread())
    {
	m_pProcess = new wxProcess();
        wxString command = wxString::Format(wxT("%s -d%s:%u"), 
                                            g_strProgramName.c_str(), 
#ifdef  __WXMSW__
                                            g_strNetworkName.c_str(), 
#else
                                            wxT("localhost"),
#endif        
                                            m_portNumber);
        m_processID = wxExecute(command, FALSE, m_pProcess);
        return (m_processID != -1);
    }
    return false;
}

bool wxLuaDebugServer::StartServerThread()
{
    if (!m_fShutdown)
    {
        m_pThread = new wxLuaThread(this);
        
        return ((m_pThread != NULL)                        &&
                (m_pThread->Create() == wxTHREAD_NO_ERROR) &&
                (m_pThread->Run()    == wxTHREAD_NO_ERROR));
    }
    return false;
}

bool wxLuaDebugServer::StopServer()
{
    // Set the shutdown flag
    m_fShutdown = true;
    
    // close the session socket
    if (m_acceptedSocket != NULL)
    {
        try
        {
            m_acceptedSocket->Shutdown(SD_BOTH);
        }
        catch(wxLuaSocketException & /*e*/)
        {
            NotifyError(_("Error while shutting down session socket"));
        }
        
        wxUsleep(100);
    
        wxLuaSocket *acceptedSocket = m_acceptedSocket;
        m_acceptedSocket = NULL;
        delete acceptedSocket;
    }
    
	// close the server socket
    if (m_serverSocket != NULL)
    {
        // close the server socket by connecting
        // to the socket, thus completing the 
        // 'accept'. If a client has not connected,
        // this code will satisfy the accept 
        // the m_fShutdown flag will be set
        // so the thread will not loop and instead
        // will just destroy the session socket
        // object and return.
        try
        {            
            wxLuaSocket closeSocket;
#ifdef  __WXMSW__
            closeSocket.Connect(g_strNetworkName, 
                                m_portNumber);
#else
            closeSocket.Connect(wxT("localhost"), 
                                m_portNumber);
#endif        
            closeSocket.Shutdown(SD_BOTH);

            wxUsleep(100);
            
            wxLuaSocket *serverSocket = m_serverSocket;
            m_serverSocket = NULL;
            delete serverSocket;
        }
        catch(wxLuaSocketException & /*e*/)
        {
            NotifyError(_("Error while shutting down server socket"));
        }
    }

    // One of the above two operations
    // terminates the thread.
    // Wait for it to stop.
    if (m_pThread != NULL)
        m_pThread->Wait();

    return true;
}

wxLuaDebugServer::~wxLuaDebugServer()
{
    StopServer();

    if (m_pThread != NULL)
	delete m_pThread;

#if wxCHECK_VERSION(2, 3, 0)	
    if (m_pProcess != NULL && m_processID != -1)
        m_pProcess->Kill(m_processID, wxSIGKILL);
#endif
}

bool wxLuaDebugServer::AddBreakPoint(const wxString &fileName, int lineNumber)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {            
            if (WriteByte(m_acceptedSocket, CMD_ADD_BREAKPOINT) && 
                WriteString(m_acceptedSocket, fileName)         &&
                WriteInt(m_acceptedSocket, lineNumber))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::RemoveBreakPoint(const wxString &fileName, int lineNumber)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_REMOVE_BREAKPOINT) && 
                WriteString(m_acceptedSocket, fileName)            &&
                WriteInt(m_acceptedSocket, lineNumber))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::ClearAllBreakPoints()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_CLEAR_ALL_BREAKPOINTS))
                return true;
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

void wxLuaDebugServer::NotifyError(const wxString &msg)
{
    wxLuaDebugEvent debugEvent(wxEVT_DEBUG_ERROR);
    
    debugEvent.SetMessage(msg);

    wxGetBaseApp()->AddPendingEvent(debugEvent);
}

bool wxLuaDebugServer::Compile(const wxString &fileName, const wxString &buffer)
{
    lua_State *luaState    = lua_open();

    luaopen_base(luaState);
    luaopen_table(luaState);
    luaopen_string(luaState);
    luaopen_math(luaState);
    luaopen_debug(luaState);
    luaopen_io(luaState);
    luaopen_loadlib(luaState);

    LuaCharBuffer charbuf(buffer);
    int status = luaL_loadbuffer(luaState,
                                 charbuf.GetData(), 
                                 charbuf.Length(), 
                                 wx2lua(fileName));
    
    wxString errorMsg;
    bool chk_error = wxLuaCheckRunError(status, &errorMsg);
    if (!chk_error)
    {
        // provide a little extra information
        switch (status)
        {
            case LUA_ERRSYNTAX:
            case LUA_ERRFILE:
                errorMsg += wxT(" : ") + lua2wx(lua_tostring(luaState, -1));
                break;
            default:
                break;
        }
        errorMsg += wxT("\n");        
    }
    else
        errorMsg = _("Compiled OK\n");
    
    NotifyError(errorMsg);
    
    lua_close(luaState);
    
    return chk_error;
}

bool wxLuaDebugServer::Run(const wxString &fileName, const wxString &buffer)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_RUN_BUFFER) && 
                WriteString(m_acceptedSocket, fileName) &&
                WriteString(m_acceptedSocket, buffer))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::Step()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_DEBUG_STEP);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::StepOver()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_DEBUG_STEPOVER);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::StepOut()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_DEBUG_STEPOUT);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::Continue()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_DEBUG_CONTINUE);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::Break()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_DEBUG_BREAK);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::EnumerateStack()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_ENUMERATE_STACK);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::Reset()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            return WriteByte(m_acceptedSocket, CMD_RESET);
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::EnumerateStackEntry(int stackEntry)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_ENUMERATE_STACK_ENTRY) &&
                WriteInt(m_acceptedSocket, stackEntry))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::EnumerateTable(int tableRef, int nIndex, int nItemNode)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_ENUMERATE_TABLE_REF) &&
                WriteInt(m_acceptedSocket, tableRef)                 &&
                WriteInt(m_acceptedSocket, nIndex)                   &&
                WriteInt(m_acceptedSocket, nItemNode))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

bool wxLuaDebugServer::CleanupDebugReferences()
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_CLEAR_DEBUG_REFERENCES))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

void *wxLuaThread::Entry()
{
    m_pServer->ThreadFunction();
    return 0;
}

void wxLuaDebugServer::ThreadFunction()
{
    try
    {        
	m_acceptedSocket = new wxLuaSocket(m_serverSocket->Accept());    
	if (m_acceptedSocket != NULL)
	{
            wxLuaSocket *serverSocket = m_serverSocket;            
            m_serverSocket = NULL;
            delete serverSocket;

#if wxCHECK_VERSION(2, 3, 3)	
	    wxUsleep(500);	// why ??
#endif

            // if not shutdown requested
            if (!m_fShutdown)
            {
                try
                {
                    // Notify that a client has connected and we are ready to debug
                    wxLuaDebugEvent debugEvent(wxEVT_DEBUG_CLIENT_CONNECTED);
                    
                    wxGetBaseApp()->AddPendingEvent(debugEvent);
                    
                    // Enter the debug loop
                    while (!m_fShutdown)
                    {
                        int  debugEvent = ReadByte(m_acceptedSocket);
                        switch((debugEvents) debugEvent)
                        {
                            case EVENT_DEBUG_BREAK:
                            {
                                wxString fileName   = ReadString(m_acceptedSocket);
                                int      lineNumber = ReadInt(m_acceptedSocket);
                                
                                wxLuaDebugEvent debugEvent(wxEVT_DEBUG_BREAK, lineNumber, fileName);
                                
                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                            
                            case EVENT_DEBUG_PRINT:
                            {
                                wxString strMessage = ReadString(m_acceptedSocket);
                                
                                wxLuaDebugEvent debugEvent(wxEVT_DEBUG_PRINT);
                                debugEvent.SetMessage(strMessage);

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                            
                            case EVENT_DEBUG_ERROR:
                            {
                                wxString strMessage = ReadString(m_acceptedSocket);
                                
                                wxLuaDebugEvent debugEvent(wxEVT_DEBUG_ERROR);
                                debugEvent.SetMessage(strMessage);                            

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                            
                            case EVENT_DEBUG_EXIT:
                            {
                                wxLuaDebugEvent debugEvent(wxEVT_DEBUG_EXIT);                        
                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                                m_fShutdown = true;
                            }
                            break;
                            
                            case EVENT_DEBUG_STACK_ENUM:
                            {
                                wxLuaDebugEvent  debugEvent(wxEVT_DEBUG_STACK_ENUM);
                                wxLuaDebugData     *pDebugData = ReadDebugData(m_acceptedSocket);
                                if (pDebugData != NULL)
                                    debugEvent.SetDebugData(-1, pDebugData);

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                            
                            case EVENT_DEBUG_STACK_ENTRY_ENUM:
                            {
                                wxLuaDebugEvent  debugEvent(wxEVT_DEBUG_STACK_ENTRY_ENUM);
                                int              stackRef   = ReadInt(m_acceptedSocket);
                                wxLuaDebugData     *pDebugData = ReadDebugData(m_acceptedSocket);
                                if (pDebugData != NULL)
                                    debugEvent.SetDebugData(stackRef, pDebugData);

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                            
                            case EVENT_DEBUG_TABLE_ENUM:                    
                            {
                                wxLuaDebugEvent  debugEvent(wxEVT_DEBUG_TABLE_ENUM);
                                int              itemNode   = ReadInt(m_acceptedSocket);
                                wxLuaDebugData     *pDebugData = ReadDebugData(m_acceptedSocket);
                                if (pDebugData != NULL)
                                    debugEvent.SetDebugData(itemNode, pDebugData);

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                                
                            case EVENT_DEBUG_EVALUATE_EXPR:
                            {
                                wxLuaDebugEvent  debugEvent(wxEVT_DEBUG_EVALUATE_EXPR);
                                int              exprRef   = ReadInt(m_acceptedSocket);
                                wxString		 strResult = ReadString(m_acceptedSocket);

                                debugEvent.SetMessage(strResult);
                                debugEvent.SetDebugData(exprRef);

                                wxGetBaseApp()->AddPendingEvent(debugEvent);
                            }
                            break;
                        }
                    }
                }
                catch(wxLuaSocketException & /*e*/)
                {
                }
            }
            
            // delete the accepted socket
            if (m_acceptedSocket != NULL)
            {
                wxLuaSocket *acceptedSocket = m_acceptedSocket;            
		m_acceptedSocket = NULL;
		delete acceptedSocket;
            }
        }        
    }
    catch(wxLuaSocketException & /*e*/)
    {
    }
}

void wxLuaThread::OnExit()
{
}

#if wxCHECK_VERSION(2, 3, 0)	
bool wxLuaDebugServer::DisplayStackDialog(wxWindow *pParent)
{
    if (m_pStackFrameDialog == NULL)
    {
        m_pStackFrameDialog = new wxLuaStackFrame(pParent,
                                                  _("Stack frame"), 
                                                  wxDefaultPosition, 
                                                  wxSize(500, 250), 
                                                  this);
        m_pStackFrameDialog->ShowModal();
        m_pStackFrameDialog->Destroy();
        m_pStackFrameDialog = NULL;
        return true;
    }
    return false;
}
#endif

bool wxLuaDebugServer::EvaluateExpr(int exprRef, const wxString &strExpression)
{
    if (m_acceptedSocket != NULL)
    {
        try
        {
            if (WriteByte(m_acceptedSocket, CMD_EVALUATE_EXPR) &&
                WriteInt(m_acceptedSocket, exprRef)            &&
                WriteString(m_acceptedSocket, strExpression))
            {
                return true;
            }
        }
        catch(wxLuaSocketException & /*e*/)
        {
        }
    }
    return false;
}

// ----------------------------------------------------------------------------
// wxLuaDebugEvent
// ----------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(wxLuaDebugEvent, wxEvent)

wxLuaDebugEvent::wxLuaDebugEvent()
{
}

wxLuaDebugEvent::wxLuaDebugEvent(int eventType)
{
    SetEventType(eventType);
    
    m_fHasMessage = false;
    m_pDebugData  = NULL;
    m_nReference  = -1;
}

wxLuaDebugEvent::wxLuaDebugEvent(int         eventType,
                                 int         lineNumber,    
                                 const wxString &file)
{
    SetEventType(eventType);
    
    m_lineNumber  = lineNumber;
    m_fileName    = file;
    m_fHasMessage = false;
    m_nReference  = -1;
    m_pDebugData  = NULL;    
}

wxLuaDebugEvent::~wxLuaDebugEvent()
{
    if (m_pDebugData != NULL)
        delete m_pDebugData;
}

void wxLuaDebugEvent::SetMessage(const wxString &pMessage)
{
    m_strMessage  = pMessage;
    m_fHasMessage = true;
}

void wxLuaDebugEvent::SetDebugData(int nReference, wxLuaDebugData *pData)
{
    m_nReference = nReference;
    m_pDebugData = pData;
}

int wxLuaDebugEvent::GetLineNumber() const
{
    return m_lineNumber;
}

wxString wxLuaDebugEvent::GetFileName() const
{
    return m_fileName;
}

wxString wxLuaDebugEvent::GetMessage() const
{
    return m_strMessage;
}

const wxLuaDebugData *wxLuaDebugEvent::GetDebugData() const
{
    return m_pDebugData;
}

int wxLuaDebugEvent::GetReference() const
{
	return m_nReference;
}

wxEvent *wxLuaDebugEvent::Clone() const
{
    wxLuaDebugEvent *pEvent = new wxLuaDebugEvent(GetEventType(),
                                                  m_lineNumber,
                                                  m_fileName);
    if (pEvent != NULL)
    {
        if (m_fHasMessage)
            pEvent->SetMessage(m_strMessage);

        if (m_pDebugData != NULL)
            pEvent->SetDebugData(m_nReference, m_pDebugData->Clone());
	else
            pEvent->SetDebugData(m_nReference);
    }
    return pEvent;
}
