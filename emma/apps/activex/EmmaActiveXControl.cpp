// EmmaActiveXControl.cpp : Implementation of CEmmaActiveXControl
#include "stdafx.h"
#include "shlguid.h"
#include "EmmaActiveXControl.h"
#include "EmmaEvent.h"
#include "FusionBasic.h"

#include "EmmaWin32KeyHelper.h"

Fusion::OrderedArray<HWND, Emma::IInstance*>	CEmmaActiveXControl::myInstances;


// CEmmaActiveXControl


CEmmaActiveXControl::CEmmaActiveXControl()
{
	// important, ATL by default creates windowless controls
	m_bWindowOnly = true;

	Emma::InitKeymap();

	mySRC = L"";
	myResolvedSRC = L"";
	myEmmaBaseApp=NULL;
	myEmmaInstance=NULL;
	mybEmmaInitialized=false;
	myHwnd = NULL;
	myWidth = 0;
	myHeight = 0;
	hKeyboardHook = NULL;
	myBrowser = NULL;

}

void CEmmaActiveXControl::_initializeEmma()
{
	//myEmmaBaseApp = Emma::IBaseApp::createBaseApp();
	if ( NULL == myEmmaBaseApp )
	{
		// get the path to the dll
		char name[1024];

		HMODULE hModule = NULL;

		// First check if npemma.dll is loaded and return its path
		hModule=GetModuleHandle("emmaactivex.dll");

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

		myEmmaBaseApp = Emma::IBaseApp::createBaseApp(name);

	}

	assert( NULL != myEmmaBaseApp );

	Fusion::Basic::setenv("$CONTAINER_NAME", "activex");
	const char* str = "require 'extensions@EmmaEmaTranslator.emx'\n"
						"require 'extensions@EmmaXmaTranslator.lua'\n"
						"require 'extensions@EmmaMeshTranslator.emx'\n";
	myEmmaInstance = myEmmaBaseApp->createInstance( Fusion::String(Fusion::UString(myResolvedSRC)), str);
	assert( NULL != myEmmaInstance );

	myInstances.insert(myHwnd,myEmmaInstance);

	// set a keyboard hook
	hKeyboardHook = ::SetWindowsHookEx(WH_KEYBOARD, (HOOKPROC)CEmmaActiveXControl::fnHookKeyboard, NULL, ::GetCurrentThreadId());
	assert(NULL!=hKeyboardHook);

	// tell emma we will load http assets for it
	//myEmmaInstance->registerProtocolHandler("http",&myHttpFactory);

	Fusion::ResultType ret = myEmmaInstance->setWindow(this);
	assert(Fusion::OK==ret);

	// add function for call to page
	myEmmaInstance->registerExternalCallHandler(this);

	mybEmmaInitialized = true;
}

HRESULT CEmmaActiveXControl::FinalConstruct()
{
	return S_OK;
}

void CEmmaActiveXControl::FinalRelease() 
{
	//myEmmaInstance->unregisterProtocolHandler("http");

	// unregister the keyboard hook now
	// so we stop sending keyboard messages to emma
	::UnhookWindowsHookEx(hKeyboardHook);

	myInstances.removeKey(myHwnd);

	if ( Fusion::OK == myEmmaBaseApp->destroyInstance(myEmmaInstance) )
	{
		myEmmaInstance = NULL;

		if ( myInstances.getNum() == 0 && Fusion::OK == myEmmaBaseApp->destroyBaseApp() )
		{
			myEmmaBaseApp = NULL;
		}
	}
}

