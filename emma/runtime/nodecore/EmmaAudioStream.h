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
#include "EmmaAudioSourceNode.h"

namespace Emma {

	#ifdef CDK
	/// AudioStream represents a stream of audio samples to played
	/// through a SoundNode.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// AudioStream {
	/// 	field SFURL		url			""
	///		field SFNode	timer		NULL
	///
	/// 	eventOut SFString	loadStatus
	/// 	eventOut SFDouble	loadTime
	/// }
	/// @endcode
	///
	/// @param url is the url of the audio stream to be played
	/// Default value: ""
	/// @param timer is the Timer node used to control playback
	/// Default value: NULL
	/// @param loadStatus emits strings indicating progress of the load
	///	operation. "REQUESTED" is emitted when the url starts to load.
	///	"LOADED" is emitted when the url successfully loads. "FAILED"
	/// is emitted if the url failed to load for some reason. And "NONE"
	/// is emitted if the url field is empty.
	/// @param loadTime emits the time the url was successfully loaded.
	/// It is emitted right after a loadStatus of "LOADED" is emitted.
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// AudioStream represents a stream of audio samples to played
	/// through a SoundNode.
	/// @remarks Base class AudioSourceNode
	/// @author Chris Marrin @date 10/1/2005
	#endif // SDK

	class AudioStream : public AudioSourceNode {
	protected:
		virtual ~AudioStream() { }

	public:
		AudioStream() { }

		DECLARE_CLASS(AudioStream, AudioSourceNode);
		
		// from Node.h
		virtual Fusion::ResultType	preInitialize();

	protected:

	private:

	};
}