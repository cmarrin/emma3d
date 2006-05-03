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
#include "FusionValue.h"
#include "SDL_events.h"

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Event
	//
	/// Event class. This is mostly a wrapper around SDL_Event, except that we
	/// add functionality in the SDL_UserEvent for our hook events. If the
	/// event type is SDL_USEREVENT, then the 'code' is the hook type and the
	/// two parameters are an IObject* and an IInstance*.
	//
	//////////////////////////////////////////////////////////////////////////////

	class Event {
	public:
		struct DeferredEvent {
			bool isCall;
			Fusion::IObject* self;
			Fusion::Id id;
			Fusion::Vector<Fusion::Value> vals;
		};

		// these event id's are custom SDL event types for Emma
		// The HOOK event is always 31 because it is represented by
		// the high order bit of a 32 bit number. If this bit is 
		// set the remaining 31 bits are redefined to be the id of
		// the hook (see Emma.h - HookType).
		enum {	TICK = SDL_USEREVENT, DEFERRED_EVENT, TERM_REQUEST, TERM_COMPLETE, HOOK = 31 };
		/// Default constructor.
		Event() : myTimeStamp(-1) { }

		/// Copy constructor.
		Event(const Event& event)			{ setEvent(&(event.getEvent()), event.getTimeStamp()); }

		Event(const SDL_Event* event, double timestamp)		{ setEvent(event, timestamp); }

		// for deferred events
		Event(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Value& val, double timestamp)
		{
			myEvent.type = DEFERRED_EVENT;
			DeferredEvent* de = new DeferredEvent;
			de->isCall = false;
			de->self = self;
			de->id = id;
			de->vals.append(val);

			myEvent.user.data1 = (void*) de;
			myTimeStamp = timestamp;
		}

		// for deferred calls
		Event(Fusion::IObject* self, const Fusion::Id& id, const Fusion::Vector<Fusion::Value>& vals, double timestamp)
		{
			myEvent.type = DEFERRED_EVENT;
			DeferredEvent* de = new DeferredEvent;
			de->isCall = true;
			de->self = self;
			de->id = id;
			de->vals = vals;

			myEvent.user.data1 = (void*) de;
			myTimeStamp = timestamp;
		}

		Event(HookType hookType, double timestamp, Fusion::IObject* obj=NULL, IInstance* instance=NULL)
		{
			myEvent.type = HOOK;
			myEvent.user.code = (int) hookType;
			myEvent.user.data1 = (void*) instance;
			myEvent.user.data2 = (void*) obj;
			myTimeStamp = timestamp;
		}

		virtual ~Event()
		{
			if (myEvent.type == DEFERRED_EVENT) {
				delete (DeferredEvent*) myEvent.user.data1;
			}
		}

		FUSION_EXPORT friend bool operator ==(const Event &e1, const Event &e2)		{ return false; }

		static uint32_t mask(uint32_t t)		{ return 1<<t; }
		static uint32_t hookMask(uint32_t t)	{ return (1<<HOOK) | t; }

		/// Set the event to the passed event
		void				setEvent(const SDL_Event* event, double timestamp)
		{
			if (event == NULL)
				myEvent.type = TICK;
			else {
				memcpy(&myEvent, event, sizeof(myEvent));

				if (myEvent.type == DEFERRED_EVENT) {
					// need to copy the values
					DeferredEvent* de = new DeferredEvent;
					de->isCall = ((DeferredEvent*) event->user.data1)->isCall;
					de->self = ((DeferredEvent*) event->user.data1)->self;
					de->id = ((DeferredEvent*) event->user.data1)->id;
					de->vals = ((DeferredEvent*) event->user.data1)->vals;
					myEvent.user.data1 = (void*) de;
				}
			}
					
			myTimeStamp = timestamp;
		}

		Event&		operator =(const Event& v)
		{
			setEvent(&v.getEvent(), v.getTimeStamp());
			return *this;
		}

		/// Get the current event
		const SDL_Event&	getEvent() const	{ return myEvent; }

		const DeferredEvent*		getDeferredEvent() const
		{
			return (myEvent.type == DEFERRED_EVENT) ? (DeferredEvent*) myEvent.user.data1 : NULL;
		}

		HookType			getHookType() const
		{
			if (myEvent.type != HOOK)
				return NOHOOK;
			return (HookType) myEvent.user.code;
		}

		IInstance*			getInstance() const
		{
			if (myEvent.type != HOOK)
				return NULL;
			return (IInstance*) myEvent.user.data1;
		}

		Fusion::IObject*			getObject() const
		{
			if (myEvent.type != HOOK)
				return NULL;
			return (Fusion::IObject*) myEvent.user.data2;
		}

		double getTimeStamp() const		{ return myTimeStamp; }

	private:
		SDL_Event	myEvent;
		double		myTimeStamp;
	};
}