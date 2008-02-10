/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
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


