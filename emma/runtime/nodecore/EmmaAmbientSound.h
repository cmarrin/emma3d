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
#include "EmmaSoundNode.h"

namespace Emma {

	#ifdef CDK
	/// AmbientSound is produces sounds with no spatial location other
	/// that contained in the audio source.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// AmbientSound {
	/// 		// from SoundNode
	/// 	field SFFloat		intensity			1
	/// 	field SFNode		source				NULL
	///
	///		field SFFloat		pan					0
	/// }
	/// @endcode
	///
	/// @param intentity controls the volume of the sound, from 0 to 1.
	/// Default value: 1
	/// @param source is the AudioSourceNode containing the audio to be played.
	/// Default value: NULL
	/// @param pan locates the sound between the left and right channels.
	/// A value of zero places the sound directly between the channels. A value
	/// of -1 places the sound entirely in the left channel and a value of
	/// 1 places them entirely in the right channel.
	/// Default value: 0
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// AmbientSound is produces sounds with no spatial location other
	/// that contained in the audio source.
	/// @remarks Base class SoundNode
	/// @author Chris Marrin @date 10/1/2005
	#endif // SDK

	class AmbientSound : public SoundNode {
	protected:
		virtual ~AmbientSound() { }

	public:
		AmbientSound() { }

		DECLARE_CLASS(AmbientSound, SoundNode);
		
		// from Node.h
		virtual Fusion::ResultType	preInitialize();

	protected:

	private:

	};
}