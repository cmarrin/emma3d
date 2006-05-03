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

#include "EmmaVectorInterpolator.h"

using namespace Emma;
using namespace Fusion;

ResultType
VectorInterpolator::initializeClass()
{
	registerField("fraction",	"SFFloat", 0);
	registerField("value",		"MFFloat");

	return OK;
}

ResultType
VectorInterpolator::finalizeClass()
{
	return OK;
}

VectorInterpolator::VectorInterpolator()
{
}

VectorInterpolator::~VectorInterpolator()
{
}

ResultType
VectorInterpolator::endFieldFiring(const char* property, const Fusion::Value& value)
{
	// stack: self,prop,value
	if (strcmp("fraction", property) == 0) {
		// evaluate
		Value vertex;
		getProperty("value", vertex);
		evaluate(vertex, 0, 0, 0, (float) value.getNumber());
		setProperty("value", vertex);
		return OK;
	}

	return VectorInterpolatorNode::endFieldFiring(property, value);
}

void
VectorInterpolator::eventsProcessed()
{
	// this fires when key or keyValue changes. Set the size of value
	VectorInterpolatorNode::eventsProcessed();

	Value vertex;
	getProperty("value", vertex);
	vertex.setProperty("length", getNumValuesPerKey());
}

