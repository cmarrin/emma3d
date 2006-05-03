/// \file
///
/// This file is part of RakNet Copyright 2003 Kevin Jenkins.
///
/// Usage of Raknet is subject to the appropriate licence agreement.
/// "Shareware" Licensees with Rakkarsoft LLC are subject to the
/// shareware license found at
/// http://www.rakkarsoft.com/shareWareLicense.html
/// "Commercial" Licensees are subject to the commercial license found at
/// http://www.rakkarsoft.com/sourceCodeLicense.html
/// Custom license users are subject to the terms therein.
/// All other users are subject to the GNU General Public
/// License as published by the Free
/// Software Foundation; either version 2 of the License, or (at your
/// option) any later version.

#include "MessageHandlerInterface.h"

#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnAttach(RakPeerInterface *peer)
{
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnUpdate(RakPeerInterface *peer)
{
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
bool MessageHandlerInterface::OnReceive(RakPeerInterface *peer, Packet *packet)
{
	return false;
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnDisconnect(RakPeerInterface *peer)
{
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
bool MessageHandlerInterface::PropagateToGame(Packet *packet) const
{
	return true;
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnDirectSocketSend(const char *data, const unsigned bitsUsed, PlayerID remoteSystemID)
{
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnDirectSocketReceive(const char *data, const unsigned bitsUsed, PlayerID remoteSystemID)
{
}
#pragma warning( disable : 4100 ) // warning C4100: <variable name> : unreferenced formal parameter
void MessageHandlerInterface::OnInternalPacket(InternalPacket *internalPacket, unsigned frameNumber, PlayerID remoteSystemID, unsigned time, bool isSend)
{
}
