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
#include "EmmaExtension.h"

namespace Emma {

	#ifdef CDK
	/// TestText presents a simple 2D text rendering exercise.
	/// It presents screen aligned text.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// TestText {
	/// 	field SFString string ""
	/// }
	/// @endcode
	///
	/// @param string specifies the simple text string to be rendered in this test.
	/// Default value: ""
	///
	/// <p>
	/// <b>Derivation:</b>
	/// </p>
	/// <p>
	/// Node <- TestText
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// TestText presents a simple 2D text rendering exercise.
	/// It presents screen aligned text.
	/// @remarks Base class Node
	/// @author Chris Marrin @date 2/23/2005
	#endif // SDK

	class TestText : public Node, public Extension {
	public:
		TestText() { }
		virtual ~TestText() { }

		DECLARE_CLASS(TestText, Node);
		
		virtual bool		fieldFiring(Field* field, Args& args);

	protected:
		void	renderText(const String& s);

	private:
		ULONG_PTR myGdiplusToken;
	};
}