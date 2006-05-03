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
#include "EmmaEvent.h"
#include "EmmaEventHandler.h"
#include "EmmaMesh.h"
#include "EmmaIRenderable2D.h"

namespace Emma {
	
	// <td width="30%">float getSetWidth(String s)</td>
	// <td width="70%">returns the width of the Text2d in local coordinates
	
	#ifdef CDK
	/// Text2D represents 2D, screen-aligned text.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// Text2D {
	///		field	SFString	string		""
	///		field	SFColor4f	color		Color.white
	///		field	SFString	alignment	"CENTER"
	///		field	SFString	font		"verdana12"
	///		field	SFInt32		width		-1
	///		field	SFInt32		height		-1
	///		field	SFInt32		maxWidth	-1
	///		field	SFInt32		maxHeight	-1
	///		field	SFBoolean	horizontal	true	// not implemented in V0.5
	/// }
	/// @endcode
	/// </p>
	/// @param string specifies the string to be displayed.  Default value: ""
	/// @param color specifies the color of the text to be displayed.  Default value: Color.white
	/// @param alignment specifies the horizontal adjustment of text, in relation to the origin
	/// in the local coordinate system.  Possible values are: "LEFT", "CENTER", or "RIGHT".
	/// Default value: "CENTER"
	/// @param verticalAlignment specifies the vertical adjustment of text, in relation to the origin
	/// in the local coordinate system.  Possible values are: 
	/// TOP aligns the CAPHEIGHT of the top line of text at translation.y
    /// BASELINE aligns the BASELINE of the first line of text at translation.y
    /// CENTER    centers the vertical height of the text block at translation.y
    /// BOTTOM   aligns the DESCENDER of the bottom line of text at translation.y
	/// Default value: "BASELINE"
	/// @param font specifies the predefined screen font for the text.  A table listing the predefined
	/// screen font names available is provided below.  Default value: "verdana12"
	/// @param width can be specified to scale the text to fit a desired width.  A flag value of -1
	/// indicates that the text should be displayed at its typeset width, without distortion.
	/// Default value: -1
	/// @param height can be specified to scale the text to fit a desired height.  A flag value of -1
	/// indicates that the text should be displayed at its typeset height, without distortion.
	/// Default value: -1
	/// @param maxWidth can be specified to break the string into multiple lines if it is more
	///	than maxWidth long. A flag value of -1 indicates that the text should be displayed 
	///	as a single line.
	/// Default value: -1
	/// @param maxHeight can be specified to specify maximum height for a text item. If text is multiline and
	/// and exceeds this limit, it is cut off. A flag value of -1 indicates that the text should be displayed 
	///	at its normal height.
	/// Default value: -1
	/// </p>
	/// <p>
	/// <b>Functions:</b>
	/// <table border="0" width="100%">
	/// <tr VALIGN=TOP> <td>getSetWidth(string)</td><td>returns the width of the Text2d
	/// in world coordinates for the given string argument.  For example: getSetWidth("Emma") returns 0.98
	/// for a given Text2D node, which means the setwidth of this text in the local world coordinate
	/// space will be 0.98 units wide.  This function can be used to elide a string to fit a predetermined
	/// world-coordinate length.
	/// </td></tr>
	/// </table>
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	/// <p>
	/// Predefined screen font names include:
	/// <p><table border="0">
	/// <tr><td>"gse4x6"</td><td> </td></tr>
	/// <tr><td>"gse4x8"</td><td> </td></tr>
	/// <tr><td>"gse5x7"</td><td> </td></tr>
	/// <tr><td>"gse5x9"</td><td> </td></tr>
	/// <tr><td>"gse6x9"</td><td> </td></tr>
	/// <tr><td>"gse6x12"</td><td> </td></tr>
	/// <tr><td>"gse7x11"</td><td> </td></tr>
	/// <tr><td>"gse7x11_bold"</td><td> </td></tr>
	/// <tr><td>"gse7x15"</td><td> </td></tr>
	/// <tr><td>"gse7x15_bold"</td><td> </td></tr>
	/// <tr><td>"gse8x16"</td><td> </td></tr>
	/// <tr><td>"gse8x16_bold"</td><td> </td></tr>
	/// <tr><td>"mcs11_prop"</td><td> </td></tr>
	/// <tr><td>"mcs11_prop_condensed"</td><td> </td></tr>
	/// <tr><td>"mcs12_prop"</td><td> </td></tr>
	/// <tr><td>"mcs13_prop"</td><td> </td></tr>
	/// <tr><td>"mcs5x10_mono"</td><td> </td></tr>
	/// <tr><td>"mcs5x11_mono"</td><td> </td></tr>
	/// <tr><td>"mcs6x10_mono"</td><td> </td></tr>
	/// <tr><td>"mcs6x11_mono"</td><td> </td></tr>
	/// <tr><td>"mcs7x12_mono_high"</td><td> </td></tr>
	/// <tr><td>"mcs7x12_mono_low"</td><td> </td></tr>
	/// <tr><td>"verdana12"</td><td> </td></tr>
	/// <tr><td>"verdana12_bold"</td><td> </td></tr>
	/// <tr><td>"verdana13"</td><td> </td></tr>
	/// <tr><td>"verdana13_bold"</td><td> </td></tr>
	/// <tr><td>"verdana14"</td><td> </td></tr>
	/// <tr><td>"verdana14_bold"</td><td> </td></tr>
	/// <tr><td>"verdana16"</td><td> </td></tr>
	/// <tr><td>"verdana16_bold"</td><td> </td></tr>
	/// <tr><td>"verdana17"</td><td> </td></tr>
	/// <tr><td>"verdana17_bold"</td><td> </td></tr>
	/// <tr><td>"verdana18"</td><td> </td></tr>
	/// <tr><td>"verdana18_bold"</td><td> </td></tr>
	#endif //CDK

