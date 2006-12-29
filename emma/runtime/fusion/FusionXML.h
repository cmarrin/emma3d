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
	  
	- The names of the contributors may not be used to endorse or promote 
	  products derived from this software without specific prior written 
	  permission.
	  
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

#include <libxml/parser.h>
#include <libxml/tree.h>

#include "Fusion.h"
#include "FusionObject.h"
#include "FusionDataStream.h"

namespace Fusion {

//////////////////////////////////////////////////////////////////////////////
//
//  Class: XML
//
//  XML interface
//
//////////////////////////////////////////////////////////////////////////////
	
	#ifdef CDK
	/// XML provides an interface to XML parsing.
	#endif //CDK

	#ifdef SDK
	/// XML provides an interface to XML parsing.
	/// @remarks Base class <i>Object</i>
	/// @author Chris Marrin @date 12/15/2006
	#endif // SDK



class XML : public Fusion::Object {
protected:
	FUSION_EXPORT virtual ~XML() { }

public:
	FUSION_EXPORT XML(int32_t nargs) : Object(0), myDoc(NULL) { }

	DECLARE_CLASS(XML, Object);
	
	FUSION_EXPORT virtual int		getIndex(lua_State* l);

	Value	parse(DataStream* ds);
	Value	toLua(DataStream* ds);

protected:
	Value	_parse(const Value& file);
	Value	_toLua(const Value& file);

private:
		void	_emitNode(xmlNode* node, int indent);
		void	_emitProto(xmlNode* node, int indent);

		xmlDocPtr			myDoc;
		Fusion::DataStream	myOStream;
		int					myLine;
};

}
