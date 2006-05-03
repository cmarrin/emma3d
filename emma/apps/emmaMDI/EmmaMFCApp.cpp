// EmmaMFCApp.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "EmmaMFCApp.h"
#include "MainFrm.h"

#include "ChildFrm.h"
#include "EmmaMFCAppDoc.h"
#include "EmmaMFCAppView.h"

#include "FusionBasic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEmmaMFCAppApp

BEGIN_MESSAGE_MAP(CEmmaMFCAppApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
	ON_COMMAND(ID_FILE_OPENURL, OnURLOpen)
END_MESSAGE_MAP()


// CEmmaMFCAppApp construction

CEmmaMFCAppApp::CEmmaMFCAppApp() :
myEmmaBaseApp(NULL)
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
}

CEmmaMFCAppApp::~CEmmaMFCAppApp()
{
}

// The one and only CEmmaMFCAppApp object

CEmmaMFCAppApp theApp;
// This identifier was generated to be statistically unique for your app
// You may change it if you prefer to choose a specific identifier

// {888ABDCC-7351-4DF6-A7FD-E5EC17D9775B}
static const CLSID clsid =
{ 0x888ABDCC, 0x7351, 0x4DF6, { 0xA7, 0xFD, 0xE5, 0xEC, 0x17, 0xD9, 0x77, 0x5B } };
const GUID CDECL BASED_CODE _tlid =
{ 0x511B5093, 0x1203, 0x46F0, { 0x91, 0x17, 0xDF, 0xF1, 0x10, 0x98, 0xC7, 0xC9 } };
const WORD _wVerMajor = 1;
const WORD _wVerMinor = 0;


// CEmmaMFCAppApp initialization

BOOL CEmmaMFCAppApp::InitInstance()
{
	// InitCommonControls() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	InitCommonControls();

	CWinApp::InitInstance();

	//myEmmaBaseApp = Emma::IBaseApp::createBaseApp();
	myEmmaBaseApp = Emma::IBaseApp::createBaseApp("");

	ASSERT( NULL != myEmmaBaseApp );

	if ( NULL == myEmmaBaseApp )
	{
		MessageBox(NULL,"Error","Could not create Emma App",MB_OK);
		return FALSE;
	}

	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
	AfxEnableControlContainer();
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	SetRegistryKey(_T("Local AppWizard-Generated Applications"));
	LoadStdProfileSettings(16);  // Load standard INI file options (including MRU)
	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_EmmaMFCAppTYPE,
		RUNTIME_CLASS(CEmmaMFCAppDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CEmmaMFCAppView ));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);
	// Connect the COleTemplateServer to the document template
	//  The COleTemplateServer creates new documents on behalf
	//  of requesting OLE containers by using information
	//  specified in the document template
	m_server.ConnectTemplate(clsid, pDocTemplate, FALSE);
	// Register all OLE server factories as running.  This enables the
	//  OLE libraries to create objects from other applications
	COleTemplateServer::RegisterAll();
	// Note: MDI applications register all server objects without regard
	//  to the /Embedding or /Automation on the command line
	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;


	// call DragAcceptFiles only if there's a suffix
	//  In an MDI app, this should occur immediately after setting m_pMainWnd
	// Parse command line for standard shell commands, DDE, file open

	// These open a blank window, don't do it
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// App was launched with /Embedding or /Automation switch.
	// Run app as automation server.
	if (cmdInfo.m_bRunEmbedded || cmdInfo.m_bRunAutomated)
	{
		// Don't show the main window
		return TRUE;
	}
	// App was launched with /Unregserver or /Unregister switch.  Unregister
	// typelibrary.  Other unregistration occurs in ProcessShellCommand().
	else if (cmdInfo.m_nShellCommand == CCommandLineInfo::AppUnregister)
	{
		m_server.UpdateRegistry(OAT_DISPATCH_OBJECT, NULL, NULL, FALSE);
		AfxOleUnregisterTypeLib(_tlid, _wVerMajor, _wVerMinor);
	}
	// App was launched standalone or with other switches (e.g. /Register
	// or /Regserver).  Update registry entries, including typelibrary.
	else
	{
		m_server.UpdateRegistry(OAT_DISPATCH_OBJECT);
		COleObjectFactory::UpdateRegistryAll();
		AfxOleRegisterTypeLib(AfxGetInstanceHandle(), _tlid);
	}
	// Dispatch commands specified on the command line.  Will return FALSE if
	// app was launched with /RegServer, /Register, /Unregserver or /Unregister.

	if ( cmdInfo.m_nShellCommand != CCommandLineInfo::FileNew )
	{
		if (!ProcessShellCommand(cmdInfo))
			return FALSE;
	}

	// The main window has been initialized, so show and update it
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();
	return TRUE;
}

int CEmmaMFCAppApp::ExitInstance() 
{
	myEmmaBaseApp->destroyBaseApp();
	myEmmaBaseApp = NULL;

	return CWinApp::ExitInstance();
}

// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	// Dialog Data
	enum { IDD = IDD_ABOUTBOX };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	// Implementation
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
END_MESSAGE_MAP()

// App command to run the dialog
void CEmmaMFCAppApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}


// CEmmaMFCAppApp message handlers


void CEmmaMFCAppApp::OnURLOpen()
{
	// prompt the user (with all document templates)
	CString newName;

	COpenURLDialog d(IDD_DIALOG1);
	
	// Create and show the dialog box
	INT_PTR nRet = -1;
	nRet = d.DoModal();

	// Handle the return value from DoModal
	switch ( nRet )
	{
		case IDOK:
			AfxGetApp()->OpenDocumentFile(d.myURL);
			break;
	}

	/*
	if (!DoPromptFileName(newName, AFX_IDS_OPENFILE,
	  OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, TRUE, NULL))
		return; // open cancelled
	*/
}


void COpenURLDialog::OnOK()
{
	GetDlgItemText(IDC_EDIT1,myURL);
	CDialog::OnOK(); // This will close the dialog and DoModal will return.
}