	#ifdef SDK
	/// Text2D represents 2D, screen-aligned text.
	/// @remarks Base class Mesh
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class Text2D : public Mesh, public EventHandler {
	public:
		Text2D() : 
			myRenderable2D(NULL), 
			myIsPixelOriginValid(false),
			myRenderableMaterial(NULL),
			mybUpdateRenderableVertices(true),
			mybUpdateTextBuffer(true),
			myParent(NULL)
		{ 
		}

		virtual ~Text2D() 
		{ 
			_cleanup();
		}

		DECLARE_CLASS(Text2D, Mesh);
		
		virtual Fusion::ResultType	initialize();

		virtual void				preRender()		{ _initialize(); }

		virtual Fusion::ResultType	endFieldFiring(const char* property, const Fusion::Value& value);
		virtual void				setParent(IParent*);

		// text2d overrides this from mesh and returns true
		// text2d has its own material, so do not use the default material ( to use vertex colors )
		virtual	bool				useResourceGroupMaterialName() { return false; }

		// needed for type setting
		double						getSetWidth(const Fusion::String&);

		// needed for window resizing
		void						reloadTexture();

		// this implements EventHandler
		virtual bool				handleEvent(const Event& event);
		// end EventHandler

	private:
		bool						_initialize();
		void						_cleanup();
		// this is used internally and also when the window resizes
		// ogre calls us to reload the texture, and this calls agg to re-render the text
		// into the buffer
		void						_updateTextBuffer();

		Fusion::Vec3f				localToScreen(const Fusion::Vec3f& localPos);
		Fusion::Vec3f				screenToLocal(const Fusion::Vec3f& screenPos);

		IRenderable2D*				myRenderable2D;
		IRenderable*				myRenderableMaterial;
		bool						mybUpdateRenderableVertices;
		bool						mybUpdateTextBuffer;
		bool						myIsPixelOriginValid;
		Fusion::Vec3f				myPixelOrigin;
		IParent*					myParent;
	};
}
