/*-------------------------------------------------------------------------
This source file is a part of EMMA
(Extensible Multi Media Architecture)

For the latest info, see http://www.emma3d.org/

Copyright (c) 2005, 2006 Manyone Foundation http://www.manyone.net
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

#include "EmmaNodeCore.h"
#include "EmmaTimer.h"
#include "EmmaEvent.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

Timer::Timer() :	myIsRunning(true),
					myNeedDuration(true),
					myDuration(-1),
					myMediaDuration(-1),
					myLastTime(-1),
					myDesiredStartTime(0),
					myDesiredStopTime(0),
					myDesiredPlayTime(0),
					myIsStartSet(false),
					myIsPlaySet(false)
{
}

Timer::~Timer()
{
}

ResultType
Timer::preInitialize()
{
	IInstance::getIInstance()->registerEventHandler(Event::mask(Event::TICK), this);
	return OK;
}

ResultType
Timer::finalize()
{
	IInstance::getIInstance()->unregisterEventHandler(Event::mask(Event::TICK), this);
	return OK;
}

ResultType
Timer::initializeClass()
{
	//		field    SFDouble			startTime		0
	//		field    SFDouble			stopTime		0
	//		field    SFDouble			playTime		0
	//		field    SFDouble			mediaTime		0
	//		field    SFDouble			mediaStartTime	0
	//		field    SFDouble			mediaStopTime	0
	//		field    SFBoolean			loop			false
	//		field    SFFloat			rate			1
	//		field    SFDouble			interval		-1
	//		field    SFBoolean			enabled			true
	//
	//		eventOut SFDouble			duration
	//		eventOut SFBoolean			isActive
	//		eventOut SFDouble			cycleTime
	//		eventOut SFDouble			time
	//		eventOut SFFloat			fraction
	registerField("startTime",		"SFDouble",		0.0);
	registerField("stopTime",		"SFDouble",		0.0);
	registerField("playTime",		"SFDouble",		0.0);
	registerField("mediaTime",		"SFDouble",		0.0);
	registerField("mediaStartTime", "SFDouble",		0.0);
	registerField("mediaStopTime",	"SFDouble",		0.0);
	registerField("loop",			"SFBoolean",	false);
	registerField("rate",			"SFFloat",		1.0);
	registerField("interval",		"SFDouble",		-1.0);
	registerField("enabled",		"SFBoolean",	true);
	registerField("duration",		"SFDouble");
	registerField("isActive",		"SFBoolean");
	registerField("cycleTime",		"SFDouble");
	registerField("time",			"SFDouble");
	registerField("fraction",		"SFFloat");

	registerFunction("addClient", &Timer::addClient);
	registerFunction("removeClient", &Timer::removeClient);

	return OK;
}

ResultType
Timer::finalizeClass()
{
	return OK;
}

ResultType
Timer::beginFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("interval", property) == 0) {
		myNeedDuration = true;
	}
	else if (strcmp("mediaTime", property) == 0) {
		// This event is generated when either we update
		// mediaTime (because the timer is running) or because
		// the user has changed it manually.
		myMediaTime = value.getNumber();

		// emit time
		Value val;
		getEngine()->getProperty("eventTime", val);
		setProperty("time", val);

		// emit update and fraction
		// only emit fraction if duration is > 0)
		double fraction = -1;

		if (myDuration > 0) {
			fraction = myMediaTime/myDuration;

			if (fraction > 1) {
				fraction = 1;
			}
		}

		// Now we need to emit fraction.
		setProperty("fraction", fraction);
	}
	else if (strcmp("startTime", property) == 0) {
		double t = value.getNumber();
		if (!IS_NAN(t)) {
			myDesiredStartTime = t;
			myIsStartSet = true;
		}
	}
	else if (strcmp("stopTime", property) == 0) {
		double t = value.getNumber();
		if (!IS_NAN(t)) {
			myDesiredStopTime = t;
		}
	}
	else if (strcmp("playTime", property) == 0) {
		double t = value.getNumber();
		if (!IS_NAN(t)) {
			myDesiredPlayTime = t;
			myIsPlaySet = true;
		}
	}

	return OK;
}

bool
Timer::handleEvent(const Event& event)
{
	if (myNeedDuration) {
		// compute duration
		Value val;
		getProperty("interval", val);
		myDuration = val.getNumber();

		Value clientList;
		getProperty("__clientList", clientList);

		for (uint32_t i = 0; i < clientList.getNum(); ++i) {
			Value client;
			clientList.getProperty(i, client);
			if (client.isObject()) {
				client.getObject()->callProperty("getDuration", val);
				double d = val.getNumber();
				if (d > myDuration)
					myDuration = d;
			}
		}

		if (myDuration < 0)
			myDuration = 1;
		setProperty("duration", myDuration);
		myNeedDuration = false;
	}

	double ts = event.getTimeStamp();

	// Check the state to see if it needs to change
	_checkState(ts);

	if (!myIsRunning)
		return true;

	bool loop = false;
	Value loopVal;
	getProperty("loop", loopVal);
	loop = loopVal.getBoolean();

	Value val;
	bool starting = false;
	bool neverStarted = false;

	if (myMediaDuration < 0) {
		// we are newly started
		starting = true;

		getProperty("mediaStartTime", val);
		myMediaStart = val.getNumber();
		getProperty("mediaStopTime", val);
		myMediaStop = val.getNumber();

		if (myMediaStop <= 0 || myMediaStop > myDuration)
			myMediaStop = myDuration;

		if (myMediaStart < 0 || myMediaStart > myMediaStop)
			myMediaStart = 0;

		myMediaDuration = myMediaStop - myMediaStart;

		if (loop) {
			if (myDuration <= 0) {
				myMediaTime = 0;
			}
			else {
				myMediaTime = fmod(ts - myDesiredStartTime, myDuration) + myMediaStart;
			}
			setProperty("isActive", true);
		}
		else {
			myMediaTime = ts - myDesiredStartTime + myMediaStart;
			if (myMediaTime < myMediaStop) {
				setProperty("isActive", true);
			}
			else {
				neverStarted = true;
			}
		}

		myLastTime = ts;
	}
	else {
		Value rateVal;
		getProperty("rate", rateVal);
		myMediaTime += rateVal.getNumber() * (ts-myLastTime);
		myLastTime = ts;
	}

	// see if we need to stop
	bool needToStop =
		myDesiredStopTime <= ts && myDesiredStopTime > myDesiredStartTime && myDesiredStopTime > myDesiredPlayTime;

	// check for looping
	bool haveLooped = false;

	if (myDuration > 0 && myMediaTime >= myMediaStop) {
		haveLooped = true;
	}

	// Now we need to emit mediaTime and fraction. If we have not looped
	// these are just output normally. If we have, they either need to
	// wrap (if looping) or emit a final value.
	if (!needToStop) {
		if (haveLooped) {
			if (loop) {
				myMediaTime = myMediaStart + ((myMediaTime - myMediaStart) - myMediaDuration);
			}
			else {
				myMediaTime = myMediaStart + myMediaDuration;
			}
		}
	}

	if (!neverStarted && !needToStop) {
		setProperty("mediaTime", myMediaTime);
	}

	if (!needToStop && haveLooped && !neverStarted) {
		setProperty("cycleTime", ts);
	}


	if (starting && !neverStarted) {
		Value clientList;
		getProperty("__clientList", clientList);

		for (uint32_t i = 0; i < clientList.getNum(); ++i) {
			Value client;
			clientList.getProperty(i, client);
			if (client.isObject()) {
				client.getObject()->callProperty("start", val, Value(this));
			}
		}
	}

	if (!neverStarted) {
		Value clientList;
		getProperty("__clientList", clientList);

		for (uint32_t i = 0; i < clientList.getNum(); ++i) {
			Value client;
			clientList.getProperty(i, client);
			if (client.isObject()) {
				client.getObject()->callProperty("update", val, Value(this));
			}
		}
	}

	// if we are stopping, emit isActive false
	if (needToStop || (haveLooped && !loop)) {
		setProperty("isActive", false);
		myIsRunning = false;

		Value clientList;
		getProperty("__clientList", clientList);

		for (uint32_t i = 0; i < clientList.getNum(); ++i) {
			Value client;
			clientList.getProperty(i, client);
			if (client.isObject()) {
				client.getObject()->callProperty("stop", val, Value(this));
			}
		}
	}

	return true;
}

void
Timer::_checkStart(double ts)
{
	// myDesiredStartTime is in the past
	myIsStartSet = false;

	if (myDesiredStartTime >= myDesiredStopTime || myDesiredStopTime > ts) {
		// stopTime is not keeping us from running
		//if (myIsRunning)
		//	return;

		// we need to start
		myMediaDuration = -1;
		myIsRunning = true;
	}
}

void
Timer::_checkPlay(double ts)
{
	// myDesiredPlayTime is in the past
	myIsPlaySet = false;

	if (myDesiredPlayTime >= myDesiredStopTime || myDesiredStopTime > ts) {
		// stopTime is not keeping us from running
		if (myIsRunning)
			return;

		// we need to continue
		myLastTime = ts;
		myIsRunning = true;
	}
}

void
Timer::addClient(Fusion::IObject* client)
{
	Value clientList;
	getProperty("__clientList", clientList);
	if (clientList.isNil()) {
		// create client list
		Args args(getEngine());
		args.createTable();
		clientList = args[-1];
		args.pop();
		setProperty("__clientList", clientList);
	}

	clientList.setProperty(clientList.getNum(), client);
	myNeedDuration = true;
}

void
Timer::removeClient(Fusion::IObject* client)
{
	if (client == NULL)
		return;

	Value clientList;
	getProperty("__clientList", clientList);

	for (uint32_t i = 0; i < clientList.getNum(); ++i) {
		Value client;
		clientList.getProperty(i, client);
		if (client.getObject() == client) {
			clientList.setProperty(i, Value());
			break;
		}
	}
	myNeedDuration = true;
}

