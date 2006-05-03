// EmmaMFCAppView.h : interface of the CEmmaMFCAppView class
//


#pragma once

#include "EmmaIWindow.h"

class CEmmaMFCAppView : public CView, public Emma::IWindow
{
public:
	virtual void * getHandle() { return GetSafeHwnd(); }
	virtual unsigned int getWidth() { return myWidth; }
	virtual unsigned int getHeight() { return myHeight; }

protected: // create from serialization only
	CEmmaMFCAppView();
	DECLARE_DYNCREATE(CEmmaMFCAppView)

// Attributes
public:
	CEmmaMFCAppDoc* GetDocument() const;

// Operations
public:
	void enterSizing()
	{
		mySizing = true;
	}
	void exitSizing()
	{
		mySizing = false;
		_resizeEmma(0);
	}

// Overrides
	public:
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // called first time after construct
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual void OnSize(UINT nType, int cx, int cy);
	virtual void OnLButtonDown(UINT nFlags,CPoint point);
	virtual void OnLButtonUp(UINT nFlags,CPoint point);
	virtual void OnRButtonDown(UINT nFlags,CPoint point);
	virtual void OnRButtonUp(UINT nFlags,CPoint point);
	virtual void OnMouseMove(UINT nFlags,CPoint point);
	virtual void OnKeyDown(UINT nChar,UINT nRepCnt,UINT nFlags);
	virtual void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);

	
// Implementation
public:
	virtual ~CEmmaMFCAppView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//afx_msg void OnStyleChanged(int nStyleType, LPSTYLESTRUCT lpStyleStruct);
	DECLARE_MESSAGE_MAP()

private:
	
	void	_resizeEmma(UINT nType);

	unsigned int myWidth;
	unsigned int myHeight;
	bool		mySizing;
};

#ifndef _DEBUG  // debug version in EmmaMFCAppView.cpp
inline CEmmaMFCAppDoc* CEmmaMFCAppView::GetDocument() const
   { return reinterpret_cast<CEmmaMFCAppDoc*>(m_pDocument); }
#endif

