// EmmaAutoLoaderDoc.cpp : implementation of the CEmmaAutoLoaderDoc class
//

#include "stdafx.h"
#include "EmmaAutoLoader.h"
#include "FusionIEngine.h"
#include "FusionValue.h"

#include "FusionBasic.h"

#include "EmmaAutoLoaderDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CEmmaAutoLoaderDoc

IMPLEMENT_DYNCREATE(CEmmaAutoLoaderDoc, CDocument)

BEGIN_MESSAGE_MAP(CEmmaAutoLoaderDoc, CDocument)
END_MESSAGE_MAP()


// CEmmaAutoLoaderDoc construction/destruction

CEmmaAutoLoaderDoc::CEmmaAutoLoaderDoc():
myEmmaInstance(NULL)
{
	EnableAutomation();

	AfxOleLockApp();

	ASSERT( NULL == myEmmaInstance );
	ASSERT( NULL != theApp.myEmmaBaseApp );

}


CEmmaAutoLoaderDoc::~CEmmaAutoLoaderDoc()
{
	AfxOleUnlockApp();
}

BOOL CEmmaAutoLoaderDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	return TRUE;
}

void CEmmaAutoLoaderDoc::OnCloseDocument( )
{
	theApp.myEmmaBaseApp->destroyInstance(myEmmaInstance);

	CDocument::OnCloseDocument();
}



// CEmmaAutoLoaderDoc serialization

void CEmmaAutoLoaderDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
        ULONGLONG fileLength = ar.GetFile()->GetLength();

		if ( fileLength == 0 )
		{
			return;
		}

        CString filePath = ar.GetFile()->GetFilePath();

		myFileName = Fusion::String(filePath.GetBuffer());

		Fusion::Basic::setenv("$CONTAINER_NAME", "autoloader");

		const char* str = "require 'extensions@EmmaEmaTranslator.emx'\n"
						  "require 'extensions@EmmaXmaTranslator.lua'\n"
						  "require 'extensions@EmmaMeshTranslator.emx'\n";
		myEmmaInstance = theApp.myEmmaBaseApp->createInstance( myFileName, str);

		ASSERT( NULL != myEmmaInstance );

		myEmmaInstance->registerErrorLogHandler( &theApp );


#ifdef EMMA_QA
		Emma::String testFileName;
		myEmmaInstance->getProperty("SRC", testFileName);

		ASSERT ( testFileName == fileName );
#endif

	}
}




// CEmmaAutoLoaderDoc diagnostics

#ifdef _DEBUG
void CEmmaAutoLoaderDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CEmmaAutoLoaderDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CEmmaAutoLoaderDoc commands
