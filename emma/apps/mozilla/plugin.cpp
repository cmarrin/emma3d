/* -*- Mode: C++; tab-width: 4; indent-tabs-mode: nil; c-basic-offset: 4 -*- */
/* ***** BEGIN LICENSE BLOCK *****
* Version: NPL 1.1/GPL 2.0/LGPL 2.1
*
* The contents of this file are subject to the Netscape Public License
* Version 1.1 (the "License"); you may not use this file except in
* compliance with the License. You may obtain a copy of the License at
* http://www.mozilla.org/NPL/
*
* Software distributed under the License is distributed on an "AS IS" basis,
* WITHOUT WARRANTY OF ANY KIND, either express or implied. See the License
* for the specific language governing rights and limitations under the
* License.
*
* The Original Code is mozilla.org code.
*
* The Initial Developer of the Original Code is 
* Netscape Communications Corporation.
* Portions created by the Initial Developer are Copyright (C) 1998
* the Initial Developer. All Rights Reserved.
*
* Contributor(s):
*
* Alternatively, the contents of this file may be used under the terms of
* either the GNU General Public License Version 2 or later (the "GPL"), or 
* the GNU Lesser General Public License Version 2.1 or later (the "LGPL"),
* in which case the provisions of the GPL or the LGPL are applicable instead
* of those above. If you wish to allow use of your version of this file only
* under the terms of either the GPL or the LGPL, and not to allow others to
* use your version of this file under the terms of the NPL, indicate your
* decision by deleting the provisions above and replace them with the notice
* and other provisions required by the GPL or the LGPL. If you do not delete
* the provisions above, a recipient may use your version of this file under
* the terms of any one of the NPL, the GPL or the LGPL.
*
* ***** END LICENSE BLOCK ***** */

#include <windows.h>
#include <windowsx.h>
#include <sys/stat.h>
#include <direct.h>

#include "plugin.h"
#include "nsIServiceManager.h"
#include "nsISupportsUtils.h" // some usefule macros are defined here

#include "SDL_events.h"
#include "EmmaIInstance.h"

#include "EmmaWin32KeyHelper.h"

HCURSOR gCursor = NULL;


//////////////////////////////////////
// ScriptableObject definition
//////////////////////////////////////

class ScriptablePluginObject :  public NPObject
{
public:
  ScriptablePluginObject(NPP inst) : myInstance(inst)
  {
  }

	virtual void Invalidate()											{ }
	virtual bool HasMethod(NPIdentifier name);
	virtual bool Invoke(NPIdentifier name, const NPVariant *args,
						uint32_t argCount, NPVariant *result);
	virtual bool InvokeDefault(const NPVariant *args, uint32_t argCount,
								NPVariant *result);
	virtual bool HasProperty(NPIdentifier name);
	virtual bool GetProperty(NPIdentifier name, NPVariant *result);
	virtual bool SetProperty(NPIdentifier name, const NPVariant *value);
	virtual bool RemoveProperty(NPIdentifier name)						{ return false; }

	static void _Deallocate(NPObject *npobj);
	static void _Invalidate(NPObject *npobj);
	static bool _HasMethod(NPObject *npobj, NPIdentifier name);
	static bool _Invoke(NPObject *npobj, NPIdentifier name,
                      const NPVariant *args, uint32_t argCount,
                      NPVariant *result);
  static bool _InvokeDefault(NPObject *npobj, const NPVariant *args,
                             uint32_t argCount, NPVariant *result);
  static bool _HasProperty(NPObject * npobj, NPIdentifier name);
  static bool _GetProperty(NPObject *npobj, NPIdentifier name,
                           NPVariant *result);
  static bool _SetProperty(NPObject *npobj, NPIdentifier name,
                           const NPVariant *value);
  static bool _RemoveProperty(NPObject *npobj, NPIdentifier name);

  void	setPlugin(nsPluginInstance* plugin)	{ myPlugin = plugin; }

private:
  NPP				myInstance;
  nsPluginInstance* myPlugin;
};

void
ScriptablePluginObject::_Deallocate(NPObject *npobj)
{
  // Call the virtual destructor.
  delete (ScriptablePluginObject *)npobj;
}

void
ScriptablePluginObject::_Invalidate(NPObject *npobj)
{
  ((ScriptablePluginObject *)npobj)->Invalidate();
}

