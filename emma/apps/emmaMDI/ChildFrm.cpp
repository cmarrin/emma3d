// ChildFrm.cpp : implementation of the CChildFrame class
//

#include "stdafx.h"
#include "EmmaMFCApp.h"
#include "EmmaMFCAppDoc.h"
#include "EmmaMFCAppView.h"

#include "ChildFrm.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <afxdisp.h>	// OLE stuff
#include <shlwapi.h>	// Shell functions (PathFindExtension() in this case)
#include <afxpriv.h>	// ANSI to/from Unicode conversion macros

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CChildFrame

IMPLEMENT_DYNCREATE(CChildFrame, CMDIChildWnd)

BEGIN_MESSAGE_MAP(CChildFrame, CMDIChildWnd)
	//{{AFX_MSG_MAP(CChildFrame)
	ON_WM_DROPFILES()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CChildFrame construction/destruction

CChildFrame::CChildFrame()
{
	// TODO: add member initialization code here
	
}

CChildFrame::~CChildFrame()
{
}

BOOL CChildFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	if( !CMDIChildWnd::PreCreateWindow(cs) )
		return FALSE;

	return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CChildFrame diagnostics

#ifdef _DEBUG
void CChildFrame::AssertValid() const
{
	CMDIChildWnd::AssertValid();
}

void CChildFrame::Dump(CDumpContext& dc) const
{
	CMDIChildWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CChildFrame message handlers

void CChildFrame::OnDropFiles(HDROP dropInfo) 
{
}


LRESULT CChildFrame::WindowProc(
   UINT message,
   WPARAM wParam,
   LPARAM lParam 
)
{
	switch (message)
	{
		case WM_ENTERSIZEMOVE:
			{
				CWnd* w =GetWindow(GW_CHILD);
				assert(w);
				CEmmaMFCAppView* e = dynamic_cast<CEmmaMFCAppView*>(w);
				assert(e);
				e->enterSizing();
			}
			break;

		case WM_EXITSIZEMOVE:
			// send new resize message to Emma
			{
				CWnd* w =GetWindow(GW_CHILD);
				assert(w);
				CEmmaMFCAppView* e = dynamic_cast<CEmmaMFCAppView*>(w);
				assert(e);
				e->exitSizing();
			}
			break;
	}
	return CWnd::WindowProc(message,wParam,lParam);
}

