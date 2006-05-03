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
#include "FusionBasic.h"
#include "EmmaIRenderManager2D.h"
#include "EmmaIRenderable2D.h"
#include "FusionString.h"
#include "FusionColor4f.h"

#include "agg_basics.h"
#include "agg_rendering_buffer.h"
#include "agg_renderer_base.h"
#include "agg_renderer_raster_text.h"
#include "agg_embedded_raster_fonts.h"
#include "agg_pixfmt_rgba.h"
#include "agg_glyph_raster_bin.h"

namespace Emma {

	/** RenderObject implements IRenderObject
	*/
    typedef agg::pixfmt_bgra32						pixfmt;
    typedef agg::renderer_base<pixfmt>				ren_base;
    typedef agg::glyph_raster_bin<agg::rgba8>		glyph_gen;


	class Renderable2DText : public IRenderable2D
	{
	public :
	
		Renderable2DText(Fusion::IObject*, RenderableType,IRenderable*);
		virtual ~Renderable2DText();

		// These implement IBase
		virtual Fusion::ResultType	initialize();
		virtual Fusion::ResultType	finalize();
		//End IBase
		
		// These implement IRenderable2D
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual Fusion::ResultType	processAssets(IRenderManager2D*);
		virtual Fusion::ResultType  update(uint8_t* buffer);
		virtual double				getSetWidth(const Fusion::String&s);
		virtual double				getVerticalAlignmentOffset();
		virtual void				cleanup() { }
		//End IRenderable2D

		Fusion::IObject*			getIObject() { return myObject; }
		RenderableType				getType()	 { return myType; }

	protected:
		void						_computeMetrics();
		void						_setFontIndexFromField();
		void						_computeWidthAndHeight();

		Fusion::IObject*			myObject;
		RenderableType				myType;
		IRenderable*				myParent;

		Fusion::String			myString;
		Fusion::String			myFont;
		Fusion::Color4f				myColor;

		Fusion::Vector<Fusion::String>	myStringParts;

	private:
		uint32_t					myFontIndex;
		double						mySetWidth;
		double						mySetHeight;
		double						myFirstLineHeight;
		double						mySetAdjustedWidth;
		int32_t						myMaxWidth;
		int32_t						myMaxHeight;
	};

} // end namespace