bool
ScriptablePluginObject::_HasMethod(NPObject *npobj, NPIdentifier name)
{
  return ((ScriptablePluginObject *)npobj)->HasMethod(name);
}

bool
ScriptablePluginObject::_Invoke(NPObject *npobj, NPIdentifier name,
                                    const NPVariant *args, uint32_t argCount,
                                    NPVariant *result)
{
  return ((ScriptablePluginObject *)npobj)->Invoke(name, args, argCount, result);
}

bool
ScriptablePluginObject::_InvokeDefault(NPObject *npobj,
                                           const NPVariant *args,
                                           uint32_t argCount,
                                           NPVariant *result)
{
  return ((ScriptablePluginObject *)npobj)->InvokeDefault(args, argCount, result);
}

bool
ScriptablePluginObject::_HasProperty(NPObject * npobj, NPIdentifier name)
{
  return ((ScriptablePluginObject *)npobj)->HasProperty(name);
}

bool
ScriptablePluginObject::_GetProperty(NPObject *npobj, NPIdentifier name,
                                         NPVariant *result)
{
  return ((ScriptablePluginObject *)npobj)->GetProperty(name, result);
}

bool
ScriptablePluginObject::_SetProperty(NPObject *npobj, NPIdentifier name,
                                         const NPVariant *value)
{
  return ((ScriptablePluginObject *)npobj)->SetProperty(name, value);
}

bool
ScriptablePluginObject::_RemoveProperty(NPObject *npobj, NPIdentifier name)
{
  return ((ScriptablePluginObject *)npobj)->RemoveProperty(name);
}

bool
ScriptablePluginObject::HasMethod(NPIdentifier name)
{
	Fusion::String sname = NPN_UTF8FromIdentifier(name);
	return sname == "call" || sname == "eval";
}

bool
ScriptablePluginObject::HasProperty(NPIdentifier name)
{
	return false;
}

bool
ScriptablePluginObject::GetProperty(NPIdentifier name, NPVariant *result)
{
	return false;
}

bool
ScriptablePluginObject:: SetProperty(NPIdentifier name, const NPVariant *value)
{
	return false;
}

bool
ScriptablePluginObject::Invoke(NPIdentifier name, const NPVariant *args,
                               uint32_t argCount, NPVariant *result)
{
	if (myPlugin->getEmmaInstance() == NULL) {
		return false;
	}

	Fusion::String sname = NPN_UTF8FromIdentifier(name);
	if (sname != "call" && sname != "eval") {
		return false;
	}

	if (argCount < 1 || !NPVARIANT_IS_STRING(args[0])) {
		return false;
	}

	NPString nps = NPVARIANT_TO_STRING(args[0]);
	Fusion::String func;
	func += "root.page.";
	func += Fusion::String(nps.utf8characters, nps.utf8length);
    
    if ( sname == "call" ) {
        func += "(";

        for (uint32_t i = 1; i < argCount; ++i) {
            if (i != 1) {
                func += ", ";
            }

            if (NPVARIANT_IS_BOOLEAN(args[i])) {
                func += NPVARIANT_TO_BOOLEAN(args[i]) ? "true" : "false";
            }
            else if (NPVARIANT_IS_INT32(args[i])) {
                char s[30];
                sprintf(s, "%d", (int32_t) NPVARIANT_TO_INT32(args[i]));
                func += s;
            }
            else if (NPVARIANT_IS_DOUBLE(args[i])) {
                char s[50];
                sprintf(s, "%.12g", NPVARIANT_TO_DOUBLE(args[i]));
                func += s;
            }
            else if (NPVARIANT_IS_STRING(args[i])) {
                NPString nps = NPVARIANT_TO_STRING(args[i]);
                Fusion::String s(nps.utf8characters, nps.utf8length);
                func += "\"";
                func += s;
                func += "\"";
            }
        }

        func += ")";
    }
	myPlugin->getEmmaInstance()->addDeferredEvent(func.getString());
	return true;
}

bool
ScriptablePluginObject::InvokeDefault(const NPVariant *args, uint32_t argCount,
                                      NPVariant *result)
{
	return false;
}

static NPObject *
AllocateScriptablePluginObject(NPP npp, NPClass *aClass)
{
  return new ScriptablePluginObject(npp);
}

