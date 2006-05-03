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

#include "EmmaRenderable2DText.h"
#include "EmmaAggRenderManager.h"
#include "EmmaIInstance.h"
#include "FusionIEngine.h"
#include "FusionIObject.h"
#include "FusionValue.h"

using namespace Emma;
using namespace Fusion;

struct font_type
{
    const agg::int8u* font;
    const char* name;
} gFonts[] = 
{
    { agg::gse4x6,                  "gse4x6"               },
    { agg::gse4x8,                  "gse4x8"               },
    { agg::gse5x7,                  "gse5x7"               },
    { agg::gse5x9,                  "gse5x9"               },
    { agg::gse6x9,                  "gse6x9"               },
    { agg::gse6x12,                 "gse6x12"              },
    { agg::gse7x11,                 "gse7x11"              },
    { agg::gse7x11_bold,            "gse7x11_bold"         },
    { agg::gse7x15,                 "gse7x15"              },
    { agg::gse7x15_bold,            "gse7x15_bold"         },
    { agg::gse8x16,                 "gse8x16"              },
    { agg::gse8x16_bold,            "gse8x16_bold"         },
    { agg::mcs11_prop,              "mcs11_prop"           },
    { agg::mcs11_prop_condensed,    "mcs11_prop_condensed" },
    { agg::mcs12_prop,              "mcs12_prop"           },
    { agg::mcs13_prop,              "mcs13_prop"           },
    { agg::mcs5x10_mono,            "mcs5x10_mono"         },
    { agg::mcs5x11_mono,            "mcs5x11_mono"         },
    { agg::mcs6x10_mono,            "mcs6x10_mono"         },
    { agg::mcs6x11_mono,            "mcs6x11_mono"         },
    { agg::mcs7x12_mono_high,       "mcs7x12_mono_high"    },
    { agg::mcs7x12_mono_low,        "mcs7x12_mono_low"     },
    { agg::verdana12,               "verdana12"            },
    { agg::verdana12_bold,          "verdana12_bold"       },
    { agg::verdana13,               "verdana13"            },
    { agg::verdana13_bold,          "verdana13_bold"       },
    { agg::verdana14,               "verdana14"            },
    { agg::verdana14_bold,          "verdana14_bold"       },
    { agg::verdana16,               "verdana16"            },
    { agg::verdana16_bold,          "verdana16_bold"       },
    { agg::verdana17,               "verdana17"            },
    { agg::verdana17_bold,          "verdana17_bold"       },
    { agg::verdana18,               "verdana18"            },
    { agg::verdana18_bold,          "verdana18_bold"       },
    0, 0
};

Renderable2DText::Renderable2DText(IObject* i,RenderableType t, IRenderable* p) : 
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

Renderable2DText::~Renderable2DText()
{
}

ResultType
Renderable2DText::initialize()
{
	return OK;
}

ResultType
Renderable2DText::finalize()
{
	delete this;
	return OK;
}

ResultType	
Renderable2DText::beginFieldFiring(const char* property, const Fusion::Value& value)
{

	return OK;
}


ResultType	
Renderable2DText::processAssets(IRenderManager2D*)
{
	// needed so that bufferWidth and bufferHeight are updated in the text2D object
	// which will be used by the material object to set its texture size
	_computeMetrics();
	return OK;
}

void 
Renderable2DText::_computeMetrics()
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
Renderable2DText::update(uint8_t* buffer)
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

	glyph.font( gFonts[myFontIndex].font );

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
Renderable2DText::_setFontIndexFromField()
{
	uint32_t fontIndex=0;

	while ( 0 != gFonts[fontIndex].font )
	{
		if ( gFonts[fontIndex].name == myFont )
		{
			break;
		}
		fontIndex++;
	}
	if ( 0 == gFonts[fontIndex].font )
	{
		// couldn't find, just set to default
		fontIndex = 33;
		IInstance::log(L_WARNING,M_RENDER2D, "Text2D : could not find font \"%s\", using default font \"%s\"",myFont, gFonts[fontIndex].font);
	}
	myFontIndex = fontIndex;
}

double 
Renderable2DText::getSetWidth(const String&s)
{
	// update fontIndex, etc
	_computeMetrics();

	glyph_gen		glyph(gFonts[myFontIndex].font);
	return glyph.width( s.c_str() );
}


