// EmmaAutoLoader.h : main header file for the EmmaAutoLoader application
//
#pragma once

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

#include "Emma.h"
#include "EmmaErrorLogHandler.h"
#include "EmmaIBaseApp.h"
#include "FusionBasic.h"
#include "FusionString.h"

class CEmmaAutoLoaderDoc;


class CEmmaCommandLineInfo : public CCommandLineInfo
{
public:
	virtual void ParseParam(const char* pszParam,BOOL bFlag,BOOL bLast)
	{
		if ( bFlag )
		{
			if ( !stricmp(pszParam,"vr") )
			{
				mybVisualReference = true;
			}
			else if ( !stricmp(pszParam,"vt") )
			{
				mybVisualCheck = true;
			}
			else if ( !stricmp(pszParam,"a") )
			{
				mybAppendToLog = true;
			}
			else if ( !stricmp(pszParam,"m") )
			{
				mybTestMulti = true;
			}
			else if (pszParam[0] == 't')
			{
				myTimeout = strtol(pszParam+1, NULL, 0);
			}
		}
		CCommandLineInfo::ParseParam(pszParam,bFlag,bLast);
	}
	bool mybVisualReference;
	bool mybVisualCheck;
	bool mybAppendToLog;
	bool mybTestMulti;
	int  myTimeout;
};

// CEmmaAutoLoaderApp:
// See EmmaAutoLoader.cpp for the implementation of this class
//

class CEmmaAutoLoaderApp : public CWinApp , public Emma::ErrorLogHandler
{
public:
	CEmmaAutoLoaderApp();

	virtual void		log(Fusion::LogLevelType level, const char* moduleId, const char* string);

	Emma::IBaseApp*		myEmmaBaseApp;

	void				onTimerTick();

// Overrides
public:
	virtual BOOL InitInstance();
	virtual int		ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()

private:

	void			_initializeFileList(LPCTSTR pstr);
	void			_compareTestImages(CString, CString);
	void			_addFile(CFileFind&);
	
	unsigned int	myTimerTick;
	CStringArray	myFiles;

	CStdioFile		myLogFile;

	CEmmaCommandLineInfo	myCommandLineInfo;
	CEmmaAutoLoaderDoc*		myLastOpenedDocument;
};

extern CEmmaAutoLoaderApp theApp;
