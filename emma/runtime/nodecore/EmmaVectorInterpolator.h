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
#include "EmmaVectorInterpolatorNode.h"

namespace Emma {

	#ifdef CDK
	/// VectorInterpolator takes in a fraction value which it applies
	/// to the keys and keyValues to produce a set of output values
	/// interpolated according to type.
	/// <p>
	/// <b>Authoring Interface:</b>
	/// @code
	/// VectorInterpolator {
	/// 		// from VectorInterpolatorNode
	/// 	field MFFloat	key			[ ]
	/// 	field MFFloat	keyValue	[ ]
	/// 	field SFString	type		"LINEAR"
	///	
	/// 	field SFFloat	fraction	0
	///	
	/// 	eventOut MFFloat value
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
	/// @param fraction is the value used to compute the interpolation. For each 
	/// fraction input, a set of values is output.
	/// Default value: 0
	/// @param value is the set of output values emitted when a fraction is received.
	///
	/// <p>
	/// <b>Functionality:</b>
	/// </p>
	/// <p>
	/// XXX
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// VectorInterpolator takes in a fraction value which it applies
	/// to the keys and keyValues to produce a set of output values
	/// interpolated according to type.
	/// @remarks Base class VectorInterpolatorNode
	/// @author Chris Marrin @date 9/1/2005
	#endif // SDK

	class VectorInterpolator : public VectorInterpolatorNode {
	public:
		VectorInterpolator();
		virtual ~VectorInterpolator();

		DECLARE_CLASS(VectorInterpolator, VectorInterpolatorNode);
		
		virtual void		eventsProcessed();
		virtual Fusion::ResultType		endFieldFiring(const char* property, const Fusion::Value& value);

	protected:

	private:
	};
}