void 
Renderable2DText::_computeWidthAndHeight()
{
	// if there is no \n and
	// maxWidth is not set
	// proceed as normal

	// clean up any previous values
	mySetWidth = mySetHeight = 0.0;
	myStringParts.clear();

	glyph_gen	glyph(gFonts[myFontIndex].font);

	int32_t newLinePos = myString.first('\n');
	
	if ( -1 == newLinePos && -1 == myMaxWidth )
	{
		mySetWidth  = glyph.width(myString.c_str());
		mySetHeight = glyph.height();
		return;
	}

	// else divide the string into parts depending on newlines and maxWidth
	
	// first process the newlines
	uint32_t index = 0;
	if ( -1 != newLinePos )
	{
		String s = myString;
		myStringParts.append( s.getSubString(0,newLinePos-1) );
		s = s.getSubString(newLinePos+1, s.getLength() );
		while ( -1 != ( newLinePos = s.first('\n') ) )
		{
			myStringParts.append( s.getSubString(0,newLinePos-1) );
			s = s.getSubString(newLinePos+1, s.getLength() );
		}
		// and add the remaining part
		myStringParts.append( s );
	}

	// process max width
	if ( -1 != myMaxWidth )
	{
		// if any of these strings is longer than maxWidth
		// find a good breaking point
		// and break it into two
		if ( 0 == myStringParts.getNum() )
		{
			// we may need to break, put it into the parts vector
			myStringParts.append(myString);
		}

		// note that myStringParts.getNum() may grow while in the for-loop
		for ( uint32_t c=0; c<myStringParts.getNum(); c++ )
		{
			if ( myMaxWidth < glyph.width(myStringParts[c].c_str()) )
			{
				// need to break line
				// look for a space to break
				String		t = myStringParts[c];
				String		remainingPart;
				int32_t			index = t.last(' ');

				while ( -1 != index && (myMaxWidth < glyph.width( t.getSubString(0,index-1).c_str() )) )
				{
					t = t.getSubString(0,index-1);
					index = t.last(' ');
				}
				if ( -1 != index )
				{
					t = t.getSubString(0,index-1);
					remainingPart = myStringParts[c].getSubString( t.getLength()+1, -1 );
				}
				else
				{
					index = t.getLength();
					// cut the word, no appropriate space was found
					while ( (myMaxWidth < glyph.width( t.getSubString(0,--index).c_str() )) )
					{
						t = t.getSubString(0,index);
					}
					t = t.getSubString(0,index);
					remainingPart = myStringParts[c].getSubString( t.getLength(), -1 );
				}

				// set this entry to the shortened text
				myStringParts[c] = t;

				// set the next entry to the rest of this text
				if ( remainingPart.getLength() > 0 )
				{
					myStringParts.insert(c+1,remainingPart);
				}
			}
		}
	}

	// now compute the width and height of the total buffer
	if ( 0 == myStringParts.getNum() )
	{
		mySetWidth  = glyph.width(myString.c_str());
		myFirstLineHeight = mySetHeight = glyph.height();
		return;
	}

	double w=0,h=0;
	for ( uint32_t c=0; c<myStringParts.getNum(); c++ )
	{
		w  = glyph.width(myStringParts[c].c_str());
		h = glyph.height();

		if ( 0 == c )
		{
			myFirstLineHeight = h - glyph.base_line();
		}

		if ( w > mySetWidth )
		{
			mySetWidth = w;
		}
		if ( -1 != myMaxHeight && mySetHeight + h > myMaxHeight )
		{
			// delete the rest of this array
			myStringParts.removeIndex(c, myStringParts.getNum()-c);
			break;
		}
		else
		{
			mySetHeight += h;
		}
	}
}

double Renderable2DText::getVerticalAlignmentOffset()
{
	// return the offset for baseline alignment, in pixels
	// whole height is mySetHeight
	// for the bottom of the first line to be at offset 0,
	// we should shift the text mesh down
	// text mesh is 1.0 units
	//mySetHeight ( with the 8 pixels padding )
	//myFirstLineHeight
	
	uint32_t num = myStringParts.getNum();
	if ( 0 == num )
	{
		return 0;
	}
	else
	{
		// return offset such that baseline of first line is aligned with 0
		//return -((1.0f/(float)num)*( ((float)num)/2.0f - 1.0f ) );
		return myFirstLineHeight;
	}
}
