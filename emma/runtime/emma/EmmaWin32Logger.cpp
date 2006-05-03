/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005 Manyone Foundation http://www.manyone.net
Also see acknowledgements in ***

This library is free software; you can redistribute it and/or modify it
under the terms of the GNU Lesser General Public License (LGPL) as
published by the Free Software Foundation; either version 2.1 of the
License, or (at your option) any later version.

This library is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
License for more details.

You should have received a copy of the GNU Lesser General Public License
along with this library; if not, write to the Free Software Foundation,
Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307 USA or go to
http://www.gnu.org/copyleft/lesser.txt
-------------------------------------------------------------------------*/
#include <windows.h>
#include <stdio.h>
#include <commctrl.h>

#include "resource.h"

#include "EmmaLogger.h"
#include "EmmaIWindow.h"
#include "FusionBasic.h"
#include "EmmaIBaseApp.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;



void Logger::_finalizeScreen()
{
	if ( myWindow )
	{
		HWND hwnd = static_cast<HWND>(myWindow);
		myWindow = NULL;
		SendMessage(hwnd, WM_COMMAND, IDCLOSE, NULL );
	}
}

void checkMenuItems(HWND hwndDlg,bool f1, bool f2, bool f3, bool f4)
{
	HMENU hMenu = GetMenu(hwndDlg);
	CheckMenuItem(hMenu, ID_ERRORS, MF_BYCOMMAND | ( f1 ) ? MF_CHECKED : MF_UNCHECKED );
	CheckMenuItem(hMenu, ID_VIEW_ERRORS, MF_BYCOMMAND | ( f2 ) ? MF_CHECKED : MF_UNCHECKED );
	CheckMenuItem(hMenu, ID_VIEW_ERRORS40005, MF_BYCOMMAND | ( f3 ) ? MF_CHECKED : MF_UNCHECKED );
	CheckMenuItem(hMenu, ID_VIEW_ALL, MF_BYCOMMAND | ( f4 ) ? MF_CHECKED : MF_UNCHECKED );
}

void saveToFile(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam)
{


}

void copySelectedToClipboard(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT numberSelected = SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
		(UINT) LB_GETSELCOUNT,
		(WPARAM) 0,
		(LPARAM) 0);

	if (numberSelected>0)
	{
		int *selIndex = new int[numberSelected];

		SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
			(UINT) LB_GETSELITEMS,
			(WPARAM) numberSelected,
			(LPARAM) selIndex);

		TCHAR	temp[512];
		TCHAR*  tempAll = new TCHAR[ numberSelected * 512 ];
		tempAll[0] = 0;
		int     lengthAll=0;

		if ( OpenClipboard(NULL) )
		{

			for (int i=0; i < numberSelected; i++)
			{

				LRESULT textLength = SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
					(UINT) LB_GETTEXT,
					(WPARAM) selIndex[i],
					(LPARAM) temp);

				lengthAll += ((int) textLength+1);

				if ( textLength > 0 )
				{
					strcat(tempAll, temp);
					strcat(tempAll,"\n");
					//OutputDebugStr(temp);
				}
			}

			HGLOBAL hglbCopy = GlobalAlloc(GMEM_MOVEABLE,(lengthAll+1) * sizeof(TCHAR));

			if (hglbCopy == NULL)
			{
				CloseClipboard();
				return;
			}

			// Lock the handle and copy the text to the buffer.

			LPTSTR lptstrCopy = (LPTSTR)GlobalLock(hglbCopy);

			memcpy(lptstrCopy, tempAll, lengthAll * sizeof(TCHAR));

			lptstrCopy[lengthAll] = (TCHAR) 0;    // null character

			GlobalUnlock(hglbCopy);

			EmptyClipboard();

			// Now System owns hgblCopy
			SetClipboardData( CF_TEXT, hglbCopy);

			CloseClipboard();
		}

		delete[] tempAll;
		delete[] selIndex;
	}
}

