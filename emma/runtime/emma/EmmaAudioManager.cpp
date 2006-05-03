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

#include "EmmaAudioManager.h"
#include "EmmaIInstance.h"
#include "FusionBasic.h"

using namespace Fusion;
using namespace Emma;

AudioManager::AudioManager() : myLastAudioSample(-1), myIsFreezeTime(false)
{
	if (Basic::getenv("$EMMA_FREEZE_TIME") == "true") {
		myIsFreezeTime = true;
	}

	// init audio and timing
	SDL_AudioSpec desired;

	desired.freq=48000;
	desired.format=AUDIO_S16LSB;
	desired.channels=2;
	desired.samples=desired.freq/2;
	desired.callback=audioCallback;
	desired.userdata=this;

	myLastAudioSample = -1;
	if (SDL_OpenAudio(&desired, &myAudioSpec) < 0)
	{
		memset(&myAudioSpec, 0, sizeof(myAudioSpec));
		char* err = SDL_GetError();
		if (err == NULL || err[0] == '\0') {
			err = "unknown error";
		}
		IInstance::log(L_ERROR, M_BASE, "Couldn't open audio: %s", err);
	}
	else
	{
		myLastAudioSample = 0;
	}

	// getTime returns the time since this app started, in seconds. 
	myLastAudioTime = Basic::getTime();
	myInitialAudioTime = myLastAudioTime;

	SDL_PauseAudio(0);
}

AudioManager::~AudioManager()
{
	SDL_CloseAudio();
}

void
AudioManager::audioCallback(void *userdata, Uint8 *stream, int len)
{
	((AudioManager*) userdata)->myLastAudioSample += len/4;
	((AudioManager*) userdata)->myLastAudioTime = Basic::getTime();
}

double
AudioManager::getCurrentTime() const
{
	if (myIsFreezeTime) {
		return 1;
	}

	return ((myLastAudioSample < 0) ? 0 : (myLastAudioSample / (double) myAudioSpec.freq)) + 
									(Basic::getTime() - myLastAudioTime) + myInitialAudioTime;
}

