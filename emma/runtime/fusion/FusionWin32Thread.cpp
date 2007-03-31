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

// Portions of this code are from ltdl.c with the following license:

/* ltdl.c -- system independent dlopen wrapper
   Copyright (C) 1998, 1999, 2000, 2004  Free Software Foundation, Inc.
   Originally by Thomas Tanner <tanner@ffii.org>
   This file is part of GNU Libtool.

This library is free software; you can redistribute it and/or
modify it under the terms of the GNU Lesser General Public
License as published by the Free Software Foundation; either
version 2 of the License, or (at your option) any later version.

As a special exception to the GNU Lesser General Public License,
if you distribute this file as part of a program or library that
is built using GNU libtool, you may include it under the same
distribution terms that you use for the rest of that program.

This library is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
Lesser General Public License for more details.

You should have received a copy of the GNU Lesser General Public
License along with this library; if not, write to the Free Software
Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
02111-1307  USA

*/
// To use SetDllDirectory 
// http://msdn.microsoft.com/library/default.asp?url=/library/en-us/dllproc/base/setdlldirectory.asp
#define _WIN32_WINNT 0x0502 

#include <windows.h>

#include "FusionThread.h"

using namespace Fusion;

void
Thread::_initialize()
{
}

void
Thread::_finalize()
{
}

void
Thread::start()
{
	// TODO: CFM - set the iinstance that started this thread
	// so the new thread can also set it as its own instance pointer

	terminate();

	myGate.close();
	myThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE) _executeStatic, this, CREATE_SUSPENDED, &myThreadId);
	ResumeThread((HANDLE) myThread);
}

void 
Thread::terminate()
{
	requestTermination();
	myGate.wait();
	CloseHandle((HANDLE)myThread);
	myThread = NULL;
	myTermReq = false;
}

Fusion::threadid_t
Thread::getCurrentThreadId()
{
	return (threadid_t) ::GetCurrentThreadId();
}

void
Mutex::_initialize()
{
	CRITICAL_SECTION* cs = (CRITICAL_SECTION*) malloc(sizeof(CRITICAL_SECTION));
	InitializeCriticalSection(cs);
	myMutex = cs;
}

void
Mutex::_finalize()
{
	DeleteCriticalSection((CRITICAL_SECTION*) myMutex);
	free(myMutex);
}

bool
Mutex::lock()
{
	if (myMutex == NULL)
		return false;

	EnterCriticalSection((CRITICAL_SECTION*) myMutex);
	if (++myLockCount > 1) {
		assert(myThreadId == Thread::getCurrentThreadId());
		return true;
	}
	else {
		myThreadId = Thread::getCurrentThreadId();
		return false;
	}
}

void
Mutex::unlock()
{
	if (myMutex == NULL)
		return;

	assert(myLockCount > 0);
	if (--myLockCount <= 0) {
		myThreadId = NO_THREAD;
	}
	LeaveCriticalSection((CRITICAL_SECTION*) myMutex);
}

void
Gate::_initialize()
{
	myGate = CreateEvent(NULL, true, false, NULL);
}

void
Gate::_finalize()
{
	CloseHandle(myGate);
}

void
Gate::wait()
{
	WaitForSingleObject(myGate, INFINITE);
}

void
Gate::waitAndClose()
{
	wait();
	close();
}

bool
Gate::isOpen()
{
	return WaitForSingleObject(myGate, 0) == WAIT_OBJECT_0;
}

void
Gate::open()
{
	SetEvent(myGate);
}

void
Gate::close()
{
	ResetEvent(myGate);
}