static NPClass sScriptablePluginObject_NPClass = {
	NP_CLASS_STRUCT_VERSION,
	AllocateScriptablePluginObject,
	ScriptablePluginObject::_Deallocate,
	ScriptablePluginObject::_Invalidate,
	ScriptablePluginObject::_HasMethod,
	ScriptablePluginObject::_Invoke,
	ScriptablePluginObject::_InvokeDefault,
	ScriptablePluginObject::_HasProperty,
	ScriptablePluginObject::_GetProperty,
	ScriptablePluginObject::_SetProperty,
	ScriptablePluginObject::_RemoveProperty
};

//////////////////////////////////////
//
// general initialization and shutdown
//
#define WM_CALL_GETURL  WM_USER
#define WM_CALL_PAGE	WM_USER+1

using namespace Emma;

IBaseApp* 	myEmmaBaseApp = NULL;
char		szLastEmmaDllLocation[1024] = "";

#define SZ_EMMADLL		"emma.dll"
#define SZ_NPEMMADLL	"npemma.dll"
#define SZ_EMMAREGKEY	"SOFTWARE\\emma3d.org\\Emma"
#define SZ_EMMAINSTALLDIR "Install Directory"

typedef void (CALLBACK* LPFNSETDLLDIRECTORY)(LPCTSTR);

LPFNSETDLLDIRECTORY gpSetDllDirectory = NULL;

bool _callSetDllDirectory(LPCTSTR lpPathName)
{
	bool retValue = false;
	HMODULE hmod;

	if((hmod=GetModuleHandle("kernel32.dll"))) 
	{
		gpSetDllDirectory = (LPFNSETDLLDIRECTORY)GetProcAddress(hmod, "SetDllDirectoryA");

		if(gpSetDllDirectory) 
		{
			gpSetDllDirectory(lpPathName);
			retValue = true;
		}
	}
	return retValue;
}

HMODULE _callLoadLibrary(LPCTSTR lpModuleName, LPCTSTR lpPathName)
{
	HMODULE hMod = NULL;

	if(gpSetDllDirectory) 
	{
		// running on win xp
		hMod = LoadLibrary(lpModuleName);
	}
	else
	{
		// we're not on Win XP
		// do the hoopla to load the DLL from another directory
		char cpath[1024];
		_getcwd(cpath,sizeof(cpath));
		
		char path[1024];
		strcpy(path,lpPathName);
		// get rid of the last /
		if ( '\\' == path[ strlen(path)-1 ] )
		{
			path[ strlen(path)-1 ] = 0;
		}

		struct _stat buf;
		if ( 0 == _stat( path, &buf ) )
		{
			// if directory exists
			chdir(path);
		}
		hMod = LoadLibraryEx(lpModuleName,NULL, LOAD_WITH_ALTERED_SEARCH_PATH);

		chdir(cpath);
	}
	return hMod;
}

void _getEmmaPluginPath(char* p, int size)
{
	// get where npemma.dll is
	int len = GetModuleFileName(GetModuleHandle(SZ_NPEMMADLL),p,size);
	assert(len>0);
	for ( int i=len-1;  i>=0; i--)
	{
		if ( '\\' == p[i] )
		{
			p[i+1]=0;
			break;
		}
	}
}

void _readRegistryKey(const char* regKey, const char* regName, char* value, int sizeIn)
{
    DWORD ret;
    DWORD size = sizeIn;
	HKEY hKey = NULL;
	
	//HKEY_CURRENT_USER\Software\emma3d.org\Emma
	ret = RegOpenKeyEx(HKEY_CURRENT_USER, regKey, 0, KEY_READ, &hKey);
	
	if ( hKey )
	{
		ret = RegQueryValueEx(hKey, regName, NULL, NULL, (LPBYTE)value, &size);
		value[size-1] = 0;

		RegCloseKey(hKey);
	}
}

