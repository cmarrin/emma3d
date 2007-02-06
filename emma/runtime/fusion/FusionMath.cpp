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

#include "FusionMath.h"
#include "FusionArgs.h"
#include "FusionValue.h"

using namespace Fusion;

ResultType
Math::initializeClass()
{
	registerStaticFunction("abs", &Math::abs);
	registerStaticFunction("acos", &Math::acos);
	registerStaticFunction("asin", &Math::asin);
	registerStaticFunction("atan", &Math::atan);
	registerStaticFunction("atan2", &Math::atan2);
	registerStaticFunction("ceil", &Math::ceil);
	registerStaticFunction("cos", &Math::cos);
	registerStaticFunction("exp", &Math::exp);
	registerStaticFunction("floor", &Math::floor);
	registerStaticFunction("log", &Math::log);
	registerStaticFunction("max", &Math::max);
	registerStaticFunction("min", &Math::min);
	registerStaticFunction("pow", &Math::pow);
	registerStaticFunction("random", &Math::random);
	registerStaticFunction("round", &Math::round);
	registerStaticFunction("sin", &Math::sin);
	registerStaticFunction("sqrt", &Math::sqrt);
	registerStaticFunction("tan", &Math::tan);

	setProperty("E", Value(2.7182818284590452354));
	setProperty("LN10", Value(2.302585092994046));
	setProperty("LN2", Value(0.6931471805599453));
	setProperty("LOG2E", Value(1.4426950408889634));
	setProperty("LOG10E", Value(0.4342944819032518));
	setProperty("PI", Value(3.1415926535897932));
	setProperty("SQRT1_2", Value(0.7071067811865476));
	setProperty("SQRT2", Value(1.4142135623730951));
	
	return OK;
}

ResultType
Math::finalizeClass()
{
	return OK;
}

double
Math::abs(double x)
{
	return ::fabs(x);
}

double
Math::acos(double x)
{
	return ::acos(x);
}


double
Math::asin(double x)
{
	return ::asin(x);
}


double
Math::atan(double x)
{
	return ::atan(x);
}


double
Math::atan2(double y, double x)
{
	return ::atan2(y,x);
}


double
Math::ceil(double x)
{
	return ::ceil(x);
}


double
Math::cos(double x)
{
	return ::cos(x);
}


double
Math::exp(double x)
{
	return ::exp(x);
}


double
Math::floor(double x)
{
	return ::floor(x);
}


double
Math::log(double x)
{
	return ::log(x);
}


int
Math::max(Args& args)
{
	// TODO: CFM - need to implement
	args.clear();
	return 0;
}


int
Math::min(Args& args)
{
	// TODO: CFM - need to implement
	args.clear();
	return 0;
}


double
Math::pow(double x, double y)
{
	return ::pow(x,y);
}


double
Math::random()
{
	return (double) ::rand()/ (double) RAND_MAX;
}


double
Math::round(double x)
{
	double c = ::ceil(x);
	double f = ::floor(x);
	return (x-f < c-x) ? f : c;
}


double
Math::sin(double x)
{
	return ::sin(x);
}


double
Math::sqrt(double x)
{
	return ::sqrt(x);
}


double
Math::tan(double x)
{
	return ::tan(x);
}