BOOL CALLBACK LogWindowProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
		// Add a new message to the list box
	case 4444 :
		{
			const char* s = (const char*)wParam;
			if ( NULL!=s )
			{
				// change any cr to lf and change \t to 4 spaces
				String str;
				for ( ; *s != '\0'; ++s) {
					if (*s == '\r') {
						str.append('\n');
						if (s[1] == '\n') {
							s++;
						}
					}
					else if (*s == '\n') {
						str.append('\n');
						if (s[1] == '\r') {
							s++;
						}
					}
					else if (*s == '\t') {
						str += "    ";
					}
					else {
						str.append(*s);
					}
				}

				// Now split by line feeds
				LRESULT index = 0;

				while(1) {
					int32_t end = str.first('\n');
					if (end < 0) {
						index = SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
							(UINT) LB_ADDSTRING, (WPARAM) NULL,
							(LPARAM) str.getString());
						break;
					}
					else {
						index = SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
							(UINT) LB_ADDSTRING, (WPARAM) NULL,
							(LPARAM) str.getSubString(0, end-1).getString());
					}
					str = str.getSubString(end+1);
				}
				SendMessage( (HWND) GetDlgItem(hwndDlg,IDC_LIST1),
					(UINT) LB_SETCARETINDEX,
					(WPARAM) index,
					(LPARAM) FALSE); // scroll until fully visible
			}
		}
		break;
	case WM_INITDIALOG:
		return TRUE;

	case WM_SIZE:
		{
			int width = LOWORD(lParam);
			int height = HIWORD(lParam);
			MoveWindow(GetDlgItem(hwndDlg,IDC_LIST1),7,7,width-14,height-14,TRUE);
		}

		return TRUE;

	case WM_VKEYTOITEM :
		{
			int a = LOWORD(wParam);
			if ( LOWORD(wParam) == 67 )
			{
				copySelectedToClipboard(hwndDlg, message, wParam, lParam);

			}
			//The return value specifies the action that the application performed
			//in response to the message. A return value of ?2 indicates that the application
			//handled all aspects of selecting the item and requires no further action by the list box.
			return -2;
		}
		break;

	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case ID_FILE_SAVEAS:
			{
				saveToFile(hwndDlg, message, wParam, lParam);
			}
			break;
		case ID_EDIT_COPY40009:
			{
				copySelectedToClipboard(hwndDlg, message, wParam, lParam);
			}
			break;
		case ID_ERRORS:
			{
				checkMenuItems(hwndDlg,true,false,false, false);
				Logger *logger = (Logger *)GetWindowLong(hwndDlg,GWL_USERDATA);
				logger->setCurrentLevel(L_ERROR);
			}
			break;

		case ID_VIEW_ERRORS:
			{
				checkMenuItems(hwndDlg,false, true,false, false);
				Logger *logger = (Logger *)GetWindowLong(hwndDlg,GWL_USERDATA);
				logger->setCurrentLevel(L_WARNING);
			}
			break;

		case ID_VIEW_ERRORS40005:
			{
				checkMenuItems(hwndDlg,false, false, true, false);
				Logger *logger = (Logger *)GetWindowLong(hwndDlg,GWL_USERDATA);
				logger->setCurrentLevel(L_INFO);
			}
			break;

		case ID_VIEW_ALL:
			{
				checkMenuItems(hwndDlg,false, false, false, true);
				Logger *logger = (Logger *)GetWindowLong(hwndDlg,GWL_USERDATA);
				logger->setCurrentLevel(L_DEBUG);
			}
			break;

		case ID_HELP_ABOUT:
			{

			}
			break;

		case IDCLOSE:

			DestroyWindow(hwndDlg);
			return TRUE;

		case IDCANCEL:
		case ID_FILE_CLOSE1:
			// Just hide it, don't destroy
			ShowWindow(hwndDlg,SW_HIDE);
			return TRUE;
		}
		break;
	case WM_DESTROY:

		// Post the WM_QUIT message to
		// quit the application terminate.
		PostQuitMessage(0);
		return 0;
	}

	return FALSE;
}

