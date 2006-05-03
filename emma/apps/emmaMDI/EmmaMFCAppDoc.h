// EmmaMFCAppDoc.h : interface of the CEmmaMFCAppDoc class
//


#pragma once

#include "EmmaMFCContainer.h"
#include "EmmaIInstance.h"

class CEmmaMFCAppDoc : public CDocument
{
protected: // create from serialization only
	CEmmaMFCAppDoc();
	DECLARE_DYNCREATE(CEmmaMFCAppDoc)

// Attributes
public:

// Operations
public:

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void OnCloseDocument( );
	virtual void Serialize(CArchive& ar);

// Implementation
public:

	Fusion::String		myFileName;
	Emma::IInstance*		myEmmaInstance;

	virtual ~CEmmaMFCAppDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	Emma::MFCContainer		myContainer;


// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()

	// Generated OLE dispatch map functions

	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};


