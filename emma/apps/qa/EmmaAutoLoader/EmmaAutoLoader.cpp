// EmmaAutoLoader.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "EmmaAutoLoader.h"
#include "MainFrm.h"

//commented out to discard gdiplus.dll 
#include "atlimage.h"

#include "ChildFrm.h"
#include "EmmaAutoLoaderDoc.h"
#include "EmmaAutoLoaderView.h"

#include "FusionBasic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#define TEST_PATH "..\\..\\content\\tests"
#define TEST_PATH_OTHER "..\\..\\..\\content\\tests"

#define DEMOS_PATH "..\\..\\content\\demos"
#define DEMOS_PATH_OTHER "..\\..\\..\\content\\demos"

#define LOG_FILE "emma_qa.log"

// CEmmaAutoLoaderApp

BEGIN_MESSAGE_MAP(CEmmaAutoLoaderApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()


// CEmmaAutoLoaderApp construction

CEmmaAutoLoaderApp::CEmmaAutoLoaderApp():
myEmmaBaseApp(NULL),
myTimerTick(0),
myLastOpenedDocument(NULL)
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance
	myCommandLineInfo.mybVisualReference = false;
	myCommandLineInfo.mybVisualCheck	 = false;
	myCommandLineInfo.mybAppendToLog	 = false;
	myCommandLineInfo.mybTestMulti		 = false;
	myCommandLineInfo.myTimeout			 = 0;
}


// The one and only CEmmaAutoLoaderApp object

CEmmaAutoLoaderApp theApp;

void CEmmaAutoLoaderApp::log(Fusion::LogLevelType level, const char* moduleId, const char* string)
{
	if ( Fusion::L_ERROR == level )
	{
		// some error happened ! log it
		OutputDebugString("\n\n\nAN ERROR OCCURRED !!!\n\n\n"); // Module:%s : \"%s\"\n\n\n", moduleId, string);

		Fusion::String error( string );

		myLogFile.WriteString("\nError!\n");
		myLogFile.WriteString(error.getString());
		myLogFile.WriteString("\n\n");
		myLogFile.Flush();

	}
}



#define TIMEOUTVALUE 8000

// CEmmaAutoLoaderApp initialization
VOID CALLBACK AutoLoaderTimerFunc(HWND hwnd,UINT uMsg,UINT_PTR idEvent,DWORD dwTime)
{
	theApp.onTimerTick();
}

UINT_PTR gTimerId = 0;

void CEmmaAutoLoaderApp::onTimerTick()
{
	// reset timer each time
	KillTimer(NULL,gTimerId);

	if ( myCommandLineInfo.mybVisualReference && myLastOpenedDocument )
	{
		// save a screenshot to disk as visual reference
		ASSERT( NULL != myLastOpenedDocument->myEmmaInstance);
		CString f = myFiles[ myTimerTick-1 ];
		f+=".ref.jpg";
		LPSTR p = f.GetBuffer();
		myLastOpenedDocument->myEmmaInstance->saveScreenshotToFile( Fusion::String(p));
		
	}
	else if ( myCommandLineInfo.mybVisualCheck && myLastOpenedDocument )
	{
		// save a screenshot, compare with the previously saved copy
		ASSERT( NULL != myLastOpenedDocument->myEmmaInstance);
		CString f = myFiles[ myTimerTick-1 ];
		f+=".test.jpg";
		LPSTR p = f.GetBuffer();
		myLastOpenedDocument->myEmmaInstance->saveScreenshotToFile( Fusion::String(p));
		_compareTestImages(myFiles[ myTimerTick-1 ]+".ref.jpg", myFiles[ myTimerTick-1 ]+".test.jpg");
	}

	CloseAllDocuments(false);

	if ( (INT_PTR) myTimerTick >= myFiles.GetCount() &&
		(INT_PTR) myTimerTick <= 2 * myFiles.GetCount()-1 )
	{
		if ( !myCommandLineInfo.mybTestMulti )
		{
			// if no multi instance testing, clean up and terminate

			// tested single and double instances
			OutputDebugString("\n\n\nSUCCESSFULLY LOADED ALL TEST CASES !!!\n\n\n");
			myLogFile.WriteString("\n\nSUCCESSFULLY LOADED ALL TEST CASES !!!\n");
			myLogFile.Flush();
			myLogFile.Close();

			// reset this
			if ( myCommandLineInfo.mybVisualReference || myCommandLineInfo.mybVisualCheck )
			{
				Fusion::Basic::setenv("$EMMA_FREEZE_TIME", "false");
			}

			KillTimer(NULL,gTimerId);

			PostQuitMessage(0);
			return;
		}
		else
		{
			// prevent screenshots now, since we are doing multi-instance testing
			myLastOpenedDocument = NULL;

			// double instance
			char szTemp[512];
			sprintf(szTemp,"%d and %d : %s and %s\n", 
						myTimerTick - myFiles.GetCount(), 
						myTimerTick - myFiles.GetCount()+1, 
						myFiles[ myTimerTick - myFiles.GetCount() ],
						myFiles[ myTimerTick - myFiles.GetCount()+1 ]
						);
			myLogFile.WriteString(szTemp);
			myLogFile.Flush();
			OpenDocumentFile(myFiles[ myTimerTick++ - myFiles.GetCount() ] );
			OpenDocumentFile(myFiles[ myTimerTick++ - myFiles.GetCount() ] );
		}
	}
	else if ( (INT_PTR) myTimerTick < myFiles.GetCount() )
	{
		char szTemp[512];
		// single instance
		sprintf(szTemp,"%d : %s\n", myTimerTick, myFiles[ myTimerTick ]);
		myLogFile.WriteString(szTemp);
		myLogFile.Flush();

		myLastOpenedDocument = (CEmmaAutoLoaderDoc *)OpenDocumentFile(myFiles[ myTimerTick++ ] );

	}
	else
	{
		// everything is done, exit
		OutputDebugString("\n\n\nSUCCESSFULLY LOADED ALL TEST CASES !!!\n\n\n");
		myLogFile.WriteString("\n\nSUCCESSFULLY LOADED ALL TEST CASES !!!\n");
		myLogFile.Flush();
		myLogFile.Close();

		// reset this
		if ( myCommandLineInfo.mybVisualReference || myCommandLineInfo.mybVisualCheck )
		{
			Fusion::Basic::setenv("$EMMA_FREEZE_TIME", "false");
		}

		KillTimer(NULL,gTimerId);

		PostQuitMessage(0);
		return;
	}
		
	myLogFile.Flush();

	gTimerId = SetTimer(NULL,5555,myCommandLineInfo.myTimeout,AutoLoaderTimerFunc);
}

