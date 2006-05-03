// ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHILDFRM_H__E9DD8F45_C0CF_4CB4_A9FF_DF995D842E3C__INCLUDED_)
#define AFX_CHILDFRM_H__E9DD8F45_C0CF_4CB4_A9FF_DF995D842E3C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CChildFrame : public CMDIChildWnd
{
	DECLARE_DYNCREATE(CChildFrame)
public:
	CChildFrame();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChildFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CChildFrame)
	afx_msg void OnDropFiles(HDROP hDropInfo);
	virtual LRESULT WindowProc(
								UINT message,
								WPARAM wParam,
								LPARAM lParam 
									);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	//CString		ExpandShortcut(CString& csFilename) const;
	//BOOL		ValidatePathname(const CString& csPathname, UINT& iPathType) const;

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHILDFRM_H__E9DD8F45_C0CF_4CB4_A9FF_DF995D842E3C__INCLUDED_)