HMODULE _loadEmmaDll(char* szEmmaLocation)
{
	HMODULE h = NULL;
	char pluginPath[1024];

	// 1 ) look in the same folder as this module
	{
		_getEmmaPluginPath(&pluginPath[0],1024);
		strcpy(szEmmaLocation,pluginPath);
		_callSetDllDirectory(pluginPath);
		h=_callLoadLibrary(SZ_EMMADLL, pluginPath);

		// on a reload, even though emma.dll may have been loaded from c:\program files\emma,
		// since it's already in memory, we may be confused to think it came from here
		// so use the last know good location if it's not null
		if ( NULL != h && strlen(szLastEmmaDllLocation) > 0 )
		{
			strcpy(szEmmaLocation,szLastEmmaDllLocation);
		}
	}

	// 2 ) if not, look in the 'emma' subdirectory
	if ( NULL == h )
	{
		char emmaSubPath[1024];
		strcpy(emmaSubPath,pluginPath);
		strcat(emmaSubPath,"emma");

		// if this directory exists, then add it to the list of possible places for this dll to exist
		struct _stat buf;
		if ( 0 == _stat( emmaSubPath, &buf ) )
		{
			// if directory exists
			strcpy(szEmmaLocation,emmaSubPath);

			_callSetDllDirectory(emmaSubPath);
			h=_callLoadLibrary(SZ_EMMADLL, emmaSubPath);
			if ( NULL != h )
			{
				// if loaded, remember the location
				strcpy(szLastEmmaDllLocation,emmaSubPath);
			}
		}
	}

	// 3 ) if not, look in the registry, find where Emma is installed, load it from there
	if ( NULL == h )
	{
		char emmaRegistryPath[1024] = "";

		_readRegistryKey(SZ_EMMAREGKEY, SZ_EMMAINSTALLDIR, emmaRegistryPath, 1024);

		if ( 0 != strlen(emmaRegistryPath) )
		{

			// if there is a backslash at the end, remove it
			if ( emmaRegistryPath[ strlen(emmaRegistryPath) - 1 ] == '\\' )
			{
				emmaRegistryPath[ strlen(emmaRegistryPath) - 1 ] = 0;
			}

			struct _stat buf;
			if ( 0 == _stat( emmaRegistryPath, &buf ) )
			{
				strcpy(szEmmaLocation,emmaRegistryPath);
				// if directory exists
				_callSetDllDirectory(emmaRegistryPath);
				h=_callLoadLibrary(SZ_EMMADLL,emmaRegistryPath );
				if ( NULL != h )
				{
					// if loaded, remember the location
					strcpy(szLastEmmaDllLocation,emmaRegistryPath);
				}
			}
		}
	}

	return h;
}

IBaseApp* _createBaseApp()
{
	IBaseApp* r = NULL;

	// find emma.dll, load it and call createBaseApp to get the app pointer

	// find emma.dll
	char szEmmaLocation[1024];

	HMODULE h = _loadEmmaDll(szEmmaLocation);
	//assert(h);
	if ( h )
	{
		IBaseApp* (*f)(const char*) = reinterpret_cast<IBaseApp* (*)(const char*)>(GetProcAddress(h,"createBaseApp"));
		assert(f);
		if ( NULL != f )
		{
			assert(strlen(szEmmaLocation)>0);
			// make sure it closes with a backslash
			if ( szEmmaLocation[ strlen(szEmmaLocation) - 1 ] != '\\' )
			{
				strcat(szEmmaLocation,"\\");
			}
			r = f(szEmmaLocation);
			assert(r);
		}
	}
	else
	{
		// some error message to the user...
		MessageBox(NULL,"Emma.dll could not be found! Please re-install Emma","Error loading Emma plugin",MB_OK);
	}
	return r;
}

NPError NS_PluginInitialize()
{
	gCursor = NULL;

/*	// get the path to the dll
	char name[1024];

	HMODULE hModule = NULL;

	// First check if npemma.dll is loaded and return its path
	hModule=GetModuleHandle(SZ_NPEMMADLL);

	// Else, hModule will be NULL, in which case, the following will return the application's path
	int len = GetModuleFileName(hModule,name,1024);

	assert(len>0);
	for ( int i=len-1;  i>=0; i--)
	{
		if ( '\\' == name[i] )
		{
			name[i+1]=0;
			break;
		}
	}
*/
	myEmmaBaseApp = _createBaseApp(); //name); //Emma::IBaseApp::createBaseApp(name);

	//assert( NULL != myEmmaBaseApp );

	Emma::InitKeymap();

	return NPERR_NO_ERROR;
}

void NS_PluginShutdown()
{
	if ( myEmmaBaseApp && Fusion::OK == myEmmaBaseApp->destroyBaseApp() )
	{
		myEmmaBaseApp = NULL;
	}
}

/////////////////////////////////////////////////////////////
//
// construction and destruction of our plugin instance object
//
nsPluginInstanceBase * NS_NewPluginInstance(nsPluginCreateData * aCreateDataStruct)
{
	if(!aCreateDataStruct)
		return NULL;

	nsPluginInstance * plugin = new nsPluginInstance(aCreateDataStruct/*->instance*/);

	return plugin;
}

