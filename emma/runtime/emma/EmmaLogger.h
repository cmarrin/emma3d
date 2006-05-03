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

#include "Emma.h"
#include "EmmaEventHandler.h"
#include "FusionILogger.h"
#include "FusionString.h"
#include "EmmaThread.h"

namespace Emma {

	class Logger : public EventHandler, public Fusion::ILogger, public Thread
	{
	public :

		Logger();
		virtual ~Logger();

		// overridden from Thread
		Fusion::ResultType execute();

		// this will create the logger window, etc
		virtual void	initialize();
		
		// this will shut down the logger window, etc
		virtual void	finalize();

		// this implements EventHandler
		virtual bool	handleEvent(const Event& event);
		// end EventHandler

		virtual void	log(Fusion::LogLevelType, const char* module, const char*, va_list arglist);
		virtual void	setEnabled(bool b);
		virtual bool	isEnabled() const		{ return myIsEnabled; }

		void			logDirect(Fusion::LogLevelType, const char* module, const char*);

		Fusion::LogLevelType	getCurrentLevel() { return myCurrentLevel; }
		void					setCurrentLevel(Fusion::LogLevelType l) { myCurrentLevel=l; }

		unsigned int	getOutput() { return myOutput; }
		void			setOutput(unsigned int l) { myOutput=l; }

		Fusion::String		getLogFileName()									{ return myLogFileName; }
		void					setLogFileName(const Fusion::String& f)			{ myLogFileName=f; }

		void			showWindow();

		void			setWindowPositionAndSize(uint32_t,uint32_t,uint32_t,uint32_t);

		static void		splashScreen(IWindow*);

		static void		setUnhandledExceptionFilter(bool);

	private :

		void			_logToScreen(Fusion::LogLevelType, const char* module, const Fusion::String&);
		void			_logToFile(Fusion::LogLevelType, const char* module, const Fusion::String&);
		void			_logToNetwork(Fusion::LogLevelType, const char* module, const Fusion::String&);

		void			_finalizeScreen();

		Fusion::LogLevelType	myCurrentLevel;
		unsigned int			myOutput;
		Fusion::String		myLogFileName;
		void*					myWindow;
		bool					myIsEnabled;
		Fusion::threadid_t		myThreadId;

		Fusion::Vector<Fusion::String*> myMessageCache;
		bool					myErrorHappened;

		uint32_t				myX, myY, myWidth, myHeight;
	};

} // end namespace