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
