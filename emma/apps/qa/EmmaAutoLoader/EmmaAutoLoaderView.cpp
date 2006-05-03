// EmmaAutoLoaderView.cpp : implementation of the CEmmaAutoLoaderView class
//

#include "stdafx.h"
#include "EmmaAutoLoader.h"

#include "EmmaAutoLoaderDoc.h"
#include "EmmaAutoLoaderView.h"
#include "FusionValue.h"
#include "EmmaEvent.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEmmaAutoLoaderView

IMPLEMENT_DYNCREATE(CEmmaAutoLoaderView, CListView)

BEGIN_MESSAGE_MAP(CEmmaAutoLoaderView, CListView)
	ON_WM_STYLECHANGED()
END_MESSAGE_MAP()

// CEmmaAutoLoaderView construction/destruction

CEmmaAutoLoaderView::CEmmaAutoLoaderView() :
myWidth(1082),
myHeight(425),
mySizing(false)
{
	// TODO: add construction code here

}

CEmmaAutoLoaderView::~CEmmaAutoLoaderView()
{
}

BOOL CEmmaAutoLoaderView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: Modify the Window class or styles here by modifying
	//  the CREATESTRUCT cs

	return CListView::PreCreateWindow(cs);
}

void CEmmaAutoLoaderView::OnInitialUpdate()
{
	CListView::OnInitialUpdate();

	CEmmaAutoLoaderDoc* pDoc = GetDocument();
	if ( pDoc )
	{

		RECT rc;
		GetWindowRect(&rc);
		myWidth = rc.right - rc.left;
		myHeight = rc.bottom - rc.top;

		ASSERT( NULL != pDoc->myEmmaInstance);
		// First set the window
		pDoc->myEmmaInstance->setWindow( static_cast<IWindow*>(this) );
	}
}


// CEmmaAutoLoaderView diagnostics

#ifdef _DEBUG
void CEmmaAutoLoaderView::AssertValid() const
{
	CListView::AssertValid();
}

void CEmmaAutoLoaderView::Dump(CDumpContext& dc) const
{
	CListView::Dump(dc);
}

CEmmaAutoLoaderDoc* CEmmaAutoLoaderView::GetDocument() const // non-debug version is inline
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CEmmaAutoLoaderDoc)));
	return (CEmmaAutoLoaderDoc*)m_pDocument;
}
#endif //_DEBUG


// CEmmaAutoLoaderView message handlers
void CEmmaAutoLoaderView::OnStyleChanged(int /*nStyleType*/, LPSTYLESTRUCT /*lpStyleStruct*/)
{
	//TODO: add code to react to the user changing the view style of your window
	
	Default();
}

void CEmmaAutoLoaderView::OnSize(UINT nType, int cx, int cy)
{
	myWidth = cx;
	myHeight = cy;

	CView::OnSize(nType, cx, cy);
}
