// EmmaMFCAppView.cpp : implementation of the CEmmaMFCAppView class
//

#include "stdafx.h"
#include "EmmaMFCApp.h"

#include "EmmaMFCAppDoc.h"
#include "EmmaMFCAppView.h"
#include "FusionValue.h"
#include "EmmaEvent.h"

#include "EmmaWin32KeyHelper.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEmmaMFCAppView

IMPLEMENT_DYNCREATE(CEmmaMFCAppView, CView)

BEGIN_MESSAGE_MAP(CEmmaMFCAppView, CView)
	ON_WM_SIZE()
	ON_WM_KEYDOWN()
	ON_WM_KEYUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_RBUTTONUP()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

// CEmmaMFCAppView construction/destruction

CEmmaMFCAppView::CEmmaMFCAppView() :
myWidth(0),
myHeight(0),
mySizing(false)
{
	Emma::InitKeymap();
}

CEmmaMFCAppView::~CEmmaMFCAppView()
{
}

BOOL CEmmaMFCAppView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CView::PreCreateWindow(cs);
}

void CEmmaMFCAppView::OnInitialUpdate()
{
	CView::OnInitialUpdate();

	// TODO: You may populate your ListView with items by directly accessing
	//  its list control through a call to GetListCtrl().
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);
		// First set the window
		pDoc->myEmmaInstance->setWindow( static_cast<IWindow*>(this) );
		// Next set the file name and rendering will start on Thread1
		//pDoc->myEmmaInstance->setProperty("SRC", pDoc->myFileName);
	}

	// this is inner window of the MDI child frame

	// get the parent window
}

void CEmmaMFCAppView::OnDraw(CDC* pDC)
{
	//OutputDebugString("\nDRAW\n");
}

// CEmmaMFCAppView diagnostics

#ifdef _DEBUG
void CEmmaMFCAppView::AssertValid() const
{
	CView::AssertValid();
}

void CEmmaMFCAppView::Dump(CDumpContext& dc) const
{
	CView::Dump(dc);
}

CEmmaMFCAppDoc* CEmmaMFCAppView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CEmmaMFCAppDoc)));
	return (CEmmaMFCAppDoc*)m_pDocument;
}
#endif //_DEBUG

void CEmmaMFCAppView::OnSize(UINT nType, int cx, int cy)
{
	myWidth = cx;
	myHeight = cy;

	if ( !mySizing )
	{
		_resizeEmma(nType);
	}

	CView::OnSize(nType, cx, cy);
}

void CEmmaMFCAppView::_resizeEmma(UINT nType)
{
	// Resize property sheet
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc && pDoc->myEmmaInstance )
	{
		//ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;

		switch ( nType )
		{
		case SIZE_MINIMIZED:
			e.active.type = SDL_ACTIVEEVENT;
			e.active.gain = 0;
			e.active.state = SDL_APPACTIVE;
			e.type = SDL_ACTIVEEVENT;
			break;		
		case SIZE_MAXIMIZED:
			e.active.type = SDL_ACTIVEEVENT;
			e.active.gain = 1;
			e.active.state = SDL_APPACTIVE;
			e.type = SDL_ACTIVEEVENT;
			break;		
		case SIZE_MAXHIDE:
		case SIZE_MAXSHOW:
			// just send resize for these events...
		case SIZE_RESTORED:
		default:
			e.resize.type = SDL_VIDEORESIZE;
			e.type = SDL_VIDEORESIZE;
			e.resize.w = myWidth;
			e.resize.h = myHeight;
			break;		
		}


		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}
}

void CEmmaMFCAppView::OnLButtonDown(UINT nFlags,CPoint point)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_MOUSEBUTTONDOWN;

		e.button.type = SDL_MOUSEBUTTONDOWN;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_LEFT;
		e.button.x = (unsigned short)point.x;
		e.button.y = (unsigned short)point.y;

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}
}
void CEmmaMFCAppView::OnLButtonUp(UINT nFlags,CPoint point)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_MOUSEBUTTONUP;

		e.button.type = SDL_MOUSEBUTTONUP;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_LEFT;
		e.button.x = (unsigned short)point.x;
		e.button.y = (unsigned short)point.y;

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}
}

void CEmmaMFCAppView::OnMouseMove(UINT nFlags,CPoint point)
{
	/*nFlags
	    Indicates whether various virtual keys are down. This parameter can be any combination of the following values:

        * MK_CONTROL   Set if the CTRL key is down.
        * MK_LBUTTON   Set if the left mouse button is down.
        * MK_MBUTTON   Set if the middle mouse button is down.
        * MK_RBUTTON   Set if the right mouse button is down.
        * MK_SHIFT   Set if the SHIFT key is down.
	*/

	CEmmaMFCAppDoc* pDoc = GetDocument();

	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_MOUSEMOTION;

		e.motion.type = SDL_MOUSEMOTION;
		e.motion.which = 0;
		e.motion.state = ( nFlags & MK_LBUTTON ) ? SDL_PRESSED : SDL_RELEASED;
		e.motion.x = (unsigned short)point.x;
		e.motion.y = (unsigned short)point.y;

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}

}


void CEmmaMFCAppView::OnKeyDown(UINT nChar,UINT nRepCnt,UINT nFlags)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_KEYDOWN;

		e.key.type = SDL_KEYDOWN;
		e.key.which = 0;
		e.key.state = SDL_PRESSED;

		// The translation table from a Microsoft VK keysym to a SDL keysym
		e.key.keysym.sym = Emma::VK_keymap[nChar];

		assert(e.key.keysym.sym!=SDLK_UNKNOWN);

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}

}

void CEmmaMFCAppView::OnKeyUp(UINT nChar,UINT nRepCnt,UINT nFlags)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_KEYUP;

		e.key.type = SDL_KEYUP;
		e.key.which = 0;
		e.key.state = SDL_RELEASED;

		// The translation table from a Microsoft VK keysym to a SDL keysym
		e.key.keysym.sym = Emma::VK_keymap[nChar];

		assert(e.key.keysym.sym!=SDLK_UNKNOWN);

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}

}

void CEmmaMFCAppView::OnRButtonDown(UINT nFlags,CPoint point)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_MOUSEBUTTONDOWN;

		e.button.type = SDL_MOUSEBUTTONDOWN;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_RIGHT;
		e.button.x = (unsigned short)point.x;
		e.button.y = (unsigned short)point.y;

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}
}

void CEmmaMFCAppView::OnRButtonUp(UINT nFlags,CPoint point)
{
	CEmmaMFCAppDoc* pDoc = GetDocument();
	if ( pDoc )
	{
		ASSERT( NULL != pDoc->myEmmaInstance);

		SDL_Event e;
		e.type = SDL_MOUSEBUTTONUP;

		e.button.type = SDL_MOUSEBUTTONUP;
		e.button.which = 0;
		e.button.button = SDL_BUTTON_RIGHT;
		e.button.x = (unsigned short)point.x;
		e.button.y = (unsigned short)point.y;

		pDoc->myEmmaInstance->processEvent( Emma::Event(&e, pDoc->myEmmaInstance->getCurrentTime()) );
	}

}

