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

#include "FusionObject.h"

//////////////////////////////////////////////////////////////////////////////
//
//  Class: GradientNode
//
//  base class for gradients
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// GradientNode is the base class for gradients.
#endif //CDK

#ifdef SDK
/// GradientNode is the base class for gradients.
/// @remarks Base class <i>Object</i>
/// @author Chris Marrin @date 4/4/2006
#endif // SDK

class GradientNode : public Fusion::Object
{
protected:
	GradientNode()	{ }
	virtual ~GradientNode()	{ }
	
	virtual Fusion::Value getGradient();
	virtual Fusion::Value getGradientType()	{ return Fusion::String(); }
	
public:
	DECLARE_CLASS(GradientNode, Object);

private:
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: RadialGradient
//
//  container for radial gradient information
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// RadialGradient is a container for radial gradient information.
#endif //CDK

#ifdef SDK
/// RadialGradient is a container for radial gradient information.
/// @remarks Base class <i>GradientNode</i>
/// @author Chris Marrin @date 4/4/2006
#endif // SDK

class RadialGradient : public GradientNode
{
protected:
	RadialGradient()	{ }
	virtual ~RadialGradient()	{ }
	
public:
	DECLARE_CLASS(RadialGradient, GradientNode);

	virtual Fusion::Value getGradientType()	{ return Fusion::String("RADIAL"); }
	
private:
};

//////////////////////////////////////////////////////////////////////////////
//
//  Class: LinearGradient
//
//  container for linear gradient information
//
//////////////////////////////////////////////////////////////////////////////
	
#ifdef CDK
/// LinearGradient is a container for linear gradient information.
#endif //CDK

#ifdef SDK
/// LinearGradient is a container for linear gradient information.
/// @remarks Base class <i>GradientNode</i>
/// @author Chris Marrin @date 4/4/2006
#endif // SDK

class LinearGradient : public GradientNode
{
protected:
	LinearGradient()	{ }
	virtual ~LinearGradient()	{ }
	
public:
	DECLARE_CLASS(LinearGradient, GradientNode);

	virtual Fusion::Value getGradientType()	{ return Fusion::String("LINEAR"); }
	
private:
};
