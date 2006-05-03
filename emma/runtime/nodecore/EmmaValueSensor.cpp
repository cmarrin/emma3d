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

#include "EmmaValueSensor.h"
#include "FusionArray.h"
#include "EmmaEvent.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"
#include "EmmaMFScalar.h"

using namespace Emma;
using namespace Fusion;

ResultType
ValueSensor::initializeClass()
{
	addInterestMap("MOUSEX", 1);
	addInterestMap("MOUSEY", 2);

	registerField("valueOfInterest",	"MFString");
	registerField("value",				"MFFloat");

	return OK;
}

ResultType
ValueSensor::finalizeClass()
{
	return OK;
}

ResultType
ValueSensor::initialize()
{
	// listen for the default device events
	IInstance::getIInstance()->registerEventHandler(SDL_MOUSEMOTIONMASK, this);
	return OK;
}

ResultType
ValueSensor::finalize()
{
	// TODO: CFM - for now we assume we are still using the default device
	IInstance::getIInstance()->unregisterEventHandler(SDL_MOUSEMOTIONMASK, this);
	return OK;
}

ResultType
ValueSensor::endFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("valueOfInterest", property) == 0) {
		myValueList.clear();

		Value field;
		getProperty(property, field);
		Value val;
		field.getProperty("length", val);
		uint32_t n = (uint32_t) val.getNumber();

		for (uint32_t i = 0; i < n; ++i) {
			field.getProperty(i, val);
			String s = val.getString();
			if (s.isEmpty())
				continue;

			int32_t v = interestNameToNumber(s);
			if (v < 0) {
				continue;
			}

			myValueList.append(v);
		}
	}
	return OK;
}

bool
ValueSensor::handleEvent(const Event& event)
{
	// TODO: CFM - this is specific to mouse motions

	// fill in the value array
	Value val;
	getProperty("value", val);

	if (!myIsValueSet) {
		// write the value field to itself so it gets copied
		setProperty("value", val);
		getProperty("value", val);
		myIsValueSet = true;
	}

	MFFloat* mf = dynamic_cast<MFFloat*>(val.getObject());
	if (mf == NULL) {
		return true;
	}

	mf->setNum(myValueList.getNum());

	for (uint32_t i = 0; i < myValueList.getNum(); ++i) {
		float f = 0;
		switch(myValueList[i]) {
			case 1:	f = (float) (uint16_t) event.getEvent().motion.x;	break; // MOUSEX
			case 2:	f = (float) (uint16_t) event.getEvent().motion.y;	break; // MOUSEY
		}

		mf->set1Value(i, f);
	}

	setProperty("value", mf);
	return true;
}
