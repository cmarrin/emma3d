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

namespace Emma {
	
	#ifdef CDK
	/// Texture presents the mapping of a pixel surface onto geometry.
	/// <b>Authoring Interface:</b>
	/// @code
	/// Texture {
	/// 	      // from TextureNode - not implemented yet
    ///  field SFSurfaceNode surface NULL
    ///  field SFBoolean     repeatS          true
    ///  field SFBoolean     repeatT          true
    ///  field SFString      pixelFilter      "LINEAR"
    ///  field SFString      mipmapFilter     "LINEAR"
    ///  field SFFloat       mipmapLODBias    0.0
	/// 
    ///  field SFString      colorFunction    "MODULATE"
	///											"REPLACE" 		Replace all colour with texture with no adjustment.
	///											"ADD" 			Add colour components together.
	///											"MODULATE" 		Multiply colour components together.
	///											"ALPHA_BLEND" 	Blend based on texture alpha.
	///
    ///  field MFString      colorSource      [ "INPUT", "TEXTURE" ]
    ///  field MFString      colorOperand     [ "COLOR", "COLOR" ]
    ///  field SFString      alphaFunction    "MODULATE"
    ///  field MFString      alphaSource      [ "INPUT", "TEXTURE" ]
    ///  field MFString      alphaOperand     [ "ALPHA", "ALPHA" ]
	///  field SFBoolean	 decal			  false
	///
    ///  field SFTextureTransform textureTransform NULL
	/// }
	/// @endcode
	///
	/// @param ambientColor specifies a Texture's ambient color.
	/// Default value: 0.2 0.2 0.2 1.0
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// Texture presents the mapping of a pixel surface onto geometry.
	/// <p>
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class Texture : public Node {
	public:
		Texture() : myParent(NULL) { }
		virtual ~Texture() { }

		DECLARE_CLASS(Texture, Node);
		
		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	childFieldFired(Node* node, const char* property, const Fusion::Value& value);
		virtual void				setParent(Node*);

	private:
		Node*	myParent;
	};
}