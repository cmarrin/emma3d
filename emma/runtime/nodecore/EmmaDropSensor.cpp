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

#include "EmmaDropSensor.h"
#include "EmmaEvent.h"
#include "EmmaIInstance.h"

using namespace Emma;
using namespace Fusion;

ResultType
DropSensor::initializeClass()
{
	registerField("url",	"SFURL");
	return OK;
}

ResultType
DropSensor::finalizeClass()
{
	return OK;
}

DropSensor::DropSensor()
{
}

DropSensor::~DropSensor()
{
}

ResultType
DropSensor::initialize()
{
	// listen for the default device events
	IInstance::getIInstance()->registerEventHandler(Event::hookMask(ASSETDROPPED), this);

	return OK;
}

ResultType
DropSensor::finalize()
{
	// TODO: CFM - for now we assume we are still using the default device
	IInstance::getIInstance()->unregisterEventHandler(Event::hookMask(ASSETDROPPED), this);
	return OK;
}

bool
DropSensor::handleEvent(const Event& event)
{
	return true;
}