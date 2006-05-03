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

	class Camera;
	class Fusion::Rotation;
	class Fusion::Vec2f;

	/**
	 * The Examine Navigator implements the Examine Navigation Model Object as
	 * defined by ref(3DNavAPI).
	 */
	class ExamineNavigator : public NavigatorNode {
		
	public:
		ExamineNavigator();
		virtual ~ExamineNavigator();

		DECLARE_CLASS(ExamineNavigator, NavigatorNode);
		
		/**
		 * Rotate the camera around an arbitrary axis
		 */
		void	    rotateCamera(const Fusion::Rotation &rot);

		/**
		 * Rotate camera based on virtual trackball.  The 2-vector given should
		 * be in normalized window coordinates.
		 */
		void	    trackballRotateCamera(const Fusion::Vec2f &);

		/**
		 * Dolly camera forward and back by the given amount (world space)
		 */
		void	    dollyCamera( float );
		
		/**
		 * Call this when you want to start rotation on the trackball
		 */
		void		startTrackball();
		
		/**
		 * Call this right before you want to begin spin animation (for
		 * instance, right when you start a timer that is going to call
		 * doSpin()
		 */
 		void	    startSpinning();

		/**
		 * Call this when you are done with spin animation
		 */
 		void	    stopSpinning();

		/**
		 * Call this every time you want a spin increment to happen.
		 * Typically, you will do this as a Timer callback or, in Emma:
		 *    
		 *    Timer {
		 *        time DO { Nav:doSpin(); }
		 *    }
		 */
		void		doSpin();
		
	private:

		SphereSheetProjector	sphereSheet;
		
		// Stuff for animation
		Fusion::Rotation	    *pRotBuffer;
		int						iRotBufferFirst, iRotBufferLast;
		Fusion::Rotation		averageRotation;
		bool					fComputeAverage;
		bool					fAnimating;

	};
	
}