Fusion::ResultType Logger::execute()
{
	// Create the window
	HWND hwnd = CreateDialog(GetModuleHandle("emma.dll"),
		MAKEINTRESOURCE(IDD_LOGDIALOG),
		NULL,
		(DLGPROC) LogWindowProc);
	//LONG err = GetLastError();

	// hide it for now
    ShowWindow(hwnd,SW_HIDE);
	SetWindowPos(hwnd,HWND_BOTTOM,myX, myY, myWidth, myHeight,SWP_HIDEWINDOW);

	SetWindowLong(hwnd, GWL_USERDATA, (DWORD)(this) );

	myWindow = static_cast<void*>(hwnd);
	assert(myWindow);

	// set the threadid, so we can know if we need to post the messages
	myThreadId = Basic::getCurrentThreadId();

	//RECT rect;
	//GetWindowRect(hwnd,&rect);
	//SetWindowPos(hwnd,HWND_BOTTOM,0,0,rect.right-rect.left,rect.bottom-rect.top,SWP_HIDEWINDOW); //SWP_SHOWWINDOW);

	// but show if there were some errors before
	if ( myMessageCache.getNum() > 0 )
	{
		// print all the cached messages
		for ( uint32_t i=0; i<myMessageCache.getNum(); i++)
		{
			String* s = myMessageCache[i];
			SendMessage(hwnd, 4444,(WPARAM)s->getString(), NULL );
			delete s;
		}
		// now remove all of these
		myMessageCache.clear();
		assert(0==myMessageCache.getNum());

		// if an error had happened during caching, flash the window
		if ( myErrorHappened )
		{
			// Bring the window on top
			ShowWindow(hwnd,SW_SHOW);
			RECT rect;
			GetWindowRect(hwnd,&rect);
			SetWindowPos(hwnd,HWND_TOP,rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,SWP_SHOWWINDOW);
			FlashWindow(hwnd,TRUE);
		}

	}
	// get into the main windows message loop
	//UpdateWindow(hwnd);

    // Start the message loop.
	BOOL bRet;
	MSG msg;
    while( (bRet = GetMessage( &msg, NULL, 0, 0 )) != 0)
    {
        if (bRet == -1)
        {
            // handle the error and possibly exit
			break;
        }
        else
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

 	return Fusion::OK;
}


void Logger::initialize()
{
	if ( NULL==myWindow)
	{
		start();
	}
	else
	{
		// already called
		assert(false);
	}
}


void Logger::finalize()
{
	setEnabled(false);
	// destroy the window, close the file, close the network connection etc.
	_finalizeScreen();
}

void	Logger::_logToScreen(LogLevelType l, const char* m, const String& s)
{
	fprintf(stderr, "%s", s.getString());
	if ( s[s.getLength()-1] != '\n' ) {
		fprintf(stderr, "\n");
	}

	if ( NULL==myWindow)
	{
		//printf("############### WARNING: previous message did not logToScreen ###############\n");
		// logger dialog is  not created yet, cache these messages
		String* temp = new String(s);
		myMessageCache.append(temp);
		if ( L_ERROR == l )
		{
			myErrorHappened = true;
		}
		return;
	}

	HWND hwnd = static_cast<HWND>(myWindow);
	assert(hwnd);

	if ( L_ERROR == l )
	{
		// show it if invisible
		if (!IsWindowVisible(hwnd))
		{
			ShowWindow(hwnd,SW_SHOW);
		}

		// Bring the window on top
		RECT rect;
		GetWindowRect(hwnd,&rect);
		SetWindowPos(hwnd,HWND_TOP,rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,SWP_SHOWWINDOW);
		FlashWindow(hwnd,TRUE);
	}

	// we only need to call SendMessage if we're going across threads
	//if (myThreadId == Basic::getCurrentThreadId()) {
	//	LogWindowProc(hwnd, 4444, (WPARAM)s.getString(), NULL);
	//}
	//else {
	SendMessage(hwnd, 4444,(WPARAM)s.getString(), NULL );
	//}
}

void	Logger::showWindow()
{
	if ( myWindow )
	{
		HWND hwnd = static_cast<HWND>(myWindow);

		if ( IsIconic(hwnd) )
		{
			ShowWindow(hwnd,SW_RESTORE);
		}

		SetActiveWindow(hwnd);
		SetForegroundWindow(hwnd);
#if !defined(CYGWIN_BUILD)
		AnimateWindow(hwnd,200, AW_BLEND | AW_ACTIVATE);
#else
		ShowWindow(hwnd,SW_SHOW);
#endif
	}
}


void	Logger::_logToFile(LogLevelType level, const char* m, const String& s)
{
	FILE *fp;
	if ( myLogFileName.isEmpty() )
	{
		// create the file to overwrite it

		myLogFileName = Basic::getenv("$SYS_DIR");
		myLogFileName += "emma.log";

		// append the incoming string to the file
		fp = fopen( myLogFileName.getString(),"wt");
	}
	else
	{
		// append the incoming string to the file
		fp = fopen( myLogFileName.getString(),"at");
	}

	assert(fp);

	if ( fp )
	{
		fseek(fp,0,SEEK_END);
		fprintf(fp, "%s", s.getString());
		fprintf(fp,"\n");
		fclose(fp);
	}
}


void	Logger::_logToNetwork(LogLevelType level, const char* m, const String& s)
{

}

void	Logger::splashScreen(IWindow* w)
{
	if (w == NULL) {
		return;
	}

	HWND hWnd = (HWND)w->getHandle();

	HDC hdc = GetDC(hWnd);

	RECT r;
	GetClientRect(hWnd, &r);

	// Fill the region with grayness
	FillRect(hdc, &r, (HBRUSH)GetStockObject(BLACK_BRUSH));

	// Send some text out into the world
	SetTextColor(hdc,0x00FFFFFF);
	SetTextAlign(hdc,TA_CENTER);
	SetBkColor(hdc,0x00000000);
	TextOut(hdc,(r.left+r.right)/2,(r.top+r.bottom)/2,"Emma Loading...", 15 );

	ReleaseDC(hWnd,hdc);
}

void Logger::setWindowPositionAndSize(uint32_t x,uint32_t y,uint32_t w,uint32_t h)
{
	myX = x;
	myY = y;
	myWidth = w;
	myHeight = h;

	if ( myWindow )
	{
		HWND hwnd = static_cast<HWND>(myWindow);
		WINDOWPLACEMENT wp;
		wp.length = sizeof(WINDOWPLACEMENT);
		GetWindowPlacement(hwnd,&wp);

		SetWindowPos(hwnd, NULL,myX, myY, myWidth, myHeight,wp.showCmd);
	}
}

LONG WINAPI EmmaUnhandledExceptionFilter(struct _EXCEPTION_POINTERS* pExInfo)
{
	OutputDebugString("Exception!\n");
	if (EXCEPTION_BREAKPOINT == pExInfo->ExceptionRecord->ExceptionCode)
	{
		// Breakpoint. Don't treat this as a normal crash.
		return EXCEPTION_CONTINUE_SEARCH;
	}

	bool bShowMessage = true;
	char szName[1024];
	if ( GetModuleFileName(NULL,&szName[0],sizeof(szName) ) > 0 )
	{
		if ( NULL != strstr(szName,"EmmaAutoLoader") )
		{
			bShowMessage = false;
		}
	}

	if ( bShowMessage )
	{
		MessageBox(NULL,"Something bad happened!!!\n"
			//We will save as much as information as possible into a file\nAnd you can email it to the Emma team!\n
			"Emma cannot continue, it will exit after this dialog\n"
			"Please restart this application\n","Emma Error!",MB_OK);

		// get the app pointer
		IBaseApp* app = Emma::IBaseApp::createBaseApp("");
		assert(app);

		IInstance* i = Emma::IInstance::getIInstance();

		if ( i )
		{
			// this will shutdown the instance
			app->destroyInstance(i);

			// this will shutdown the app, hence Emma
			app->destroyBaseApp();
		}
	}
	else
	{
		exit(1);
	}
	return 0;
}

// The original unhandled exception filter
static LPTOP_LEVEL_EXCEPTION_FILTER g_pfnOrigFilt = NULL ;

void Logger::setUnhandledExceptionFilter(bool bSet)
{
	if ( bSet )
	{
		assert(NULL==g_pfnOrigFilt);

        // If a custom crash handler isn't already in use, enable
        // CrashHandlerExceptionFilter and save the original unhandled
        // exception filter.
        if ( NULL == g_pfnOrigFilt )
        {
            g_pfnOrigFilt =
                SetUnhandledExceptionFilter( EmmaUnhandledExceptionFilter );
        }

	}
	else
	{
		assert(NULL != g_pfnOrigFilt);
        if ( NULL != g_pfnOrigFilt )
        {
            // Restore the original unhandled exception filter.
            SetUnhandledExceptionFilter ( g_pfnOrigFilt ) ;
            g_pfnOrigFilt = NULL ;
        }
	}
}
