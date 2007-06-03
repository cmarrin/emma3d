/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
	- The names of the contributors may not be used to endorse or promote 
	  products derived from this software without specific prior written 
	  permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
-------------------------------------------------------------------------*/

#include <pthread.h>
#include <limits.h>
#include <semaphore.h>

#include "FusionThread.h"

using namespace Fusion;

void
Thread::_initialize()
{
	myThread = malloc(sizeof(pthread_t));
}

void
Thread::_finalize()
{
	free(myThread);
}

void
Thread::start()
{
	// TODO: CFM - set the iinstance that started this thread
	// so the new thread can also set it as its own instance pointer

	terminate();

	myGate.close();
	pthread_attr_t threadAtt;
	pthread_attr_init(&threadAtt);
	myThread = malloc(sizeof(pthread_t));
	pthread_create((pthread_t*) myThread, &threadAtt, (void* (*)(void*)) &_executeStatic, this); 
}

void 
Thread::terminate()
{
	requestTermination();
	myGate.wait();
	myTermReq = false;
}

Fusion::threadid_t
Thread::getCurrentThreadId()
{
	return (Fusion::threadid_t) pthread_self();
}

void
Mutex::_initialize()
{
	pthread_mutexattr_t mutexAtt;  
	pthread_mutexattr_init(&mutexAtt);
	myMutex = malloc(sizeof(pthread_mutex_t));
	pthread_mutex_init((pthread_mutex_t*) myMutex, NULL);
}

void
Mutex::_finalize()
{
	pthread_mutex_destroy((pthread_mutex_t*) myMutex);
	free(myMutex);
}

bool
Mutex::lock()
{
	if (myMutex == NULL)
		return false;

	pthread_mutex_lock((pthread_mutex_t*) myMutex);
	
	threadid_t tid = Thread::getCurrentThreadId();
	if (++myLockCount > 1) {
		assert(myThreadId == tid);
		return true;
	}
	else {
		myThreadId = tid;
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
	pthread_mutex_unlock((pthread_mutex_t*) myMutex);
}

void
Gate::_initialize()
{
	sem_init((sem_t*) &myGate, 0, 0);
}

void
Gate::_finalize()
{
	sem_destroy((sem_t*) &myGate);
}

void
Gate::wait()
{
	sem_wait((sem_t*) &myGate);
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
	int sval;
	sem_getvalue((sem_t*) &myGate, &sval);
	return sval == 0;
}

void
Gate::open()
{
	sem_post((sem_t*) &myGate);
}

void
Gate::close()
{
	sem_trywait((sem_t*) &myGate);
}
