// EmmaMFCApp.h : main header file for the EmmaMFCApp application
//
#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

#include "Emma.h"
#include "EmmaIBaseApp.h"
#include "Fusion.h"
#include "FusionString.h"


// CEmmaMFCAppApp:
// See EmmaMFCApp.cpp for the implementation of this class
//

class CEmmaMFCAppApp : public CWinApp
{
public:
	CEmmaMFCAppApp();
	virtual ~CEmmaMFCAppApp();

	Emma::IBaseApp*		myEmmaBaseApp;


	// Overrides
public:
	virtual BOOL	InitInstance();
	virtual int		ExitInstance();

	void CEmmaMFCAppApp::OnURLOpen();

	// Implementation
	COleTemplateServer m_server;
		// Server object for document creation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CEmmaMFCAppApp theApp;


class COpenURLDialog : public CDialog
{
public:
	//COpenURLDialog(UINT n) : CDialog(n,NULL)
	//{
	//);
	explicit COpenURLDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL) : CDialog(nIDTemplate,pParentWnd)
	{
	}

	virtual void OnOK();

	CString myURL;
};