HRESULT CEmmaActiveXControl::OnDraw(ATL_DRAWINFO& di)
{
	if ( !mybEmmaInitialized ){
		IOleInPlaceActiveObjectImpl<CEmmaActiveXControl>::GetWindow( &myHwnd );
		RECT& rc = *(RECT*)di.prcBounds;
		myWidth = rc.right - rc.left;
		myHeight =  rc.bottom - rc.top;
		_initializeEmma();
	}

/*
	RECT& rc = *(RECT*)di.prcBounds;
	// Set Clip region to the rectangle specified by di.prcBounds
	HRGN hRgnOld = NULL;
	if (GetClipRgn(di.hdcDraw, hRgnOld) != 1)
		hRgnOld = NULL;
	bool bSelectOldRgn = false;

	HRGN hRgnNew = CreateRectRgn(rc.left, rc.top, rc.right, rc.bottom);

	if (hRgnNew != NULL)
	{
		bSelectOldRgn = (SelectClipRgn(di.hdcDraw, hRgnNew) != ERROR);
	}

	Rectangle(di.hdcDraw, rc.left, rc.top, rc.right, rc.bottom);
	SetTextAlign(di.hdcDraw, TA_CENTER|TA_BASELINE);
	LPCTSTR pszText = _T("ATL 7.0 : EmmaActiveXControl");
	TextOut(di.hdcDraw, 
		(rc.left + rc.right) / 2, 
		(rc.top + rc.bottom) / 2, 
		pszText, 
		lstrlen(pszText));

	if (bSelectOldRgn)
		SelectClipRgn(di.hdcDraw, hRgnOld);
*/
	return S_OK;
}

STDMETHODIMP CEmmaActiveXControl::get_SRC(BSTR* pVal)
{
	pVal = &mySRC;
	return S_OK;
}

STDMETHODIMP CEmmaActiveXControl::put_SRC(BSTR newVal)
{
	mySRC = newVal;
	_resolveSRC();
	return S_OK;
}

void CEmmaActiveXControl::_resolveSRC()
{
	myResolvedSRC = mySRC; 

	CComBSTR src = mySRC;
	CComBSTR resolvedsrc = myResolvedSRC;

	USES_CONVERSION;
 
	if ( src.m_str[0] == '\\' || src.m_str[0] == '/' )
	{
	}
    // It is a relative URL if this returns FALSE
    else if ( S_FALSE == IsValidURL(NULL, src, 0 ) ) 
    {
        // get the full path of the base document
        LPMONIKER pClientMoniker = NULL;
		
        if ( S_OK == m_spClientSite->GetMoniker(
			OLEGETMONIKER_ONLYIFTHERE, 
			OLEWHICHMK_CONTAINER, 
			&pClientMoniker) ) 
		{
            LPOLESTR lpClientBaseUrl = NULL;                  
            IBindCtx *pBindContext = NULL; 
			
            if (CreateBindCtx( 0, &pBindContext ) == S_OK ) 
			{
                // resolve the relative path with the base path of the base document
                pClientMoniker->GetDisplayName( pBindContext, NULL, &lpClientBaseUrl );
				
                
                LPSTR lpStrClientBaseUrl = OLE2A(lpClientBaseUrl);
				
				// get the pointer to the end of the url path
                char *pEnd1 = strrchr(lpStrClientBaseUrl,'/');
                char *pEnd2 = strrchr(lpStrClientBaseUrl,'\\');
				
                char *pEnd = pEnd1 > pEnd2 ? pEnd1 : pEnd2;
				
                if ( pEnd != NULL ) 
				{
                    strcpy(pEnd+1,OLE2A(src));
                    resolvedsrc = A2OLE(lpStrClientBaseUrl);
                }
				
                pBindContext->Release();
            }                       
        }
    }

	//resolvedsrc.ToLower();

	if ( !wcsncmp(resolvedsrc.m_str,L"file://",7) )
	{
		// get rid of the file://
		resolvedsrc.m_str = resolvedsrc.m_str+7;
	}

	myResolvedSRC = resolvedsrc;

	resolvedsrc.Detach();
	src.Detach();
}

