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

#include "StateNode.h"
#include "FusionEngine.h"

Fusion::ResultType
StateNode::initializeClass()
{
	//registerFunction("getDate", &Date::getDate);
	return Fusion::OK;
}

Fusion::ResultType
StateNode::finalizeClass()
{
	return Fusion::OK;
}

bool
StateNode::inheritProperty(const Fusion::String& prop, Fusion::Value& val)
{
	val = getProperty(prop);
	if (!val.isUndefined())
		return true;
	
	if (myParent)
		return myParent->inheritProperty(prop, val);
		
	return false;
}

int
StateNode::setIndex(lua_State* l)
{
	// Stack: self,key,value
	Fusion::Args args(l);
	
	if (args.isString(-2)) {
		//if (args.isEqual("translation", -2)) {
		//}
	}

	return Object::setIndex(l);
}

Fusion::Value
StateNode::getPropertyOrStyle(Fusion::Value& val, const Fusion::Id& id)
{
	// get the passed id from the value's properties or from its style
	Fusion::String style = val.getProperty("style").getString();
	Fusion::Vector<Fusion::String>	a;
	style.split(";", a);
	for (uint32_t i = 0; i < a.getNum(); ++i) {
		Fusion::Vector<Fusion::String>	aa;
		a[i].split(":", aa);
		if (aa.getNum() != 2)
			continue;
		if (aa[0] == id)
			return Fusion::Value(aa[1]);
	}
	
	// not found in style, just return the prop
	return val.getProperty(id);
}



