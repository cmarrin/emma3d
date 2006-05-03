// EmmaAutoLoaderDoc.h : interface of the CEmmaAutoLoaderDoc class
//


#pragma once

#include "EmmaMFCContainer.h"
#include "EmmaIInstance.h"

class CEmmaAutoLoaderDoc : public CDocument
{
protected: // create from serialization only
	CEmmaAutoLoaderDoc();
	DECLARE_DYNCREATE(CEmmaAutoLoaderDoc)

// Attributes
public:

	Fusion::String		myFileName;
	Emma::IInstance*		myEmmaInstance;

// Operations
public:

// Overrides
	public:
	virtual BOOL OnNewDocument();
	virtual void OnCloseDocument( );
	virtual void Serialize(CArchive& ar);

// Implementation
public:
	virtual ~CEmmaAutoLoaderDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

	Emma::MFCContainer		myContainer;

	// Generated message map functions
protected:
	DECLARE_MESSAGE_MAP()
};


