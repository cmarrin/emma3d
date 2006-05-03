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
#pragma once

#include "Emma.h"
#include "EmmaChildNode.h"
#include "EmmaEventHandler.h"

namespace Emma {
	
	#ifdef CDK
	/// Timer emits timing information to control cyclic animation, 
	/// one-shot timing, media playback, or simulation.  All time field values
	/// are specified in decimal seconds, except where otherwise noted.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Timer {
	/// 	field	SFDouble	startTime		0
	/// 	field	SFDouble	stopTime		0
	/// 	field	SFDouble	playTime		0
	/// 	field	SFDouble	mediaTime		0
	/// 	field	SFDouble	mediaStartTime	0
	/// 	field	SFDouble	mediaStopTime	0
	/// 	field	SFBoolean	loop			false
	/// 	field	SFFloat		rate			1
	/// 	field	SFDouble	interval		-1 XXX
	///		
	/// 	eventOut	SFDouble	duration
	/// 	eventOut	SFBoolean	isActive
	/// 	eventOut	SFDouble	cycleTime
	/// 	eventOut	SFDouble	time
	/// 	eventOut	SFFloat		fraction
	/// }
	/// @endcode
	///
	/// @param startTime controls when <tt>mediaTime</tt> starts advancing. With <tt>stopTime</tt>, <tt>mediaTime</tt> is first
	/// reset to <tt>mediaStartTime</tt>, restarting playback from the beginning.
	/// Default value: 0
	/// @param stopTime controls when <tt>mediaTime</tt> ceases advancing.
	/// Default value: 0
	/// @param playTime controls playback the same as <tt>startTime</tt>, except with <tt>playTime</tt>, <tt>mediaTime</tt>
	/// resumes advancing from its previous value, restarting playback from where it last stopped.
	/// Default value: 0
	/// @param mediaTime generates timing events as the activated Timer advances.
	/// Default value: 0
	/// @param mediaStartTime specifies the initial value of <tt>mediaTime</tt>.  Note that a non-zero
	/// value here "trims" off a leading segment of the media playback being controlled.
	/// Default value: 0
	/// @param mediaStopTime specifies the final value of <tt>mediaTime</tt>.  Note that a <tt>mediaStopTime</tt>
	/// less than the value of <tt>interval</tt> "trims" off a trailing segment of the media playback being controlled.
	/// Default value: 0
	/// @param loop specifies whether <tt>mediaTime</tt> should reset and repeat advancing when
	/// it reaches <tt>mediaStopTime</tt>.
	/// Default value: false
	/// @param rate specifies the rate <tt>mediaTime</tt> advances.  With a <tt>rate</tt> of 1, <tt>mediaTime</tt> advances
	/// one second for each second of wall clock time.  <tt>rate</tt> multiplies <tt>mediaTime</tt>'s advance, where a
	/// negative <tt>rate</tt> reverses the direction of playback.
	/// Default value: 1
	/// @param interval specifies the playback interval (in seconds) over which this Timer runs.
	/// Default value: -1 XXX Timer used as IntervalSensor requires this to default to 1
	/// @param duration generates an event when all clients of this Timer
	/// have determined their <tt>duration</tt>; its value is the same as its clients' longest <tt>duration</tt>.
	/// @param isActive generates a <tt>TRUE</tt> event when the Timer becomes active, and
	/// a <tt>FALSE</tt> event when the Timer becomes inactive.
	/// @param cycleTime generates an event each time the Timer completes one full interval.
	/// @param time emits the current wall clock time whenever <tt>mediaTime</tt> advances.
	/// @param fraction emits the current progress over the Timer's <tt>interval</tt>, as a fraction
	/// running from 0 to 1.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	///	If <tt>startTime</tt> is greater than or equal to <tt>stopTime</tt>, the Timer runs.
	///	If <tt>loop</tt> is <tt>true</tt>, it runs continuously, emitting <tt>fraction</tt>, <tt>time</tt>, and 
	///	<tt>mediaTime</tt>. Also, every <tt>interval</tt> seconds it emits <tt>cycleTime</tt>. If <tt>loop</tt>
	///	is <tt>false</tt>, the Timer completes one cycle of <tt>interval</tt> seconds and 
	///	then stops. If this interval completes conceptually before the
	///	Timer is created, no events fire on startup. So, with the default
	///	parameters, the Timer is created running (<tt>startTime</tt> >= <tt>stopTime</tt>),
	///	but already completed (<tt>loop</tt>==<tt>false</tt>).
	///
	///	When the Timer is quiescent (<tt>isActive</tt>== <tt>false</tt>) sending a <tt>startTime</tt>
	///	which is >= <tt>stopTime</tt> will start the Timer at the given <tt>startTime</tt>.
	///	If that time is in the past and the current time is less than
	///	<tt>startTime</tt>+<tt>interval</tt>, the first event emitted will be as though the
	///	Timer had started at that <tt>startTime</tt>. For instance, if <tt>interval</tt> is
	///	5 and you send a <tt>startTime</tt> 1 second in the past, the first event
	///	emitted by <tt>fraction</tt> will be 0.2. If <tt>startTime</tt> is set to a time in
	///	the future, the Timer will start at that time. If <tt>stopTime</tt> is set
	///	to a value greater than <tt>startTime</tt>, the Timer will stop either at
	///	that <tt>stopTime</tt> or when the <tt>interval</tt> is reached, whichever is first.
	///	If that <tt>stopTime</tt> is in the past, the Timer will stop immediately. If
	///	it is in the future, but is set to a value that is less than 
	///	<tt>startTime</tt>+<tt>interval</tt>, the Timer will stop when that time is reached.
	///
	///	The <tt>playTime</tt> field behaves similarly to <tt>startTime</tt> except that the
	///	<tt>fraction</tt> and <tt>mediaTime</tt> values are not reset to 0. They continue
	///	from where they left off when the last <tt>stopTime</tt> caused the Timer
	///	to stop. If the Timer had completed (it stopped because
	///	<tt>startTime</tt>+<tt>interval</tt> had been reached) <tt>playTime</tt> behaves like <tt>startTime</tt>.
	///	If a <tt>playTime</tt> in the past is given, the Timer continues as if
	///	it had been restarted at the given <tt>playTime</tt>, even if that <tt>playTime</tt>
	///	is before the current <tt>startTime</tt>. If a <tt>playTime</tt> in the future is given
	///	the Timer continues operation at that time. For instance, if the
	///	<tt>interval</tt> is 5 and <tt>startTime</tt> is sent the current time, two seconds
	///	later, <tt>fraction</tt> will be 0.4. If you then send a <tt>stopTime</tt> of the 
	///	current time, the Timer stops and <tt>fraction</tt> remains at 0.4. If you
	///	then send a <tt>playTime</tt> of the current time, the <tt>fraction</tt> continues
	///	from 0.4. If instead you give a <tt>playTime</tt> 1 second in the past, the
	///	Timer immediately sends a <tt>fraction</tt> of 0.6 an continues from there.
	///
	///	The <tt>duration</tt> field is emitted as soon as the Timer knows its <tt>duration</tt>.
	///	This is typically the same as <tt>interval</tt>. But if <tt>interval</tt> is < 0 (the
	///	default), the <tt>duration</tt> is determined elsewhere (e.g., when the Timer
	///	is controlling a MovieSurface or MeshAnimation) it does not fire 
	///	until the <tt>duration</tt> is known from the controlled asset.
	///
	///	The <tt>isActive</tt> field fires a <tt>true</tt> event when the Timer starts and
	///	a <tt>false</tt> event when it stops. The <tt>fraction</tt> field emits a value
	///	linearly increasing from 0 to 1 over the <tt>interval</tt>. If <tt>loop</tt> is true
	///	the <tt>fraction</tt> returns to 0 and increases again when the <tt>interval</tt> is
	///	reached. At the end of this interval-long cycle, the <tt>cycleTime</tt> field emits the current
	///	time. If <tt>loop</tt> is false, this happens once at the end of the cycle. 
	///	Otherwise, it happens at the end of every cycle. While running, the <tt>time</tt> 
	///	field emits the current time on every behavior cycle. 
	///
	///	The <tt>rate</tt> field continuously varies the Timer's progression over its <tt>interval</tt>.
	///	Normally, <tt>fraction</tt> will be incremented by (timeStep/<tt>interval</tt>) over each
	///	timeStep of elapsed wall clock time.  However, <tt>rate</tt> multiplies this increment
	///	((timeStep/<tt>interval</tt>)*<tt>rate</tt>), causing the <tt>fraction</tt> to increase more rapidly
	///	when <tt>rate</tt> > 1 and more slowly when <tt>rate</tt> < 1.  A <tt>rate</tt>
	///	< 0 will cause <tt>fraction</tt> to start at 1 and linearly decrease towards 0 at an
	///	increment determined by (timeStep/<tt>interval</tt>)*<tt>rate</tt> . The <tt>rate</tt> field can be changed
	///	continuously to modify progression towards the <tt>interval</tt> while the Timer is running. For
	///	instance, if the <tt>interval</tt> is 5 seconds and <tt>rate</tt> is 1, the <tt>fraction</tt>
	///	will be at 0.2 after 1 second (0.0+1/5*1.0).  If you then change <tt>rate</tt> to 2, the
	///	<tt>fraction</tt> will be at 0.6 after one more second (0.2+1/5*2). If you
	///	then change the <tt>rate</tt> to 0.5, the <tt>fraction</tt> will be 0.7 after one
	///	more second (0.6+1/5*0.5). If you then change <tt>rate</tt> to -1, the
	///	<tt>fraction</tt> will be 0.5 after one more second (0.7+1/5*-1).
	///
	///	The <tt>mediaTime</tt> field emits a time value that starts at 0 when the Timer
	///	starts and continues forward at 1 second per second of elapsed time.
	///	For instance, if the <tt>interval</tt> is 5, the <tt>fraction</tt> value will go from
	///	0 to 1 over that 5 seconds, but <tt>mediaTime</tt> will go from 0 to 5. Setting
	///	<tt>mediaStartTime</tt> and <tt>mediaStopTime</tt> modifies this behavior. If the 
	///	<tt>mediaStartTime</tt> field is set to a value > 0, but less than the <tt>interval</tt>
	///	the <tt>mediaTime</tt> field will start at that value. This also affects the
	///	<tt>fraction</tt> output and reduces the total running time of the Timer.
	///	Similarly, if <tt>mediaStopTime</tt> is set to a value > 0 and greater than
	///	<tt>mediaStartTime</tt> and less than the <tt>interval</tt>, the <tt>mediaTime</tt> field will stop
	///	at that value. For instance, if the <tt>interval</tt> is 5 seconds and 
	///	<tt>mediaStartTime</tt> is set to 1 and <tt>mediaStopTime</tt> is set to 4, when <tt>startTime</tt>
	///	is set the current time, <tt>mediaTime</tt> will immediately emit 1 and <tt>fraction</tt>
	///	will emit 0.2. These will continue emitting increasing value for 3
	///	seconds at which time <tt>mediaTime</tt> will emit 4, <tt>fraction</tt> will emit 0.8 and
	///	the Timer will stop. If <tt>loop</tt> is true, <tt>mediaTime</tt> will then emit a 1
	///	again, <tt>fraction</tt> will emit a 0.2 again and the cycle will continue.
	///
	///	The Timer can be put to a variety of uses. If used as the contol timer
	///	for a media asset (e.g., MovieSurface or MeshAnimation), the media can
	///	be started and stopped with <tt>startTime</tt> and <tt>stopTime</tt>. And <tt>playTime</tt> be used 
	///	for a pause and continue feature, resuming playback from the current value of mediaTime,
	///	without first resetting mediaTime to its initial value (mediaStartTime). A subset of the asset can be played 
	///	using <tt>mediaStartTime</tt> and <tt>mediaStopTime</tt>. and a companion animation can 
	///	be controlled with the fraction output. The Timer can also be used to control 
	///	a one-shot event. If you set <tt>interval</tt> to the desired delay and then send 
	///	a <tt>startTime event</tt>, when the <tt>interval</tt> is reached, <tt>cycleTime</tt> fires to 
	///	signal the event. The Timer can also be used to wake-up an activity
	///	periodically. By setting <tt>interval</tt> to the wake-up period, and setting
	///	<tt>loop</tt> to <tt>true</tt>, <tt>cycleTime</tt> will fire whenever the activity should be 
	///	executed.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Emits timing information to control cyclic animation,
	/// one-shot timing, media playback, or simulation.
	/// @remarks Base class Node
	/// @author Chris Marrin @date 6/8/2005
	#endif // SDK

