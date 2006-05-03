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

#pragma once

#include "FusionIEngine.h"
#include "FusionQueue.h"
#include "EmmaIInstance.h"
#include "FusionBasic.h"
#include "EmmaIThread.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Mutex
	//
	//  Mutual exclusion semaphore
	//
	//////////////////////////////////////////////////////////////////////////////

	class EMMA_EXPORT Mutex : public IMutex {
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

	class EMMA_EXPORT Gate : public IGate {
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
		EMMA_EXPORT type* get( )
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

		EMMA_EXPORT bool isEmpty( )
		{
			myMutex.lock();
			bool ret = Fusion::Queue<type>::isEmpty();
			myMutex.unlock();
			return ret;
		}

		EMMA_EXPORT void remove()
		{
			myMutex.lock();
			Fusion::Queue<type>::remove();
			myMutex.unlock();
		}

		EMMA_EXPORT void add(const type& val)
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

	class EMMA_EXPORT Thread {
	public:
		Thread() : 
		myThread(NULL), 
		myThreadId(NO_THREAD),
		myTermReq(false),
		myIInstance(NULL),
		myIEngine(NULL)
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

		uint32_t			getThreadId()			{ return myThreadId; }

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
			// set myIInstance as the instance pointer for this thread
			if (myIInstance)
			{
				IInstance::setIInstance(myIInstance);
				assert(IInstance::getIInstance());
			}
			if (myIEngine)
			{
				Fusion::IEngine::setIEngine(myIEngine);
				assert(Fusion::IEngine::getIEngine());
			}
			int result = (int) execute();
			myGate.open();
			return result;
		}

		void*				myThread;
		Fusion::threadid_t	myThreadId;
		bool				myTermReq;
		IInstance*			myIInstance;
		Fusion::IEngine*	myIEngine;
		Gate				myGate;
	};

}