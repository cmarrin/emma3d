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

namespace Emma {
	
	#ifdef CDK
	/// BackgroundInline provides a skybox, a skyplane or a skydome.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// BackgroundInline {
	///		field	MFString		url  [ ]	// "skybox.material"
    ///		field	SFString		name ""		// "Demos/Skybox"
    ///		field	SFString		type ""		// "SKYBOX", "SKYPLANE", "SKYDOME", "IMAGE"
	/// }
	/// @endcode
	///
	/// @param url specifies the name of .material file that contains the named material for the background
	/// Default value: [ ]
	/// @param name holds the name of the material to be used for the background.
	/// animation. For example, position = 1 means this animation is 1 second away from the starting position.
	/// Default value: 0.0
	/// @param type specifies the type of the background node.
	///	Possible values are: 
	/// "SKYBOX" : A 6-sided box at constant distance from the camera representing the sky. It is specified
	/// using an Ogre .material file, see examples.
	/// "SKYPLANE" : A plane at constant distance from the camera representing the sky. It is specified
	/// using an Ogre .material file, see examples.
	/// "SKYDOME" : A sky dome is actually formed by 5 sides of a cube, but with texture coordinates 
	/// generated such that the surface appears curved like a dome. It is specified
	/// using an Ogre .material file, see examples.
	/// "IMAGE" : An image file specified in the 'name' field displayed as a 2D background. The aspect ratio
	/// of the image is kept constant, and it is scaled to fill the window completely.
	/// Default value: ""
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// BackgroundInline provides a skybox, a skyplane or a skydome.
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 7/2/2005
	#endif // SDK


	class BackgroundInline : public Node {
	public:
		BackgroundInline() : myRenderable(NULL) { }
		virtual ~BackgroundInline()
		{ 
			if (myRenderable)
			{ 
				myRenderable->finalize(); 
				myRenderable=NULL; 
			}
		}

		DECLARE_CLASS(BackgroundInline, Node);
		
		virtual Fusion::ResultType	initialize();

		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);

		void				postProcess(IRenderable*);

	protected:
		IRenderable*		myRenderable;		
	private:
	};
}