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

#include "expat.h"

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
	FUSION_EXPORT XML() : myLine(1), myNumErrors(0) { }
	FUSION_EXPORT virtual ~XML() { }

public:
	DECLARE_CLASS(XML, Object);
	
	Value	parse(DataStream* ds);
	Value	toLua(DataStream* ds);
	Value	toLua(const Value& root);

protected:
	Value	_parse(Value& file);
	Value	_toLua(Value& val);
	
	static Value	createAttrs(const XML_Char** atts);

private:
		void	_emitNode(const Value& node, int indent);
		void	_emitProto(const Value& node, int indent);
		
		void startElement(const Fusion::String& name, const Value& attrs);
		void endElement(const Fusion::String& name);
		void characterData(const Fusion::String& s);
		void startDoctypeDecl(const Fusion::String& doctypeName, const Fusion::String& sysid, 
								const Fusion::String& pubid, bool intSubset);
		
		static void _startElement(void *userData, const XML_Char *name, const XML_Char **atts)
		{ ((XML*) userData)->startElement(name, createAttrs(atts)); }
		
		static void _endElement(void *userData, const XML_Char *name)
		{ ((XML*) userData)->endElement(name); }
		
		static void _characterData(void *userData, const XML_Char *s, int len)
		{ ((XML*) userData)->characterData(Fusion::String(s, len)); }

		static void _startDoctypeDecl(void *userData, const XML_Char *doctypeName,
										const XML_Char *sysid, const XML_Char *pubid, int intSubset)
		{ ((XML*) userData)->startDoctypeDecl(doctypeName, sysid, pubid, intSubset != 0); }
		
		Fusion::DataStream	myOStream;
		int					myLine;
		Fusion::String		myFileBase;
		Fusion::String		myDoctypeName;
		uint32_t			myNumErrors;
		Fusion::Value		myStack;
		XML_Parser			myParser;

};

}
