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

#include "EmmaRenderable2DSvg.h"
#include "EmmaAggRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIEngine.h"
#include "FusionIObject.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

Renderable2DSvg::Renderable2DSvg(IObject* i,RenderableType t, IRenderable* p) : 
myObject(i), 
myType(t),
myParent(p),
myColor(1,1,1,1),
myFontIndex(0),
mySetWidth(0.0),
mySetHeight(0.0),
mySetAdjustedWidth(0.0),
myMaxWidth(-1),
myMaxHeight(-1),
myFirstLineHeight(0)
{
}

Renderable2DSvg::~Renderable2DSvg()
{
}

ResultType
Renderable2DSvg::initialize()
{
	return OK;
}

ResultType
Renderable2DSvg::finalize()
{
	delete this;
	return OK;
}

ResultType	
Renderable2DSvg::beginFieldFiring(const char* property, const Fusion::Value& value)
{

	return OK;
}


ResultType	
Renderable2DSvg::processAssets(IRenderManager2D*)
{
	// needed so that bufferWidth and bufferHeight are updated in the text2D object
	// which will be used by the material object to set its texture size
	_computeMetrics();
	return OK;
}

void 
Renderable2DSvg::_computeMetrics()
{
	// update the values
	Value value;
	if ( OK == myObject->getProperty("string",value) )
	{
		myString = String(value.getString());
	}
	if ( OK == myObject->getProperty("font",value) )
	{
		myFont = String(value.getString());
	}
	if ( OK == myObject->getProperty("color",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		value.getValue(myColor);
	}
	if ( OK == myObject->getProperty("maxWidth",value) )
	{
		myMaxWidth = value.getInt32();
	}
	if ( OK == myObject->getProperty("maxHeight",value) )
	{
		myMaxHeight = value.getInt32();
	}


	// set font
	_setFontIndexFromField();

	_computeWidthAndHeight();

	if ( 0 == mySetWidth || 0 == mySetHeight || 0 == myMaxWidth || 0 == myMaxHeight )
	{
		// this might have changed dynamically, set the field accordingly anyway
		myObject->setProperty("bufferWidth",-1);
		myObject->setProperty("bufferHeight",-1);
		return;
	}

	mySetWidth += 2; // padding around the font

	// agg tells us font height is 18, but then tries to render between y=5 and y=22...
	// so adjust the texture buffer
	mySetHeight+= 8;

	// make sure mySetWidth is power of 2.
	mySetAdjustedWidth = mySetWidth;
	if ( ((int)mySetAdjustedWidth & ((int)mySetAdjustedWidth - 1)) != 0 )
	{
		int i=1;
		while ( i < mySetAdjustedWidth )
		{
			i *=2;
		}
		mySetAdjustedWidth = i;
	}
	myObject->setProperty("bufferWidth",mySetWidth);
	myObject->setProperty("bufferHeight",mySetHeight);
}

ResultType
Renderable2DSvg::update(uint8_t* buffer)
{
	_computeMetrics();

	// update the values
	Value value;
	if ( OK == myObject->getProperty("string",value) )
	{
		myString = String(value.getString());
	}
	if ( OK == myObject->getProperty("font",value) )
	{
		myFont = String(value.getString());
	}
	if ( OK == myObject->getProperty("color",value) )
	{
		assert(value.getType()==Value::T_USERDATA);
		value.getValue(myColor);
	}
	String alignment = "CENTER";
	if ( OK == myObject->getProperty("alignment",value) )
	{
		alignment = String(value.getString());
	}
	// set font
	_setFontIndexFromField();

	// width, height and stride ( number of bytes for each row, usually width*4
	agg::rendering_buffer		renderBuffer(buffer,(int)mySetAdjustedWidth,(int)mySetHeight, (int)mySetAdjustedWidth*4);

	glyph_gen					glyph(0);
    pixfmt						pixf(renderBuffer);
    ren_base					renBase(pixf);

	// black and fully transparent
	renBase.clear(agg::rgba(myColor[0],myColor[1],myColor[2],0));
	//renBase.clear(agg::rgba(0,0,1,0));

    agg::renderer_raster_htext_solid<ren_base, glyph_gen> rt(renBase, glyph);

	// set color
    rt.color(agg::rgba(myColor[0],myColor[1],myColor[2],myColor[3]));

	//glyph.font( gFonts[myFontIndex].font );

	if ( 0 == myStringParts.getNum() )
	{
		rt.render_text(1, mySetHeight-4, myString.c_str(), true);
	}
	else
	{
		uint32_t numStrings = myStringParts.getNum();
		for ( uint32_t c=0; c<numStrings; c++ )
		{
			// find the right alignment
			double x = 1;
			double w  = glyph.width(myStringParts[c].c_str());
			if ( alignment == "CENTER" )
			{
				x = ( mySetWidth -2.0 - w )/2.0 +1;
			}
			else if ( alignment == "RIGHT" )
			{
				x = ( mySetWidth - w ) + 1.0;
			}

			rt.render_text(x, mySetHeight-4 - (numStrings-c-1)*glyph.height(), myStringParts[c].c_str(), true);
		}
	}

	return OK;
}

void
Renderable2DSvg::_setFontIndexFromField()
{
}

double 
Renderable2DSvg::getSetWidth(const String&s)
{
	return 0.0;
}


void 
Renderable2DSvg::_computeWidthAndHeight()
{
}

double Renderable2DSvg::getVerticalAlignmentOffset()
{
	// whole height is mySetHeight
	// for the bottom of the first line to be at offset 0,
	// we should shift the text mesh down
	// text mesh is 1.0 units
	//mySetHeight ( with the 8 pixels padding )
	//myFirstLineHeight
	
	//assert( 0!=mySetHeight);
	//assert( 0!=myFirstLineHeight);

	uint32_t num = myStringParts.getNum();
	if ( 0 == num )
	{
		return 0.5f;
	}
	else
	{
		// return offset such that baseline of first line is aligned with 0
		//return -((1.0f/(float)num)*( ((float)num)/2.0f - 1.0f ) );
		return -( ( mySetHeight/2.0 - ( 4 + myFirstLineHeight ) )/ mySetHeight );
	}
}
