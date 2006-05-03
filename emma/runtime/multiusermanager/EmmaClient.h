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
#include "EmmaNode.h"
#include "EmmaIRenderable.h"

#include "RakClientInterface.h"
#include "RakNetworkFactory.h"

namespace Emma {
	
	#ifdef CDK
	/// Client - connects the local scene to an Emma server.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Client {
	///		field	SFBoolean		enabled		true
	///		field	SFString		loginServer "emma3d.org/servers.php"
	///		field	MFString		server		""
	/// }
	/// @endcode
	///
	/// @param enabled specifies if the client is on or off.
	/// Default value: true
	/// @param loginServer specifies the url of the login server.
	/// By default this is "emma3d.org/servers.php"
	/// but you can override this and use your own login server.
	/// the protocol for login is as follows:
	/// "emma3d.org/servers.php?add" : adds the server to the list of available servers
	/// "emma3d.org/servers.php"     : returns the list of available servers
	/// Default value: "emma3d.org/servers.php"
	/// @param server specifies the url's of the Emma servers.
	/// Client tries to connect to the servers in this list and stops when a connection is established with one of them.
	/// Default value: ""
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Client - connects the local scene to an Emma server.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 3/6/2006
	#endif // SDK


	class Client : public Node {
	public:
		Client();
		virtual ~Client();

		DECLARE_CLASS(Client, Node);
		
		virtual Fusion::ResultType	initialize();

	protected:
	private:
		RakClientInterface *mypClient;
	};
}