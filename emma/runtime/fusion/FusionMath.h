/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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

#include "Fusion.h"
#include "FusionObject.h"

namespace Fusion {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: Math
//
//  ECMAScript Math object
//
//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// Math provides an ECMAScript-compatible Math object.
	#endif //CDK

	#ifdef SDK
	/// Math provides an ECMAScript-compatible Math object.
	/// @remarks Base class <i>none</i>
	/// @author Chris Marrin @date 3/17/2005
	#endif // SDK

class Math : public Object {
protected:
	Math()			{ }
	virtual ~Math() { }

public:
	DECLARE_CLASS(Math, Object);
	
	static double	abs(double x);
	static double	acos(double x);
	static double	asin(double x);
	static double	atan(double x);
	static double	atan2(double y, double x);
	static double	ceil(double x);
	static double	cos(double x);
	static double	exp(double x);
	static double	floor(double x);
	static double	log(double x);
	static int		max(Args& args);
	static int		min(Args& args);
	static double	pow(double x, double y);
	static double	random();
	static double	round(double x);
	static double	sin(double x);
	static double	sqrt(double x);
	static double	tan(double x);

protected:
private:
};

}
