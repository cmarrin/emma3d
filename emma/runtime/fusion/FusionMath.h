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
	virtual ~Math() { }

public:
	Math(int32_t nargs) : Object(nargs) { }

	DECLARE_CLASS(Math, Object);
	
	double	abs(double x);
	double	acos(double x);
	double	asin(double x);
	double	atan(double x);
	double	atan2(double y, double x);
	double	ceil(double x);
	double	cos(double x);
	double	exp(double x);
	double	floor(double x);
	double	log(double x);
	int		max(Args& args);
	int		min(Args& args);
	double	pow(double x, double y);
	double	random();
	double	round(double x);
	double	sin(double x);
	double	sqrt(double x);
	double	tan(double x);

protected:
private:
};

}
