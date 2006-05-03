// EmmaActiveXControl.h : Declaration of the CEmmaActiveXControl
#pragma once
#include "resource.h"       // main symbols
#include <atlbase.h>
#include <atlctl.h>

#include "Emma.h"
#include "EmmaIBaseApp.h"
#include "EmmaIInstance.h"
#include "EmmaIWindow.h"
#include "FusionString.h"
#include "FusionValue.h"
#include "FusionOrderedArray.h"



// IEmmaActiveXControl
[
	object,
	uuid(06546A55-62EE-4D63-BBF2-139784AD57AA),
	dual,
	helpstring("IEmmaActiveXControl Interface"),
	pointer_default(unique)
]
__interface IEmmaActiveXControl : public IDispatch
{
	[propput, bindable, requestedit, id(DISPID_DRAWSTYLE)]HRESULT DrawStyle([in]long style);
	[propget, bindable, requestedit, id(DISPID_DRAWSTYLE)]HRESULT DrawStyle([out, retval]long* pstyle);
	[propput, bindable, requestedit, id(DISPID_DRAWWIDTH)]HRESULT DrawWidth([in]long width);
	[propget, bindable, requestedit, id(DISPID_DRAWWIDTH)]HRESULT DrawWidth([out, retval]long* pwidth);
	[propput, bindable, requestedit, id(DISPID_ENABLED)]  HRESULT Enabled([in]VARIANT_BOOL vbool);
	[propget, bindable, requestedit, id(DISPID_ENABLED)]  HRESULT Enabled([out,retval]VARIANT_BOOL* pbool);
	[propget, bindable, requestedit, id(DISPID_HWND)]     HRESULT HWND([out, retval]long* pHWND);
	[propput, bindable, requestedit, id(DISPID_CAPTION)]  HRESULT Caption([in]BSTR strCaption);
	[propget, bindable, requestedit, id(DISPID_CAPTION)]  HRESULT Caption([out,retval]BSTR* pstrCaption);
	[propput, bindable, requestedit, id(DISPID_READYSTATE)]HRESULT ReadyState([in]long state);
	[propget, bindable, requestedit, id(DISPID_READYSTATE)]HRESULT ReadyState([out, retval]long* pstate);
	[propget, bindable, requestedit, id(1)]				  HRESULT SRC([out, retval] BSTR* pVal);
	[propput, bindable, requestedit, id(1)]				  HRESULT SRC([in] BSTR newVal);
	[id(2), helpstring("method eval")] HRESULT eval([in] BSTR evalStr, [out,retval] VARIANT* result);
};


// _IEmmaActiveXControlEvents
[
	uuid("3C5F32B7-1DE3-4985-B573-52436711C04D"),
	dispinterface,
	helpstring("_IEmmaActiveXControlEvents Interface")
]
__interface _IEmmaActiveXControlEvents
{
};