	class Timer : public ChildNode, public EventHandler {
	public:
		Timer();
		virtual ~Timer();

		DECLARE_CLASS(Timer, ChildNode);
		
		virtual Fusion::ResultType	preInitialize();
		virtual Fusion::ResultType	finalize();
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);

		// override from EventHandler
		virtual bool		handleEvent(const Event& event);

		void				addClient(Fusion::IObject* client);
		void				removeClient(Fusion::IObject* client);

		bool				setClientDuration(Fusion::IObject* client, double duration);

	protected:
		void				_checkState(double ts)
		{
			if (myIsStartSet && myDesiredStartTime <= ts) {
				// start time has fired
				_checkStart(ts);
			}
			if (myIsPlaySet && myDesiredPlayTime <= ts) {
				// start time has fired
				_checkPlay(ts);
			}
		}

		void			_checkStart(double ts);
		void			_checkPlay(double ts);

	private:
		bool								myIsRunning;
		bool								myNeedDuration;
		double								myDuration;
		double								myMediaTime;
		double								myLastTime;
		double								myMediaDuration;
		double								myMediaStart, myMediaStop;
		double								myDesiredStartTime;
		double								myDesiredStopTime;
		double								myDesiredPlayTime;
		bool								myIsStartSet, myIsPlaySet;
	};
}