void CEmmaAutoLoaderApp::_compareTestImages(CString n1, CString n2)
{
	char szBuf[1024];
	// compare
	CImage i1;
	i1.Load(n1);
	CImage i2;
	i2.Load(n2);

	assert(i1.IsDIBSection( ));
	assert(i2.IsDIBSection( ));

	unsigned char* b1 = (unsigned char*)i1.GetBits();
	unsigned char* b2 = (unsigned char*)i2.GetBits();

	int w = i1.GetWidth();
	int h = i1.GetHeight();
	int bytespp = i1.GetBPP()/8;
	int pitch = i1.GetPitch();
	assert(pitch<0);
	if ( pitch < 0 )
	{ 
		b1 += pitch;
		b2 += pitch;
	}

	assert( h == i2.GetHeight() );
	assert( w == i2.GetWidth() );

	for ( int j=0; j<h-1; j++ )
	{
		// compare row by row
		if ( 0 != memcmp(b1,b2,w*bytespp) )
		{
			sprintf(szBuf,"\n\nERROR!! Current Image %s different than the Reference Image %s !!\n\n\n", n2, n1);
			// images different, complain, return
			OutputDebugString(szBuf);
			myLogFile.WriteString(szBuf);
			myLogFile.Flush();
			return;
		}
		b1 += pitch;
		b2 += pitch;
	}

	i1.Destroy();
	i2.Destroy();
}