// CEmmaActiveXControl
[
	coclass,
	threading("apartment"),
	aggregatable("never"),
	vi_progid("Emma.EmmaActiveXControl"),
	progid("Emma.EmmaActiveXControl.1"),
	version(1.0),
	uuid("00A58EDC-19C9-452C-A69E-039090CB1B86"),
	helpstring("EmmaActiveXControl Class"),
	event_source("com"),
	support_error_info(IEmmaActiveXControl),
	registration_script("control.rgs")
]
class ATL_NO_VTABLE CEmmaActiveXControl : 
	public CStockPropImpl<CEmmaActiveXControl, IEmmaActiveXControl>,
	public IPersistStreamInitImpl<CEmmaActiveXControl>,
	public IOleControlImpl<CEmmaActiveXControl>,
	public IOleObjectImpl<CEmmaActiveXControl>,
	public IOleInPlaceActiveObjectImpl<CEmmaActiveXControl>,
	public IViewObjectExImpl<CEmmaActiveXControl>,
	public IOleInPlaceObjectWindowlessImpl<CEmmaActiveXControl>,
	public IPersistStorageImpl<CEmmaActiveXControl>,
	public ISpecifyPropertyPagesImpl<CEmmaActiveXControl>,
	public IQuickActivateImpl<CEmmaActiveXControl>,
	public IDataObjectImpl<CEmmaActiveXControl>,
	public CComControl<CEmmaActiveXControl>,
	public IObjectSafetyImpl<CEmmaActiveXControl,INTERFACESAFE_FOR_UNTRUSTED_CALLER|INTERFACESAFE_FOR_UNTRUSTED_DATA >,
	public IPersistPropertyBagImpl<CEmmaActiveXControl>,
	//public Emma::IContainer,
	public Emma::IWindow,
	public Emma::ExternalCallHandler
{
public:

	static LRESULT CALLBACK fnHookKeyboard(int  code, WPARAM  wParam, LPARAM  lParam);

	void openStream(char * url, void *p)
	{
	}

	void writeCallback(BYTE* pBytes, DWORD dwSize)
	{
		// call 		void		AppHttp::writeCallback(void* buf, size_t size);
	}

	//IWindow
	virtual void * getHandle()
	{
		return myHwnd;
	}
	virtual unsigned int getWidth()
	{
		return myWidth;
	}
	virtual unsigned int getHeight()
	{
		return myHeight;
	}


	CEmmaActiveXControl();
	//virtual ~CEmmaActiveXControl();

	DECLARE_OLEMISC_STATUS(OLEMISC_RECOMPOSEONRESIZE | 
	OLEMISC_CANTLINKINSIDE | 
		OLEMISC_INSIDEOUT | 
		OLEMISC_ACTIVATEWHENVISIBLE | 
		OLEMISC_SETCLIENTSITEFIRST
		)


	BEGIN_PROP_MAP(CEmmaActiveXControl)
		PROP_DATA_ENTRY("_cx", m_sizeExtent.cx, VT_UI4)
		PROP_DATA_ENTRY("_cy", m_sizeExtent.cy, VT_UI4)
		PROP_ENTRY("Caption", DISPID_CAPTION, CLSID_NULL)
		PROP_ENTRY("DrawStyle", DISPID_DRAWSTYLE, CLSID_NULL)
		PROP_ENTRY("DrawWidth", DISPID_DRAWWIDTH, CLSID_NULL)
		PROP_ENTRY("Enabled", DISPID_ENABLED, CLSID_NULL)
		PROP_ENTRY("ReadyState", DISPID_READYSTATE, CLSID_NULL)
		PROP_ENTRY("SRC", 1, CLSID_NULL)
		// Example entries
		// PROP_ENTRY("Property Description", dispid, clsid)
		// PROP_PAGE(CLSID_StockColorPage)
	END_PROP_MAP()

	// mark emmaactivex as safe for a web page
	BEGIN_CATEGORY_MAP(CEmmaActiveXControl)
		IMPLEMENTED_CATEGORY( CATID_SafeForScripting )
		IMPLEMENTED_CATEGORY( CATID_SafeForInitializing )
	END_CATEGORY_MAP()

#define WM_CALL_GETURL  WM_USER
#define WM_CALL_PAGE	WM_USER+1

	BEGIN_MSG_MAP(CEmmaActiveXControl)
		CHAIN_MSG_MAP(CComControl<CEmmaActiveXControl>)
		DEFAULT_REFLECTION_HANDLER()
		MESSAGE_HANDLER(WM_SETCURSOR, OnSetCursor)
		//MESSAGE_HANDLER(WM_KEYDOWN, OnKeyDown)
		MESSAGE_HANDLER(WM_SIZE, OnSize)
		//MESSAGE_HANDLER(WM_SETFOCUS, OnSetFocus)
		//MESSAGE_HANDLER(WM_SYSKEYDOWN, OnSysKeyDown)
		//MESSAGE_HANDLER(WM_CHAR, OnChar)
		//MESSAGE_HANDLER(WM_KEYUP, OnKeyUp)
		//MESSAGE_HANDLER(WM_SYSKEYUP, OnSysKeyUp)
		//MESSAGE_HANDLER(WM_MOUSEACTIVATE, OnMouseActivate)
		//MESSAGE_HANDLER(WM_ACTIVATE, OnActivate)
		MESSAGE_HANDLER(WM_LBUTTONDOWN, OnMouseLButtonDown)
		MESSAGE_HANDLER(WM_LBUTTONUP, OnMouseLButtonUp)
		MESSAGE_HANDLER(WM_RBUTTONDOWN, OnMouseRButtonDown)
		MESSAGE_HANDLER(WM_RBUTTONUP, OnMouseRButtonUp)
		MESSAGE_HANDLER(WM_MOUSEMOVE, OnMouseMove)
		MESSAGE_HANDLER(WM_CALL_PAGE, OnCallPage)
	END_MSG_MAP()

	// Handler prototypes:
	//  LRESULT MessageHandler(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	//  LRESULT CommandHandler(WORD wNotifyCode, WORD wID, HWND hWndCtl, BOOL& bHandled);
	//  LRESULT NotifyHandler(int idCtrl, LPNMHDR pnmh, BOOL& bHandled);

	__event __interface _IEmmaActiveXControlEvents;
	
	// IViewObjectEx
	DECLARE_VIEW_STATUS(VIEWSTATUS_SOLIDBKGND | VIEWSTATUS_OPAQUE)

	// IEmmaActiveXControl
public:
	HRESULT OnDraw(ATL_DRAWINFO& di);

	void OnCaptionChanged()
	{
		ATLTRACE(_T("OnCaptionChanged\n"));
	}

	LONG m_nDrawStyle;
	void OnDrawStyleChanged()
	{
		ATLTRACE(_T("OnDrawStyleChanged\n"));
	}
	LONG m_nDrawWidth;
	void OnDrawWidthChanged()
	{
		ATLTRACE(_T("OnDrawWidthChanged\n"));
	}
	BOOL m_bEnabled;
	void OnEnabledChanged()
	{
		ATLTRACE(_T("OnEnabledChanged\n"));
	}
	LONG m_nReadyState;
	void OnReadyStateChanged()
	{
		ATLTRACE(_T("OnReadyStateChanged\n"));
	}

	DECLARE_PROTECT_FINAL_CONSTRUCT()

	HRESULT FinalConstruct();

	void FinalRelease();

	// Called when cursor enters emma's client window
	LRESULT OnSetCursor(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled)
	{
		// if we process this, then the container cannot set a cursor for Emma
		return 0; 
	}

	// overridden from ExternalCallHandler
	virtual bool		handleExternalCall(const char* func, 
										   const Fusion::Vector<const char*>& args);

private:

	void				_initializeEmma();
	void				_resolveSRC();

	bool				mybEmmaInitialized;
	Emma::IBaseApp*		myEmmaBaseApp;
	Emma::IInstance*	myEmmaInstance;

	HWND				myHwnd;

	unsigned int		myWidth;
	unsigned int		myHeight;

	BSTR				mySRC;
	BSTR				myResolvedSRC;

	HHOOK               hKeyboardHook;

	static Fusion::OrderedArray<HWND, Emma::IInstance*>	myInstances;

	CComPtr<IWebBrowser2>	myBrowser;

	STDMETHOD(SetClientSite)(IOleClientSite *pClientSite);

public:
	STDMETHOD(get_SRC)(BSTR* pVal);
	STDMETHOD(put_SRC)(BSTR newVal);

	LRESULT OnSize(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseLButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseLButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseRButtonDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseRButtonUp(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnMouseMove(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	//LRESULT OnKeyDown(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	LRESULT OnCallPage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bHandled);
	STDMETHOD(eval)(BSTR evalStr, VARIANT* result);
};