LRESULT CEmmaActiveXControl::OnSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ( myEmmaInstance )
	{
		SDL_Event e;
		e.resize.type = SDL_VIDEORESIZE;
		e.resize.w = GET_X_LPARAM(lParam);
		e.resize.h = GET_Y_LPARAM(lParam);

		// update the window dimensions
		myWidth  = e.resize.w;
		myHeight = e.resize.h;

		e.type = SDL_VIDEORESIZE;

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
	}	
    return S_FALSE;
}


LRESULT CEmmaActiveXControl::OnMouseLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ( myEmmaInstance )
	{
		//SetCapture();  
		
		SDL_Event e;
		e.type = SDL_MOUSEBUTTONDOWN;

		e.button.type = SDL_MOUSEBUTTONDOWN;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_LEFT;
		e.button.x = (unsigned short)GET_X_LPARAM(lParam);
		e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }
    return S_OK;
}

LRESULT CEmmaActiveXControl::OnMouseLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ( myEmmaInstance )
	{
		//SetCapture();  
		
		SDL_Event e;
		e.type = SDL_MOUSEBUTTONUP;

		e.button.type = SDL_MOUSEBUTTONUP;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_LEFT;
		e.button.x = (unsigned short)GET_X_LPARAM(lParam);
		e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }
    return S_OK;
}

LRESULT CEmmaActiveXControl::OnMouseRButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ( myEmmaInstance )
	{
		//SetCapture();  
		
		SDL_Event e;
		e.type = SDL_MOUSEBUTTONDOWN;

		e.button.type = SDL_MOUSEBUTTONDOWN;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_RIGHT;
		e.button.x = (unsigned short)GET_X_LPARAM(lParam);
		e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }
    return S_OK;
}

LRESULT CEmmaActiveXControl::OnMouseRButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	if ( myEmmaInstance )
	{
		//SetCapture();  
		
		SDL_Event e;
		e.type = SDL_MOUSEBUTTONUP;

		e.button.type = SDL_MOUSEBUTTONUP;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_RIGHT;
		e.button.x = (unsigned short)GET_X_LPARAM(lParam);
		e.button.y = (unsigned short)GET_Y_LPARAM(lParam);

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }
    return S_OK;
}

LRESULT CEmmaActiveXControl::OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    if ( myEmmaInstance )
    {
		SDL_Event e;
		e.type = SDL_MOUSEMOTION;

		e.motion.type = SDL_MOUSEMOTION;
		e.motion.which = 0;
		e.motion.state = ( wParam & MK_LBUTTON ) ? SDL_PRESSED : SDL_RELEASED;
		e.motion.x = (unsigned short)GET_X_LPARAM(lParam);
		e.motion.y = (unsigned short)GET_Y_LPARAM(lParam);

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }
    return S_OK;
}
/*
LRESULT CEmmaActiveXControl::OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
    if ( myEmmaInstance )
    {
		SDL_Event e;
		e.type = (HIWORD(lParam) & KF_UP) ? SDL_KEYUP : SDL_KEYDOWN;
		OutputDebugString( (HIWORD(lParam) & KF_UP) ? "KEY UP !" : "KEY DOWN !!!!");

		e.key.type = e.type;
		e.key.which = 0;
		e.key.state = (HIWORD(lParam) & KF_UP) ? SDL_RELEASED : SDL_PRESSED;

		e.key.keysym.sym = VK_keymap[wParam];

		myEmmaInstance->processEvent( Emma::Event(&e, myEmmaInstance->getCurrentTime()) );
    }    
    return S_OK;
}
*/