BOOL CEmmaAutoLoaderApp::InitInstance()
{
	// InitCommonControls() is required on Windows XP if an application
	// manifest specifies use of ComCtl32.dll version 6 or later to enable
	// visual styles.  Otherwise, any window creation will fail.
	InitCommonControls();

	CWinApp::InitInstance();

	//myEmmaBaseApp = Emma::IBaseApp::createBaseApp();
	myEmmaBaseApp = Emma::IBaseApp::createBaseApp("");

	ASSERT( NULL != myEmmaBaseApp );

	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}
	//AfxEnableControlContainer();
	// Standard initialization
	// If you are not using these features and wish to reduce the size
	// of your final executable, you should remove from the following
	// the specific initialization routines you do not need
	// Change the registry key under which our settings are stored
	// TODO: You should modify this string to be something appropriate
	// such as the name of your company or organization
	//SetRegistryKey(_T("Local AppWizard-Generated Applications"));
	//LoadStdProfileSettings(10);  // Load standard INI file options (including MRU)
	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views
	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(IDR_EmmaAutoLoaderTYPE,
		RUNTIME_CLASS(CEmmaAutoLoaderDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CEmmaAutoLoaderView));
	if (!pDocTemplate)
		return FALSE;
	AddDocTemplate(pDocTemplate);
	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame || !pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;
	// call DragAcceptFiles only if there's a suffix
	//  In an MDI app, this should occur immediately after setting m_pMainWnd
	// Parse command line for standard shell commands, DDE, file open
	//CCommandLineInfo cmdInfo;
	ParseCommandLine(myCommandLineInfo);
	// Dispatch commands specified on the command line.  Will return FALSE if
	// app was launched with /RegServer, /Register, /Unregserver or /Unregister.
	if ( myCommandLineInfo.m_nShellCommand != CCommandLineInfo::FileNew && myCommandLineInfo.m_strFileName.IsEmpty() )
	{
		if (!ProcessShellCommand(myCommandLineInfo))
			return FALSE;
	}

	// The main window has been initialized, so show and update it
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	if ( !myCommandLineInfo.m_strFileName.IsEmpty() )
	{
		_initializeFileList( myCommandLineInfo.m_strFileName );
	}
	else
	{

		_initializeFileList(TEST_PATH);

		if ( 0 == myFiles.GetCount() )
		{
			_initializeFileList(TEST_PATH_OTHER);
		}

		INT_PTR num = myFiles.GetCount();

		_initializeFileList(DEMOS_PATH);

		if ( num == myFiles.GetCount() )
		{
			_initializeFileList(DEMOS_PATH_OTHER);
		}

	}

	if ( myCommandLineInfo.mybVisualReference || myCommandLineInfo.mybVisualCheck )
	{
		// tell Emma to freeze time so visual testing can be done
		Fusion::Basic::setenv("$EMMA_FREEZE_TIME", "true");
	}
	else
	{
		Fusion::Basic::setenv("$EMMA_FREEZE_TIME", "false");
	}

	/*if ( myCommandLineInfo.mybVisualReference )
	{
		// make it 10 seconds if we will be doing visual ref (unless manually set)
		if (myCommandLineInfo.myTimeout <= 0) {
			myCommandLineInfo.myTimeout = 10000;
		}
	}
	else if ( myCommandLineInfo.mybVisualCheck )
	{
		// make it 12 seconds if we will be doing visual testing (unless manually set)
		if (myCommandLineInfo.myTimeout <= 0) {
			myCommandLineInfo.myTimeout = 14000;
		}
	}*/
	
	if (myCommandLineInfo.myTimeout <= 10) {
		myCommandLineInfo.myTimeout = 8000;
	}

	if ( myFiles.GetCount() > 0 )
	{
		//Set up a timer to call us back to back
		// CFM: make the first timeout really short to we start right away
		gTimerId = SetTimer(NULL,5555,100,AutoLoaderTimerFunc);
	}
	else
	{
		return FALSE;
	}

	// open the log file
	if ( myCommandLineInfo.mybAppendToLog )
	{
		myLogFile.Open(LOG_FILE,CFile::modeWrite | CFile::shareDenyWrite| CFile::modeCreate | CFile::modeNoTruncate );
		myLogFile.SeekToEnd();

	}
	else
	{
		myLogFile.Open(LOG_FILE,CFile::modeWrite | CFile::shareDenyWrite | CFile::modeCreate);
	}

	myLogFile.WriteString("Emma Auto Loader\n");
	char szTemp[128];
	sprintf(szTemp,"%d files detected...loading\n\n",myFiles.GetCount());
	myLogFile.WriteString(szTemp);
	if ( myCommandLineInfo.mybVisualReference )
	{
		myLogFile.WriteString("and saving visual reference images (time frozen)...\n\n");
	}
	else if ( myCommandLineInfo.mybVisualCheck )
	{
		myLogFile.WriteString("and comparing this run with the visual reference images (time frozen)...\n\n");
	}
	myLogFile.Flush();

	return TRUE;
}

void CEmmaAutoLoaderApp::_addFile(CFileFind& finder)
{
	// if it's a lua file, add it to our list of files
	CString f = finder.GetFilePath();
	if ( f.Right(4) == ".lua" || f.Right(4) == ".ema" || f.Right(4) == ".luc" || f.Right(4) == ".xma")
	{

		CString fname = finder.GetFileName();

		if ( fname.Left(1) != "x" && fname != "app.lua" && fname != "local.lua" )
		{

			OutputDebugString(f);
			OutputDebugString("\n");
			myFiles.Add(f);
		}
	}
}

void CEmmaAutoLoaderApp::_initializeFileList(LPCTSTR pstr)
{
	CFileFind finder;

	// First see if pstr is a single file
	BOOL bWorking = finder.FindFile(pstr);
	if ( bWorking ) {
		finder.FindNextFile();
		if ( ! finder.IsDirectory() ) {
			// Just add it and return
			_addFile(finder);
			return;
		}
	}
	
	// build a string with wildcards
	CString strWildcard(pstr);
	strWildcard += _T("\\*.*");

	// start working for files
	bWorking = finder.FindFile(strWildcard);

	while (bWorking)
	{
		bWorking = finder.FindNextFile();

		// skip . and .. files; otherwise, we'd
		// recur infinitely!

		if (finder.IsDots())
			continue;

		// if it's a directory, recursively search it

		if (finder.IsDirectory())
		{
			CString str = finder.GetFilePath();
			
			// skip .svn directories
			if ( str.Right(4) != ".svn" )
			{
				_initializeFileList(str);
			}
		}
		else
		{
			_addFile(finder);
		}
	}

	finder.Close();
}

int CEmmaAutoLoaderApp::ExitInstance() 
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
void CEmmaAutoLoaderApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}


// CEmmaAutoLoaderApp message handlers