void NS_DestroyPluginInstance(nsPluginInstanceBase * aPlugin)
{
	if(aPlugin)
		delete (nsPluginInstance *)aPlugin;
}

void nsPluginInstance::_resolveSRC()
{
	if ( strncmp(myResolvedSRC.getString(), "file:///", 8) == 0)
	{
		myResolvedSRC.deleteSubString(0,8);
	}
}

////////////////////////////////////////
//
// nsPluginInstance class implementation
//
nsPluginInstance::nsPluginInstance(nsPluginCreateData* p)
: nsPluginInstanceBase(),
mInstance(p->instance),
myScriptableObject(NULL),
mInitialized(FALSE),
mhWnd(NULL),
myEmmaInstance(NULL),
myHeight(0),
myWidth(0),
mySRC(""),
myResolvedSRC(""),
mybCalledSetSRC(false),
mylpOldProc(NULL),
myKeyboardHook(NULL)
{
	myHttpFactory.setApp(this);
	mString[0] = '\0';

	//application/x-lua|application/x-lua-compiled|application/x-emma-ema|application/x-emma-xma|model/mesh
	assert( !strcmp(p->type,"application/x-lua") ||  
			!strcmp(p->type,"application/x-lua-compiled") || 
			!strcmp(p->type,"application/x-emma-ema") ||  
			!strcmp(p->type,"application/x-emma-xma") ||  
			!strcmp(p->type,"model/mesh"));

	// make sure we get the relevant params from
	assert( p->argc > 0 );
	for ( int i=0; i<p->argc; i++)
	{
		if ( !stricmp(p->argn[i],"src") )
		{
			mySRC = Fusion::String(p->argv[i]);
		}
		//TODO handle rest of the params
		else if ( !stricmp(p->argn[i],"type") )
		{
		}
		else if ( !stricmp(p->argn[i],"height") )
		{
			sscanf(p->argv[i],"%d",&myHeight);
		}
		else if ( !stricmp(p->argn[i],"width") )
		{
			sscanf(p->argv[i],"%d",&myWidth);
		}
	}

	NPN_GetValue(getNPP(), NPNVWindowNPObject, &myWindowObj);
}

nsPluginInstance::~nsPluginInstance()
{
	if (myScriptableObject)
		NPN_ReleaseObject(myScriptableObject);
	if (myWindowObj)
		NPN_ReleaseObject(myWindowObj);

	myWindowObj = 0;
}

NPObject*
nsPluginInstance::getScriptableObject()
{
	if (!myScriptableObject) {
		myScriptableObject = NPN_CreateObject(getNPP(), &sScriptablePluginObject_NPClass);
		((ScriptablePluginObject *) myScriptableObject)->setPlugin(this);
	}

	if (myScriptableObject) {
		NPN_RetainObject(myScriptableObject);
	}

	return myScriptableObject;
}

static LRESULT CALLBACK PluginWinProc(HWND, UINT, WPARAM, LPARAM);

bool
nsPluginInstance::handleExternalCall(const char* func, 
									 const Fusion::Vector<const char*>& args)
{
	// we need to call the page on the page thread, so send a message to it
	Fusion::Vector<const char*>* vals = new Fusion::Vector<const char*>();
	vals->append(strdup(func));
	int32_t n = args.getNum();
	for (int32_t i = 0; i < n; ++i) {
		vals->append(strdup(args[i]));
	}

	::PostMessage(mhWnd, WM_CALL_PAGE, 0, (LPARAM) vals);
	return 0;
}

void nsPluginInstance::_createInstance()
{
	assert(NULL==myEmmaInstance);

	if ( myEmmaBaseApp )
	{
		::putenv("$CONTAINER_NAME=mozilla");

		const char* str = "require 'extensions@EmmaEmaTranslator.emx'\n"
						  "require 'extensions@EmmaXmaTranslator.lua'\n"
						  "require 'extensions@EmmaMeshTranslator.emx'\n";
		myEmmaInstance = myEmmaBaseApp->createInstance(myResolvedSRC, str);
		assert(myEmmaInstance);

		// tell Emma we will handle http access
		myEmmaInstance->registerProtocolHandler("http",&myHttpFactory);
		myEmmaInstance->registerProtocolHandler("https",&myHttpFactory);

		// add function for call to page
		myEmmaInstance->registerExternalCallHandler(this);
	}
}