LRESULT CALLBACK CEmmaActiveXControl::fnHookKeyboard(int  code,
													WPARAM  wParam,
													LPARAM  lParam) 
{
    if (code == HC_NOREMOVE) {	
        return 0;
    }
    
	Emma::IInstance* i = NULL;
	HWND hwnd = ::GetFocus();
	int32_t n = myInstances.find(hwnd);
	if ( n >= 0 )
	{
		i = myInstances[n];
	}	 
	else
	{
		//TODO for now, just get the first emma instance...
		i = myInstances[0];
	}

	assert(i);

	if ( i )
	{

		SDL_Event e;
		e.type = (HIWORD(lParam) & KF_UP) ? SDL_KEYUP : SDL_KEYDOWN;
		OutputDebugString( (HIWORD(lParam) & KF_UP) ? "KEY UP !" : "KEY DOWN !!!!");

		e.key.type = e.type;
		e.key.which = 0;
		e.key.state = (HIWORD(lParam) & KF_UP) ? SDL_RELEASED : SDL_PRESSED;

		// wParam is virtual-key code
		e.key.keysym.sym = Emma::VK_keymap[wParam];

		i->processEvent( Emma::Event(&e, i->getCurrentTime()) );

		::SetFocus(hwnd);
	}
   
    return 0;
}

STDMETHODIMP CEmmaActiveXControl::eval(BSTR evalStr, VARIANT* result)
{
	Fusion::String str("root.page.");
	str += Fusion::String(evalStr);
	myEmmaInstance->addDeferredEvent(str.getString());

	return S_OK;
}

bool
CEmmaActiveXControl::handleExternalCall(const char* func, 
									 const Fusion::Vector<const char*>& args)
{
	// we need to call the page on the page thread, so send a message to it
	Fusion::Vector<const char*>* vals = new Fusion::Vector<const char*>();
	vals->append(strdup(func));
	int32_t n = args.getNum();
	for (int32_t i = 0; i < n; ++i) {
		vals->append(strdup(args[i]));
	}

	::PostMessage(myHwnd, WM_CALL_PAGE, 0, (LPARAM) vals);

	return true;
}

LRESULT CEmmaActiveXControl::OnCallPage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
{
	Fusion::Vector<const char*>* args = (Fusion::Vector<const char*> *)(lParam);
	if (args == NULL || args->getNum() < 1) return E_FAIL;

	const char *func = (*args)[0];
	CComPtr<IDispatch> pDisp;
    HRESULT hr = myBrowser->get_Document(&pDisp);
	if (FAILED(hr)) return E_FAIL;
	CComPtr<IHTMLDocument2> pDoc;
	hr = pDisp->QueryInterface(IID_IHTMLDocument2, (LPVOID*) &pDoc);
	if (FAILED(hr)) return E_FAIL;
	CComPtr<IHTMLWindow2> pWindow;
	hr = pDoc->get_parentWindow(&pWindow);
	if (FAILED(hr)) return E_FAIL;

	// Ugh, finally got the window.
	CComBSTR code(func);  code.Append("(");
	for (uint32_t i=1; i<args->size(); i++) {
		if ( i > 1 ) code.Append(",");
		code.Append("\"");
		code.Append((*args)[i]);
		code.Append("\"");
	}
	code.Append(")");
	VARIANT vtResult;
	hr = pWindow->execScript( code, CComBSTR("javascript"), &vtResult);

	return hr;
}


STDMETHODIMP 
CEmmaActiveXControl::SetClientSite(IOleClientSite *pClientSite)
{
	HRESULT hr = S_OK;
	CComPtr<IServiceProvider> isp, isp2;
	if ( NULL == pClientSite) {
		myBrowser = NULL;
	}
	else {
		hr = pClientSite->QueryInterface(IID_IServiceProvider, reinterpret_cast<void **>(&isp));
		if (SUCCEEDED(hr)) {
			hr = isp->QueryService(SID_STopLevelBrowser, IID_IServiceProvider, reinterpret_cast<void **>(&isp2));
			if (SUCCEEDED(hr)) {
				hr = isp2->QueryService(SID_SWebBrowserApp, IID_IWebBrowser2, reinterpret_cast<void **>(&myBrowser));
			}
		}
	}
	return IOleObjectImpl<CEmmaActiveXControl>::SetClientSite(pClientSite);
}

