// EmmaMFCAppDoc.cpp : implementation of the CEmmaMFCAppDoc class
//

#include "stdafx.h"
#include "EmmaMFCApp.h"
#include "EmmaMFCAppDoc.h"

#include "FusionBasic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//#define EMMA_QA


// CEmmaMFCAppDoc

IMPLEMENT_DYNCREATE(CEmmaMFCAppDoc, CDocument)

BEGIN_MESSAGE_MAP(CEmmaMFCAppDoc, CDocument)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CEmmaMFCAppDoc, CDocument)
END_DISPATCH_MAP()

// Note: we add support for IID_IEmmaMFCApp to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .IDL file.

// {032689BF-45A0-48EE-B1FE-04D159EE2892}
static const IID IID_IEmmaMFCApp =
{ 0x32689BF, 0x45A0, 0x48EE, { 0xB1, 0xFE, 0x4, 0xD1, 0x59, 0xEE, 0x28, 0x92 } };

BEGIN_INTERFACE_MAP(CEmmaMFCAppDoc, CDocument)
	INTERFACE_PART(CEmmaMFCAppDoc, IID_IEmmaMFCApp, Dispatch)
END_INTERFACE_MAP()


// CEmmaMFCAppDoc construction/destruction

CEmmaMFCAppDoc::CEmmaMFCAppDoc() :
myEmmaInstance(NULL)
{
	EnableAutomation();

	AfxOleLockApp();

	ASSERT( NULL == myEmmaInstance );
	ASSERT( NULL != theApp.myEmmaBaseApp );


}

CEmmaMFCAppDoc::~CEmmaMFCAppDoc()
{
	AfxOleUnlockApp();
}

BOOL CEmmaMFCAppDoc::OnNewDocument()
{

	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)

	if (!CDocument::OnNewDocument())
		return FALSE;


	return TRUE;
}

void CEmmaMFCAppDoc::OnCloseDocument( )
{
	theApp.myEmmaBaseApp->destroyInstance(myEmmaInstance);

	CDocument::OnCloseDocument();
}


// CEmmaMFCAppDoc serialization

void CEmmaMFCAppDoc::Serialize(CArchive& ar)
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

		Fusion::Basic::setenv("$CONTAINER_NAME", "mfcapp");
		const char* str = "require 'extensions@EmmaEmaTranslator.emx'\n"
						  "require 'extensions@EmmaXmaTranslator.lua'\n"
						  "require 'extensions@EmmaMeshTranslator.emx'\n";
		myEmmaInstance = theApp.myEmmaBaseApp->createInstance( myFileName, str );

		ASSERT( NULL != myEmmaInstance );

#ifdef EMMA_QA
		Fusion::String testFileName;
		myEmmaInstance->getProperty("SRC", testFileName);

		ASSERT ( testFileName == fileName );
#endif

	}
}


// CEmmaMFCAppDoc diagnostics

#ifdef _DEBUG
void CEmmaMFCAppDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CEmmaMFCAppDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CEmmaMFCAppDoc commands
