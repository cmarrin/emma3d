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
#include <cstdarg>

#include "EmmaLogger.h"
#include "EmmaIInstance.h"
#include "EmmaInstance.h"
#include "EmmaErrorLogHandler.h"
#include "EmmaEvent.h"
#include "FusionBasic.h"

using namespace Emma;
using namespace Fusion;

Logger::Logger() :
myOutput(LOG_NONE),
myCurrentLevel(L_OFF),
myLogFileName(""),
myWindow(NULL),
myThreadId(NO_THREAD),
myErrorHappened(false),
myIsEnabled(false),
myX(0),
myY(0), 
myWidth(550), 
myHeight(350)
{
}

void Logger::setEnabled(bool b)
{
	if ( myIsEnabled == b )
	{
		return;
	}

	if ( b )
	{
		IInstance::getIInstance()->registerInternalEventHandler(Event::mask(SDL_KEYDOWN), this);
	}
	else
	{
		IInstance::getIInstance()->unregisterInternalEventHandler(Event::mask(SDL_KEYDOWN), this);
	}
	myIsEnabled = b; 
}


Logger::~Logger()
{
	finalize();
}

void Logger::log(LogLevelType level, const char* module, const char* s, va_list arglist)
{
	// if there is a listener, print the message and send it
	Instance* i = Instance::getInstance();
	if ( i && i->getErrorLogHandler() && i->getErrorLogHandler()->isEnabled() )
	{
		char outputBuffer[2048];
		int outBytes = _vsnprintf(outputBuffer, ((sizeof(outputBuffer) / sizeof(char)) - 1), s, arglist);
		outputBuffer[outBytes] = 0;
		i->getErrorLogHandler()->log(level,module,outputBuffer);
	}

	// in release build, return here if output level is higher than the current level
#ifndef _DEBUG
	if ( level > myCurrentLevel 
		|| myOutput == LOG_NONE )
	{
		// Level is higher than current
		// Or output is none
		return;
	}
#endif

	// Else continue
	// construct the string

	/**
	Levels :
	LOFF - off

	LERROR- Errors only ( "foo.mesh not found" )

	LWARNING- 1+Warnings ( "file version 1.2, please convert to 1.5 for faster 
	loading" )

	LINFO- 2+Informational messages ( "opened foo.mesh", "loaded animation 
	'WALK'",...etc )

	LDEBUG- 3+Debugging messages ( "Running script HEARTLEFT" )

	LREPORT- 4+Report memory leaks and memory usage ( "node manager : 3 nodes 
	were not released on shutdown", "foo.js peak memory use: 7.2MB" )
	*/

	char* strLevel=NULL;
	switch (level)
	{
	case L_ERROR : strLevel = "ERR!"; break;
	case L_WARNING : strLevel = "Warn"; break;
	case L_INFO : strLevel = "info"; break;
	case L_DEBUG : strLevel = "dbug"; break;
	default: assert(0);	break;
	}

	char strThread[32];
	strThread[0] = 0;
#ifdef _DEBUG
	sprintf(strThread,"[%d] ",Basic::getCurrentThreadId());
#endif

	String outstr = String::format("%s%s:%s: ",strThread, module, strLevel);
	outstr += String::vformat(s, arglist);

	// This will just OutputDebugStringW
	Basic::print(outstr.getString());

	// If there is no newline, add one
	if ( outstr[outstr.getLength()-1] != '\n' ) {
		Basic::print("\n");
	}

	// in Debug build, return here
	// this is not needed for Release build, which would have already returned
	// by the above code
#ifdef _DEBUG
	if ( level > myCurrentLevel 
		|| myOutput == LOG_NONE )
	{
		// Level is higher than current
		// Or output is none
		return;
	}
#endif

	// and output
	if ( myOutput & LOG_SCREEN )
	{
		_logToScreen(level, module, outstr );
	}
	if ( myOutput & LOG_FILE )
	{
		_logToFile(level, module, outstr );
	}
	if ( myOutput & LOG_NETWORK )
	{
		_logToNetwork(level, module, outstr );
	}
}

bool
Logger::handleEvent(const Event& event)
{
	bool retValue = true;
	switch(event.getEvent().type) 
	{
		case SDL_KEYDOWN:
			{
				switch ( event.getEvent().key.keysym.sym )
				{
				case SDLK_c :
					{
						showWindow();
					}
				}
			}
			break;
	}
	return retValue;
}