// when we tell mozilla to fetch a URL for us,
// it calls
// NPP_NewStream, NPP_WriteReady and NPP_Write, and NPP_DestroyStream
//
NPError nsPluginInstance::NewStream(NPMIMEType type, NPStream* stream, 
                            NPBool seekable, uint16* stype)         
{ 

	if ( NULL == stream->notifyData )
	{
		myResolvedSRC = Fusion::String(stream->url);

		_resolveSRC();

		// if ran init but did not call set src yet
		if ( NULL!= mhWnd && !mybCalledSetSRC )
		{
			_createInstance();

			if (myEmmaInstance)
			{
				mybCalledSetSRC = true;

				if ( mInitialized )
				{
					// window is ready, set the window handle in Emma
					Fusion::ResultType ret = myEmmaInstance->setWindow(this);
					assert(Fusion::OK==ret);
				}
			}
		}
	}
	return NPERR_NO_ERROR; 
}

void		
nsPluginInstance::URLNotify(const char* url, NPReason reason, void* notifyData)
{
	switch( reason ) 
	{
	case NPRES_DONE :
		// do nothing
		{
			AppHttp* pAppHttp = (AppHttp*)notifyData;
			assert(pAppHttp);
			pAppHttp->readCompleted();
			//pAppHttp->close();
		}
		break;

	case NPRES_USER_BREAK:
			//User canceled stream directly by clicking the Stop button or indirectly by some action such as deleting the instance or initiating higher-priority network operations. 
			// or Emma code did a close on the apphttp object right after opening it
		{
			// don't do anything
		}
		break;			
	case NPRES_NETWORK_ERR: 
			//Stream failed due to problems with network, disk I/O, lack of memory, or other problems. 
		{
			AppHttp* pAppHttp = (AppHttp*)notifyData;
			assert(pAppHttp);

			// somehow this request ended, tell the apphttp object
			pAppHttp->openFailed();
		}
		break;

	}
}

int32 nsPluginInstance::WriteReady (NPStream *stream)
{
	return Emma::AppHttp::READBUFFERSIZE; 

}
int32 nsPluginInstance::Write (NPStream *stream, int32 offset, int32 len, void *buffer)
{
	int retLength = -1;

	// send this data to AppHttp
	AppHttp* pAppHttp = (AppHttp*)stream->notifyData;
	//assert(pAppHttp);
	if ( pAppHttp )
	{
		retLength = pAppHttp->writeCallback((void*)((unsigned char*)buffer),len);
	}
	return retLength; 
}

NPError nsPluginInstance::DestroyStream (NPStream *stream, NPError reason)
{
	return NPERR_NO_ERROR; 
}

LRESULT CALLBACK nsPluginInstance::kbHookProc(int code, WPARAM wParam, LPARAM lParam)
{
	if (code == HC_NOREMOVE) 
	{
        return 0;	   
    }
	else if (code >= 0) 
	{
		nsPluginInstance* p = (nsPluginInstance*)(GetWindowLong(GetFocus(),GWL_USERDATA));

		if ( p )
		{
			Emma::IInstance* i = p->getEmmaInstance();
			
			//assert(i);

			// only send key down events
			if ( i )
			{
				//(HIWORD(lParam) & KF_UP) == 0 // The key is being pressed

				SDL_Event e;
				e.type = (HIWORD(lParam) & KF_UP) ? SDL_KEYUP : SDL_KEYDOWN;

				//OutputDebugString( (HIWORD(lParam) & KF_UP) ? "KEY UP !" : "KEY DOWN !!!!");

				e.key.type = e.type;
				e.key.which = 0;
				e.key.state = (HIWORD(lParam) & KF_UP) ? SDL_RELEASED : SDL_PRESSED;

				e.key.keysym.sym = Emma::VK_keymap[wParam];

				i->processEvent(e);
			}
		}
	}

	// no matter what, always pass the event to the next in line
    return ::CallNextHookEx(NULL/*myKeyboardHook*/, code, wParam, lParam);
}


