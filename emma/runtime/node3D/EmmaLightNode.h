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
#include "EmmaChildNode.h"
#include "EmmaIRenderable.h"

namespace Emma {
	
	#ifdef CDK
	/// LightNode is the abstract class for lighting, from which all light types are derived.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// LightNode {
	/// 	field	SFBoolean	on				true
	/// 	field	SFColor3f	color			white
	/// 	field	SFColor3f	specularColor	white
	/// }
	/// @endcode
	///
	/// @param on specifies whether geometry will be illuminated from this source.
	/// Default value: true
	/// @param color specifies the spectral color properties of the direct light emission.
	/// Default value: white
	/// @param specularColor specifies the spectral color properties of the specular illumination component.
	/// Default value: white
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Light is the abstract class for lighting, from which all light types are derived.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/7/2005
	#endif // SDK

	class LightNode : public ChildNode {
	protected:
		LightNode() : myRenderable(NULL) { }
		virtual ~LightNode()
		{ 
			if (myRenderable)
			{ 
				myRenderable->finalize(); 
				myRenderable=NULL; 
			}
		}

	public:

		DECLARE_CLASS(LightNode, ChildNode);
		
		virtual void		setParent(IParent* parent);

	protected:
		IRenderable*		myRenderable;
	private:
	};
}