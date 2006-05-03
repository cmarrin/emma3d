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

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This uses code extracted from SGI's OpenInventor code, from the file:
// libSoXt/include/Inventor/Xt/viewers/SoXtExaminerViewer.h
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#pragma once

#include "EmmaNavigatorNode.h"	
#include "EmmaPlane.h"
#include "EmmaSphereSheetProjector.h"
	
namespace Emma {

	/**
	 * The Explore Navigator implements the Explore Navigation Model Object as
	 * defined by ref(3DNavAPI).
	 */
	class ExploreNavigator : public NavigatorNode {
		
	public:
		ExploreNavigator();
		virtual ~ExploreNavigator();

		DECLARE_CLASS(ExploreNavigator, NavigatorNode);
		
		// from the ref document
		//Explore.Go.forward(step)   +step = move eyePoint forward [+z], -step = move eyePoint back [-z]
		void forward(float);

		//Explore.Go.sideways(step)  +step = move eyePoint right [+x],   -step = move eyePoint left [-x]
		void sideways(float);

		//Explore.Go.upward(step)    +step = move eyePoint up [+y],      -step = move eyePoint down [-y]
		void upward(float);

		//Explore.Look.tilt(angle)  +angle = look up [+ around x],         -angle = look down [-x]
		void tilt(float);

		//Explore.Look.turn(angle)  +angle = look right [+ around y],      -angle = look left [-y]
		void turn(float);

		//Explore.Look.twist(angle) +angle = twist clockwise [+ around z], -angle = twist counterclockwise [-z]
		void twist(float);

	private:

	};
	
}
