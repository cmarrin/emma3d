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

namespace Emma {
	
	#ifdef CDK
	/// VectorInterpolatorNode is the base class for keyframe interpolator
	/// which can be applied to points, normals, colors and rotations
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// VectorInterpolatorNode {
	/// 	field MFFloat	key				[ ]
	/// 	field MFFloat	keyValue		[ ]
	/// 	field SFString	type			"LINEAR"
	/// 	field SFFloat	easeInFraction	0
	/// 	field SFFloat	easeOutFraction	0
	/// }
	/// @endcode
	///
	/// @param key is an array of floats which identifies interpolation keys. Each keyframe
	/// value corresponds to one key.
	/// Default value: [ ]
	/// @param keyValue is an array of floats which contains the keyframe values. Each value
	/// is made up of a sequence of consecutive floats. The number of floats per keyframe
	/// value is determined by keyValue.length / key.length. The number of values returned in
	/// from the evaluate() function is equal to this number.
	/// Default value: [ ]
	/// @param type is string identifying the type of interpolation to be done. Allowed values are:
	/// <table border="0">
	/// <tr VALIGN=TOP><td>"LINEAR"</td><td>Treat each floating point value as an independent
	///            linear interpolation. Mostly for interpolating position.</td></tr>
	/// 
 	/// <tr VALIGN=TOP><td>"SPHERICAL"</td><td>Each set of 4 floats is considered to be a rotation
	///                 value. Do a slerp to interpolate between them.</td></tr>
	/// 
	/// <tr VALIGN=TOP><td>"RGB"</td><td>Each set of 3 floats is considered to be an RGB
	///                 value. Interpolate in HSV space.</td></tr>
	/// 
	/// <tr VALIGN=TOP><td>"RGBA"</td><td>Each set of 4 floats is considered to be an RGBA
	///                 value. Interpolate RGB in HSV space and linearly
	///                 interpolate alpha.</td></tr>
	/// 
	/// <tr VALIGN=TOP><td>"NORMAL"</td><td>Each set of 3 floats is considered to be a normal
 	///                vector. These are converted to quaternion values,
 	///                slerp is used to interpolate and then the result
 	///                is converted back to a normal vector.</td></tr>
	/// 
 	/// <tr VALIGN=TOP><td>"FAST_NORMAL"</td><td>Each set of 3 floats is considered to be a normal
 	///                vector. But instead of doing the precise slerp
 	///                operation, a much faster linear interpolation is
 	///                performed. The result is then normalized. This is
 	///                less accurate than slerp, but for normals animating
 	///                over a small range (like a flag waving) it gives
 	///                good results.</td></tr>
	/// 
	/// <tr VALIGN=TOP><td>"MATRIX2D"</td><td>Each set of 6 floats is consider to be a 2D matrix
 	///                (a 2x2 matrix plus x,y position). The 2x2 matrix
 	///                is decomposed into rotation and scale values which
  	///                are linearly interpolated (the rotation is a single
 	///                 angle value so it can be accurately interpolated
 	///                 in this way) and the position is linearly
 	///                 interpolated.</td></tr>
	/// </table>
	/// Default value: "LINEAR"
	/// @param easeInFraction corresponds to the fraction value at which easing in will be 
	///	complete. Easing takes place between 0 and this value.
	/// Default value: 0
	/// @param easeOutFraction corresponds to the fraction value at which easing out will 
	///	start. Easing takes places between 1-easeOutFraction and 1. 
	/// Default value: 0
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// XXX
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// VectorInterpolatorNode is the base class for keyframe interpolator
	/// which can be applied to points, normals, colors and rotations
	/// @remarks Base class ChildNode
	/// @author Chris Marrin @date 9/1/2005
	#endif // SDK

	class VectorInterpolatorNode : public ChildNode {
	public:
		enum Type { T_LINEAR, T_SPHERICAL, T_RGB, T_RGBA, T_NORMAL, T_FAST_NORMAL, T_MATRIX2D };

		VectorInterpolatorNode() :	myType(T_LINEAR),
									myNumValuesPerKey(-1),
									myLastKeyIndex(-1),
									myKeys(NULL),
									myKeyValues(NULL),
									myNumElementsPerValue(0)		{ }

		virtual ~VectorInterpolatorNode()	{ }

		DECLARE_CLASS(VectorInterpolatorNode, ChildNode);
		
		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value);
		virtual void		eventsProcessed();

		// Main evaluation function. Pass in an object or table where the output values are to be placed.
		// This is assumed to something like an MFFloat, but could also be an MFVec3f or even
		// an Array. Starting at offset elements into this array, interpolated values are placed
		// in the array with stride elements between each set of values. The nelts value is the
		// number of elements per set of values. Nelts can generally be inferred from the type
		// being interpolated. But For color interpolation, the value could be separate floating
		// point RGB or RGBA values or a single 32 bit quantity with a packed color. Nelts
		// determines this. Fraction is the input to the interpolation.
		virtual void		evaluate(Fusion::Value& vertex, int32_t offset, int32_t nelts, int32_t stride, float fraction);

	protected:
		int32_t				getNumValuesPerKey() const	{ return myNumValuesPerKey; }

	private:
		Type		myType;
		int32_t		myNumValuesPerKey;
		int32_t		myLastKeyIndex;
		float*		myKeys;
		float*		myKeyValues;
		int32_t		myNumKeys, myNumKeyValues;
		int32_t		myNumElementsPerValue;

		// easing in parameters
		float		myEaseInFraction;	// point at which ease in finishes
		float		myEaseOutFraction;	// point at which ease out starts
	};
}