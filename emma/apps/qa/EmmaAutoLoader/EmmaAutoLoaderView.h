// EmmaAutoLoaderView.h : interface of the CEmmaAutoLoaderView class
//


#pragma once

#include "EmmaIWindow.h"

class CEmmaAutoLoaderView : public CListView, public Emma::IWindow
{
public:
	virtual void * getHandle() { return GetSafeHwnd(); }
	virtual unsigned int getWidth() { return myWidth; }
	virtual unsigned int getHeight() { return myHeight; }

protected: // create from serialization only
	CEmmaAutoLoaderView();
	DECLARE_DYNCREATE(CEmmaAutoLoaderView)

// Attributes
public:
	CEmmaAutoLoaderDoc* GetDocument() const;

// Operations
public:

// Overrides
	public:
virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
protected:
	virtual void OnInitialUpdate(); // called first time after construct
	virtual void OnSize(UINT nType, int cx, int cy);

// Implementation
public:
	virtual ~CEmmaAutoLoaderView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnStyleChanged(int nStyleType, LPSTYLESTRUCT lpStyleStruct);
	DECLARE_MESSAGE_MAP()

private:
	unsigned int myWidth;
	unsigned int myHeight;
	bool		mySizing;
};

#ifndef _DEBUG  // debug version in EmmaAutoLoaderView.cpp
inline CEmmaAutoLoaderDoc* CEmmaAutoLoaderView::GetDocument() const
   { return reinterpret_cast<CEmmaAutoLoaderDoc*>(m_pDocument); }
#endif

