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

#include "sdl.h"

#include "EmmaWindowSensor.h"
#include "EmmaEvent.h"
#include "EmmaIWindow.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

ResultType
WindowSensor::initializeClass()
{
	registerField("isInside",		"SFBoolean");
	registerField("hasInputFocus",	"SFBoolean");
	registerField("isIconified",	"SFBoolean");
	registerField("size",			"SFVec2f");

	return OK;
}

ResultType
WindowSensor::finalizeClass()
{
	return OK;
}

ResultType
WindowSensor::initialize()
{
	// listen for the default device events
	IInstance::getIInstance()->registerEventHandler(SDL_ACTIVEEVENTMASK | SDL_VIDEORESIZEMASK, this);
	Vec2f v;
	assert(NULL!=IInstance::getIInstance());
	assert(NULL!=IInstance::getIInstance()->getIWindow());
	if ( NULL!=IInstance::getIInstance()->getIWindow() )
	{
		v[0] = (float) (IInstance::getIInstance()->getIWindow()->getWidth());
		v[1] = (float) (IInstance::getIInstance()->getIWindow()->getHeight());
		setProperty("size", v);
	}
	return OK;
}

ResultType
WindowSensor::finalize()
{
	// TODO: CFM - for now we assume we are still using the default device
	IInstance::getIInstance()->unregisterEventHandler(SDL_ACTIVEEVENTMASK | SDL_VIDEORESIZEMASK, this);
	return OK;
}

ResultType
WindowSensor::endFieldFiring(const char* property, const Fusion::Value& value)
{
	return OK;
}

bool
WindowSensor::handleEvent(const Event& event)
{
	if (event.getEvent().type == SDL_ACTIVEEVENT) {
		if ((event.getEvent().active.state & SDL_APPMOUSEFOCUS) != 0) {
			setProperty("isInside", event.getEvent().active.gain != 0);
		}
		if ((event.getEvent().active.state & SDL_APPINPUTFOCUS) != 0) {
			setProperty("hasInputFocus", event.getEvent().active.gain != 0);
		}
		if ((event.getEvent().active.state & SDL_APPACTIVE) != 0) {
			bool iconified = event.getEvent().active.gain == 0;
			if (myIconifiedState == -1 || (iconified && myIconifiedState == 1) ||
										  (!iconified && myIconifiedState == 0)) {
				myIconifiedState = iconified ? 0 : 1;
				setProperty("isIconified", iconified);
			}
		}
	}
	else if (event.getEvent().type == SDL_VIDEORESIZE) {
		Vec2f v;
		v[0] = (float) event.getEvent().resize.w;
		v[1] = (float) event.getEvent().resize.h;
		setProperty("size", v);
	}
	return true;
}
