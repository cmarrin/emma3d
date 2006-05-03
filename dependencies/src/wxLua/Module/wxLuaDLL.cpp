/////////////////////////////////////////////////////////////////////////////
// Purpose:     wxLua DLL for use with loadlib
// Author:      Johanne Winwood
// Created:     30/05/2003
// Copyright:   (c) 2003 Lomtick Software. All rights reserved.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifdef __GNUG__
    #pragma implementation "wxLuaDLL.cpp"
    #pragma interface "wxLuaDLL.cpp"
#endif

#include <wx/wxprec.h>

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#ifdef __WXMSW__
#include <wx/msw/private.h>
#endif

#include <stdio.h>
#include <string.h>

#include "wxLua.h"
#include "wxLuaLibrary.h"

wxString  g_strProgramName;
wxString  g_strNetworkName;

class wxLuaModuleApp : public wxLuaApp
{
    DECLARE_ABSTRACT_CLASS(wxLuaModuleApp);
    
public:
    wxLuaModuleApp();    
    ~wxLuaModuleApp();
    
// Override the base class virtual functions
    bool OnInit();    
    int  OnExit();    
    int MainLoop();
    void DisplayError(const wxString &errorStr) const;
};

wxLuaModuleApp& wxGetApp() 
{ 
    return *(wxLuaModuleApp *)wxTheApp; 
}

static int IndexHandler(lua_State *L)
{
    return 0;
}

static int NewIndexHandler(lua_State *L)
{
    return 0;
}

static int CallHandler(lua_State *L)
{
    return 0;
}

static int GarbageCollect(lua_State *L)
{    
    wxTheApp->OnExit();
    CleanupWxLua(L, false);
    wxEntryCleanup();
    return 0;
}

static const struct 
{
    const char    *name;
    lua_CFunction  func;
    bool           upValue;
}
funcTable[] =
{
    {"__newindex",     NewIndexHandler, true  },
    {"__index",        IndexHandler,    true  },
    {"__call",         CallHandler,     true  },
    {"__gc",           GarbageCollect,  false }
};

extern "C" int __declspec(dllexport) wxLua(lua_State *L)
{    
    int results = 0;
                
    wxApp::m_nCmdShow = SW_SHOWNORMAL;
    
    int    argc = 0;
    char **argv = NULL;
    wxEntryStart(argc, argv);
    
    if (wxTheApp != NULL)
    {
        if (wxTheApp->CallOnInit())
        {
            wxTheApp->SetExitOnFrameDelete(TRUE);

            int tableOffset = RegisterWxLuaFunctions(L);    
            lua_pushvalue(L, tableOffset);        
            lua_State **ptr = (lua_State **)lua_newuserdata(L, sizeof(lua_State *));
            if (ptr != NULL)
            {
                *ptr = L;
                
                lua_newtable(L);        
                for (unsigned iFunction = 0; iFunction < sizeof(funcTable)/sizeof(funcTable[0]); iFunction++)
                {
                    lua_pushstring(L, funcTable[iFunction].name);
                    if (funcTable[iFunction].upValue)
                    {
                        lua_pushvalue(L, -3);
                        lua_pushcclosure(L, funcTable[iFunction].func, 1);
                    }
                    else
                        lua_pushcclosure(L, funcTable[iFunction].func, 0);

                    lua_rawset(L, -3);
                }
                lua_setmetatable(L, -3);        
                lua_pushvalue(L, -1);        
                lua_getmetatable(L, -3);
                lua_setmetatable(L, -3);        
                lua_rawset(L, -3);        
                lua_pushliteral(L, "Version");
                lua_pushliteral(L, "2.6");
                lua_rawset(L, -3);        
                results = 1;
                lua_pop(L, 1);
            }
            else
            {
                lua_pop(L, 3);
            }        
        }
    }
    return results;
}

wxLuaModuleApp::wxLuaModuleApp() : wxLuaApp()
{
}
    
wxLuaModuleApp::~wxLuaModuleApp()
{
}
    
// Override the base class virtual functions
bool wxLuaModuleApp::OnInit() 
{ 
    return true; 
}
    
int  wxLuaModuleApp::OnExit() 
{ 
    int retval = 0;
    wxApp::OnExit();
    return retval; 
}
    
int wxLuaModuleApp::MainLoop()
{
    int retval = 0;
    bool initialized = (wxTopLevelWindows.GetCount() != 0);
    if (initialized)
        retval = wxApp::MainLoop();
    return retval;
}

IMPLEMENT_ABSTRACT_CLASS(wxLuaModuleApp, wxLuaApp);

void wxLuaModuleApp::DisplayError(const wxString &errorStr) const
{
#ifdef __WXMSW__
    wxMessageBox(errorStr, wxT("wxLua"));
#else
    fprintf(stderr, wx2lua(errorStr));
#endif
}

static wxApp *createApp()
{
    wxApp::CheckBuildOptions(wxBuildOptions());
    return new wxLuaModuleApp;
}

wxAppInitializer theAppInitializer((wxAppInitializerFunction) createApp); 

#ifdef __WXMSW__
BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID /*lpvReserved*/)
{
    switch(dwReason)
    {
        case DLL_PROCESS_ATTACH:
            wxSetInstance(hInstance);
            DisableThreadLibraryCalls(hInstance);
            break;

        case DLL_PROCESS_DETACH:
            break;
        
        default:
            break;
    }
    return TRUE;
}
#endif