NPBool nsPluginInstance::init(NPWindow* aWindow)
{
	if(aWindow == NULL)
		return FALSE;

	mhWnd = (HWND)aWindow->window;
	if(mhWnd == NULL)
	{
		return FALSE;
	}

	RECT rc;
	if ( GetClientRect(mhWnd,&rc) )
	{
		myWidth = rc.right - rc.left;
		myHeight =  rc.bottom - rc.top;
	}


	if ( !myResolvedSRC.isEmpty() )
	{
		//ret = myEmmaInstance->setProperty("SRC", myResolvedSRC.getString() );
		//assert(OK==ret);
		_createInstance();
		mybCalledSetSRC = true;

		assert(myEmmaInstance);
		Fusion::ResultType ret = myEmmaInstance->setWindow(this);
		assert(Fusion::OK==ret);
	}


	// subclass window so we can intercept window messages and
	// do our drawing to it
	mylpOldProc = SubclassWindow(mhWnd, (WNDPROC)PluginWinProc);

	// associate window with our nsPluginInstance object so we can access 
	// it in the window procedure
	SetWindowLong(mhWnd, GWL_USERDATA, (LONG)this);
	
	HWND p = GetParent(mhWnd);
	HWND pp = GetParent(p);
	SetWindowLong(p, GWL_USERDATA, (LONG)this);
	SetWindowLong(pp, GWL_USERDATA, (LONG)this);

	// get mouse events into the window proc
	//SetCapture(mhWnd);

	// get keyboard events on this thread
    myKeyboardHook = SetWindowsHookEx(WH_KEYBOARD,(HOOKPROC)kbHookProc, NULL, GetCurrentThreadId());

	mInitialized = TRUE;
	return TRUE;
}

void nsPluginInstance::shut()
{
	//assert(NULL!=myEmmaInstance);
	//assert(NULL!=myEmmaBaseApp);
	if ( myEmmaInstance )
	{
		myEmmaInstance->unregisterExternalCallHandler(this);
		myEmmaInstance->unregisterProtocolHandler("http");
		myEmmaInstance->unregisterProtocolHandler("https");
		myEmmaBaseApp->destroyInstance(myEmmaInstance);
		myEmmaInstance = NULL;
	}

	// subclass it back
	SubclassWindow(mhWnd, mylpOldProc);

	// unhook the keyboard hook
    UnhookWindowsHookEx(myKeyboardHook);

	mhWnd = NULL;
	mInitialized = FALSE;
}

NPBool nsPluginInstance::isInitialized()
{
	return mInitialized;
}

// this will force to draw a version string in the plugin window
void nsPluginInstance::showVersion()
{
	const char *ua = NPN_UserAgent(mInstance);
	strcpy(mString, ua);
	InvalidateRect(mhWnd, NULL, TRUE);
	UpdateWindow(mhWnd);
}

// this will clean the plugin window
void nsPluginInstance::clear()
{
	strcpy(mString, "");
	InvalidateRect(mhWnd, NULL, TRUE);
	UpdateWindow(mhWnd);
}

// ==============================
// ! Scriptability related code !
// ==============================
//
// here the plugin is asked by Mozilla to tell if it is scriptable
// we should return a valid interface id and a pointer to 
// nsScriptablePeer interface which we should have implemented
// and which should be defined in the corressponding *.xpt file
// in the bin/components folder
NPError	nsPluginInstance::GetValue(NPPVariable aVariable, void *aValue)
{
	NPError rv = NPERR_NO_ERROR;

	switch (aVariable) {
		case NPPVpluginNameString:
			*((char **)aValue) = "NPEmma";
			break;
		case NPPVpluginDescriptionString:
			*((char **)aValue) = "Emma plugin";
			break;
		case NPPVpluginScriptableNPObject:
			*(NPObject **)aValue = getScriptableObject();
			break;
		default:
			rv = NPERR_GENERIC_ERROR;
			break;
	}

	return rv;
}

