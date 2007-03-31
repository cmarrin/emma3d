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

#pragma once

#include "FusionQueue.h"
#include "FusionBasic.h"

#define NO_THREAD 0

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Mutex
	//
	//  Mutual exclusion semaphore
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Mutex {
	public:
		Mutex() :
			myThreadId(NO_THREAD),
			myLockCount(0),
			myMutex(NULL)
		{
			_initialize();
		}
		virtual ~Mutex()
		{
			assert(myThreadId == NO_THREAD);

			// make sure the mutex is unlocked
			if (myThreadId != NO_THREAD)
			{
				unlock();
			}
			_finalize();
			myMutex = NULL;
		}
		virtual bool lock();
		virtual void unlock();

		virtual int32_t	getLockCount() { return myLockCount; }

	protected:
		void	_initialize();
		void	_finalize();

	private:
		void*				myMutex;
		Fusion::threadid_t	myThreadId;
		int32_t				myLockCount;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Gate
	//
	//  Multithreaded gate
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Gate {
	public:
		Gate() : myGate(NULL) { _initialize(); }
		virtual ~Gate()	
		{ 
			open(); 
			_finalize(); 
		}

		virtual void	wait();
		virtual void	waitAndClose();
		virtual bool	isOpen();
		virtual void	open();
		virtual void	close();
		
	protected:
		void	_initialize();
		void	_finalize();

	private:
		void*		myGate;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: ThreadQueue
	//
	//  Multithreaded queue template. Get will wait if the queue is empty
	//
	//////////////////////////////////////////////////////////////////////////////

	template <class type> class ThreadQueue : Fusion::Queue<type> {
	public:
		FUSION_EXPORT type* get( )
		{
			myMutex.lock();
			if (Fusion::Queue<type>::isEmpty()) {
				myGate.close();
				myMutex.unlock();
				myGate.wait();
				myMutex.lock();
			}
			
			assert(!Fusion::Queue<type>::isEmpty());
			if (Fusion::Queue<type>::isEmpty()) {
				myMutex.unlock();
				return false;
			}
			
			type* ret = Fusion::Queue<type>::get();
			myMutex.unlock();
			return ret;
		}

		FUSION_EXPORT bool isEmpty( )
		{
			myMutex.lock();
			bool ret = Fusion::Queue<type>::isEmpty();
			myMutex.unlock();
			return ret;
		}

		FUSION_EXPORT void remove()
		{
			myMutex.lock();
			Fusion::Queue<type>::remove();
			myMutex.unlock();
		}

		FUSION_EXPORT void add(const type& val)
		{
			myMutex.lock();
			Fusion::Queue<type>::add(val);
			if (!myGate.isOpen()) {
				myGate.open();
			}
			myMutex.unlock();
		}

	private:
		Mutex	myMutex;
		Gate	myGate;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Thread
	//
	//  Class which executes its function in a separate thread. You need to
	//	subclass and implement execute().
	//
	//////////////////////////////////////////////////////////////////////////////

	class FUSION_EXPORT Thread {
	public:
		Thread() : 
		myThread(NULL), 
		myThreadId(NO_THREAD),
		myTermReq(false)
		{
			myGate.open();
			_initialize();
		}

		virtual ~Thread()	
		{ 
			terminate();
			_finalize();
		}

		virtual void start();
		virtual void terminate();

		void				requestTermination()	
		{ 
			myTermReq = true; 
		}
		bool				isTermRequested()		{ return myTermReq; }

		Fusion::threadid_t			getThreadId()			{ return myThreadId; }
		
		static Fusion::threadid_t	getCurrentThreadId();

		// this should be overridden by the user of this class
		virtual Fusion::ResultType execute() = 0;

	protected:
		void	_initialize();
		void	_finalize();

	private:
		static int  _executeStatic(void* data) 
		{
			return (Fusion::ResultType) ((Thread*) data)->_execute();
		}

		int  _execute() 
		{
			int result = (int) execute();
			myGate.open();
			return result;
		}

		void*				myThread;
		Fusion::threadid_t	myThreadId;
		bool				myTermReq;
		Gate				myGate;
	};

}