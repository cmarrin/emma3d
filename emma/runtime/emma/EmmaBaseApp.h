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

#include <vector>

#include "Emma.h"
#include "EmmaIBaseApp.h"
#include "EmmaAudioManager.h"
#include "EmmaHttp.h"
#include "FusionString.h"

namespace Emma {

	class Instance;

	/** BaseApp implements the IBaseApp
	*/
	class BaseApp : public IBaseApp
	{
		friend class IBaseApp;
	public :
		static IBaseApp* createBaseApp(const Fusion::String& appPath);
		
		virtual Fusion::ResultType destroyBaseApp();
		
		virtual IInstance* createInstance(const Fusion::String& filename, const Fusion::String& evalstr);

		virtual Fusion::ResultType destroyInstance(IInstance*);

		static AudioManager* getAudioManager() 
		{ 
			if ( NULL == myAudioManager )
			{
				myAudioManager = new AudioManager();
				assert(myAudioManager);
			}
			return myAudioManager; 
		}

	private :
		class MyThread : public Thread {
		public:
			MyThread(const Fusion::String& filename, const Fusion::String& evalstr) : 
												myInstance(NULL), myFileName(filename), myEvalStr(evalstr)
			{ 
				myStartGate.close();
				myFinishGate.close();
			}
			virtual ~MyThread()
			{
				// wait until the thread actually exits
				myFinishGate.wait();
			}

			Fusion::ResultType execute();

			Instance*	getInstance() const	{ return myInstance; }
			void		waitForStart()		{ myStartGate.wait(); }
			void		openFinishGate()	{ myFinishGate.open(); }

		private:
			Instance*			myInstance;
			Gate				myStartGate;
			Gate				myFinishGate;
			Fusion::String		myFileName;
			Fusion::String		myEvalStr;
		};


		BaseApp();
		virtual ~BaseApp();

		void		_initialize(const Fusion::String& appPath);
		void		_finalize();

		static BaseApp*				mySingletonThis;

		Fusion::Vector<MyThread*>	myThreads;

		HttpFactory	myHttpFactory;

		static AudioManager*		myAudioManager;
	};

} // end namespace