static LRESULT CALLBACK PluginWinProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	nsPluginInstance* p = (nsPluginInstance*)(GetWindowLong(hWnd,GWL_USERDATA));
	Emma::IInstance* i = p->getEmmaInstance();
	//assert(i);

	switch (msg) {
	case WM_CALL_PAGE:
		{
			// call out to the page
			Fusion::Vector<const char*>* vals = (Fusion::Vector<const char*> *)(lParam);
			if (vals == NULL || vals->getNum() < 1)
				break;

			NPIdentifier name = NPN_GetStringIdentifier((*vals)[0]);
			uint32_t n = vals->getNum() - 1;
			NPVariant* args = (NPVariant*) NPN_MemAlloc(n*sizeof(NPVariant));

			for (uint32_t i = 0; i < n; ++i) {
				NULL_TO_NPVARIANT(args[i]);
				char* s = (char*) NPN_MemAlloc(strlen((*vals)[i+1])+1);
				strcpy(s, (*vals)[i+1]);
				STRINGZ_TO_NPVARIANT(s, args[i]);
			}

			NPVariant result;
			NPN_Invoke(p->getNPP(), p->getWindowObj(), name, args, n, &result);
			break;
		}
	case WM_CALL_GETURL:
		{
			char * tempUrl = (char*)wParam;
			NPN_GetURLNotify(p->getNPP(),tempUrl,NULL,(void*)lParam);
			//NPN_GetURL(p->getNPP(),url,NULL);

			// we had allocated this buffer, delete it now
			delete [] tempUrl;
		}
		break;
	case WM_SETCURSOR:
		{
			if ( NULL == gCursor )
			{
				gCursor = LoadCursor(NULL,IDC_ARROW);
			}
			SetCursor(gCursor);

			// to stop processing
			return TRUE;
		}
		break;
	case WM_SIZE:
		{
			if ( i )
			{
				SDL_Event e;
				e.resize.type = SDL_VIDEORESIZE;
				e.resize.w = GET_X_LPARAM(lParam);
				e.resize.h = GET_Y_LPARAM(lParam);

				// update the window dimensions
				p->setWidth(e.resize.w);
				p->setHeight(e.resize.h);

				e.type = SDL_VIDEORESIZE;

				i->processEvent(e);
			}
		}
		break;
	case WM_KEYDOWN:
		{
		}
		break;
	case WM_LBUTTONDOWN:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONDOWN;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_LEFT;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_LBUTTONUP:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONUP;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_LEFT;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_MOUSEMOVE:
		{
			/*wParam
				Indicates whether various virtual keys are down. This parameter can be one or more of the following values.

				MK_CONTROL
					The CTRL key is down.
				MK_LBUTTON
					The left mouse button is down.
				MK_MBUTTON
					The middle mouse button is down.
				MK_RBUTTON
					The right mouse button is down.
				MK_SHIFT
			        The SHIFT key is down.
			*/

			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEMOTION;

				e.motion.type = SDL_MOUSEMOTION;
				e.motion.which = 0;
				e.motion.state = ( wParam & MK_LBUTTON ) ? SDL_PRESSED : SDL_RELEASED;
				e.motion.x = (unsigned short)GET_X_LPARAM(lParam);
				e.motion.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_RBUTTONUP:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONUP;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_RIGHT;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_RBUTTONDOWN:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONDOWN;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_RIGHT;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_MBUTTONUP:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONUP;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_MIDDLE;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_MBUTTONDOWN:
		{
			if ( i )
			{
				SDL_Event e;
				e.type = SDL_MOUSEBUTTONDOWN;

				e.button.type = SDL_MOUSEBUTTONDOWN;
				e.button.which = 0;
				e.button.button = SDL_BUTTON_MIDDLE;
				e.button.x = (unsigned short)GET_X_LPARAM(lParam);
				e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

				i->processEvent(e);
			}
		}
		break;
	case WM_PAINT:
		{
			// draw a frame and display the string
/*			PAINTSTRUCT ps;
			HDC hdc = BeginPaint(hWnd, &ps);
			RECT rc;
			GetClientRect(hWnd, &rc);
			FrameRect(hdc, &rc, GetStockBrush(BLACK_BRUSH));

			// get our plugin instance object and ask it for the version string
			nsPluginInstance *plugin = (nsPluginInstance *)GetWindowLong(hWnd, GWL_USERDATA);
			if (plugin)
				DrawText(hdc, plugin->mString, strlen(plugin->mString), &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
			else {
				char string[] = "Error occured";
				DrawText(hdc, string, strlen(string), &rc, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
			}

			EndPaint(hWnd, &ps);
*/
		}
		break;
	default:
		break;
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}


bool nsPluginInstance::callGetUrl(char*url, void* data)
{
	char* tempUrl = new char[strlen(url)+1];
	strcpy(tempUrl, url );

	//	return SendMessage(myHwnd, WM_CALL_GETURL, (WPARAM) myURL, (LPARAM) NULL);
	return PostMessage(mhWnd, WM_CALL_GETURL, (WPARAM) tempUrl, (LPARAM)data) != 0;
}

