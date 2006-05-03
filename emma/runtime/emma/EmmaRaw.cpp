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

#include "EmmaRaw.h"
#include "FusionValue.h"
#include "EmmaIInstance.h"
#include "FusionEngine.h"

using namespace Emma;
using namespace Fusion;

RawValue::RawValue(const RawValue& v)
{
	myType = v.myType;
	switch(myType) {
		case RVT_DOUBLE:	u.myDouble = v.u.myDouble;				break;
		case RVT_INT32:		u.myInt32 = v.u.myInt32;				break;
		case RVT_BOOLEAN:	u.myBoolean = v.u.myBoolean;			break;
		case RVT_FUNCTION:
			u.myFunction = v.u.myFunction;
			if (u.myFunction != NULL)
				u.myFunction->ref();
			break;
		case RVT_NODE:
			u.myNode = v.u.myNode;
			if (u.myNode != NULL)
				u.myNode->ref();
			break;
		case RVT_DEREF:
		case RVT_EXPR:
		case RVT_TEXT:
		case RVT_TO:
		case RVT_SCRIPT:
		case RVT_STRING:
			u.myString = v.u.myString ? strdup(v.u.myString) : NULL;
			break;
	}
}

RawValue::~RawValue()
{
	switch(myType) {
		case RVT_NODE:
			if (u.myNode != NULL)
				u.myNode->unref();
			break;
		case RVT_FUNCTION:
			if (u.myFunction != NULL)
				u.myFunction->unref();
			break;
		case RVT_DEREF:
		case RVT_EXPR:
		case RVT_TEXT:
		case RVT_TO:
		case RVT_SCRIPT:
		case RVT_STRING:
			if (u.myString != NULL)
			{
				// myString was allocated by strdup, we should call 'free' here?
				free((void*)(u.myString));
			}
			break;
	}
}

void
RawValue::set(RawNode* v)
{
	myType = RVT_NODE;
	if (v != NULL)
		v->ref();
	u.myNode = v;
}

void
RawValue::set(RawFunction* v)
{
	myType = RVT_FUNCTION;
	if (v != NULL)
		v->ref();
	u.myFunction = v;
}

void
C(Fusion::File* file, bool p, bool nl, int indent)
{
	if (p) {
		file->write(",");
		if (nl) {
			file->write("\n");
			INDENT;
		}
	}
}

bool
RawValue::emit(Fusion::File* file, RawProto* proto, const String& fieldName, bool preComma, uint32_t i, int indent)
{
	switch(myType) {
		case RVT_DOUBLE:		C(file, preComma, (i%16) == 15, indent); file->write(u.myDouble);		return true;
		case RVT_INT32:		C(file, preComma, (i%16) == 15, indent); file->write(u.myInt32);		return true;
		case RVT_UNDEFINED:	C(file, preComma, (i%16) == 15, indent); file->write("nil");			return true;
		case RVT_STRING:
			{
				// write the escape the string
				String s(u.myString);
				const char* p = s.getString();

				C(file, preComma, (i%4) == 3, indent);
				file->write("\"");
				for (const char* p = s.getString(); *p != '\0'; ++p) {
					switch(*p) {
						case '\n':	file->write("\\n");			break;
						case '\t':	file->write("\\t");			break;
						case '\b':	file->write("\\b");			break;
						case '\v':	file->write("\\v");			break;
						case '\r':	file->write("\\r");			break;
						case '\f':	file->write("\\f");			break;
						case '\a':	file->write("\\a");			break;
						case '\\':	file->write("\\\\");			break;
						case '\"':	file->write("\\\"");			break;
						default:	file->write((void*) p, 1);	break;
					}
				}
				file->write("\"");
				return true;
			}
		case RVT_TO:
			C(file, preComma, true, indent); 
			file->write("function(self, node) ");
			file->write(u.myString);
			file->write(" = ");
			file->write(fieldName.getString());
			file->write(" end");
			return true;
		case RVT_SCRIPT:
			C(file, preComma, true, indent); 
			file->write("function(self, node)");
			if (u.myString[0] != '\n' && u.myString[0] != '\r') {
				file->write("\n");
				indent++;
				INDENT;
				indent--;
			}
			file->write(u.myString);
			file->write("\n");
			INDENT;
			file->write("end");
			return true;
		case RVT_DEREF:
		case RVT_EXPR:
			C(file, preComma, (i%4) == 3, indent);
			file->write(u.myString);
			return true;
		case RVT_TEXT:
			C(file, preComma, (i%4) == 3, indent);
			file->write("\"");
			file->write(u.myString);
			file->write("\"");
			return true;
		case RVT_BOOLEAN:
			C(file, preComma, (i%16) == 15, indent); 
			if (u.myBoolean)
				file->write("true");
			else
				file->write("false");
			return true;
		case RVT_NODE:
			C(file, preComma, true, indent); 
			if (u.myNode == NULL)
				file->write("nil");
			else
				return u.myNode->emit(file, proto, indent);
			return true;
		case RVT_FUNCTION:
			if (u.myFunction != NULL) {
				C(file, preComma, true, indent);
				u.myFunction->emit(file, proto, indent);
			}
			return true;
	}

	return false;
}

bool
RawRoute::emit(Fusion::File* file, RawProto* proto, int indent)
{
	// split the last component of the from expr so we can call
	// addEvent on its owner
	String obj, prop;
	int32_t last = myFromExpr.last('.');

	if (last > 0) {
		obj = myFromExpr.getSubString(0, last-1);
		prop = myFromExpr.getSubString(last+1);
	}
	else {
		obj = "self";
		prop = myFromExpr;
	}

	file->write(obj.getString());
	file->write(":addEvent(self, \"");
	file->write(prop.getString());
	file->write("\",\n");
	++indent;
	INDENT;
	myToValue.emit(file, proto, myFromExpr, false, 0, indent);
	file->write("\n");
	--indent;
	INDENT;
	file->write(")");
	return true;
}

RawField::RawField(const String& name, const String& type) :	myName(name),
																		myType(type)
{
}

bool
RawField::emit(Fusion::File* file, RawProto* proto, bool definition, int indent)
{
	if ((myValues.getNum() == 0 && !definition) || (definition && myType.isEmpty()))
		return false;

	if (definition) {
		file->write("self:registerField(\"");
		file->write(myName.getString());
		file->write("\", \"");
		file->write(myType.getString());
		file->write("\")");
		return true;
	}

	file->write(myName.getString());
	file->write(" = ");

	if (myValues.getNum() > 1) {
		file->write("{\n");
		indent++;
		INDENT;
	}

	bool needComma = false;
	bool openBracket = false;

	for (uint32_t i = 0; i < myValues.getNum(); ++i) {
		if (myValues[i].emit(file, proto, myName, needComma, i, indent))
			needComma = true;
	}

	if (myValues.getNum() > 1) {
		file->write("\n");
		indent--;
		INDENT;
		file->write("}");
	}
	return true;
}

bool
RawFunction::emit(Fusion::File* file, RawProto* proto, int indent)
{
	file->write("function ");
	file->write(String(myName).getString());
	file->write("(self");
	for (uint32_t i = 0; i < myArgs.getNum(); ++i) {
		file->write(", ");
		file->write(String(myArgs[i]).getString());
	}

	if (myHasEllipsis) {
		file->write(", ...");
	}

	file->write(")");

	if (myScript[0] != '\n' && myScript[0] != '\r') {
		file->write("\n");
		INDENT;
	}
	file->write(String(myScript).getString());
	INDENT;
	file->write("end");
	return true;
}

bool
RawNode::emit(Fusion::File* file, RawProto*proto, int indent)
{
	if (myTypeName.isEmpty() && myURL.isEmpty()) {
		return false;
	}

	if (!myTypeName.isEmpty()) {
		file->write(myTypeName.getString());
		file->write(" {\n");
	}
	else {
		file->write("require \"");
		file->write(myURL.getString());
		file->write("\" {\n");
	}

	indent++;
	INDENT;

	if (!myDEFName.isEmpty()) {
		file->write("DEF = \"");
		file->write(myDEFName.getString());
		file->write("\",\n");
		INDENT;
	}

	bool needComma = false;

	for (uint32_t i = 0; i < myFields.getNum(); ++i) {
		if (needComma) {
			file->write(",\n");
			INDENT;
		}

		if (myFields[i] != NULL) {
			needComma = myFields[i]->emit(file, proto, false, indent);
		}
	}

	if (needComma) {
		file->write(",\n");
		INDENT;
	}

	needComma = false;
	for (uint32_t i = 0; i < myNodes.getNum(); ++i) {
		if (needComma) {
			file->write(",\n");
			INDENT;
		}

		if (myNodes[i] != NULL) {
			needComma = myNodes[i]->emit(file, proto, indent);
		}
	}

	file->write("\n");
	indent--;
	INDENT;
	file->write("}");
	return true;
}

bool
RawProto::emit(Fusion::File* file, int indent)
{
	if (myURL.isEmpty()) {
		file->write("class(");
		if (!myName.isEmpty()) {
			file->write("\"");
			file->write(myName.getString());
			file->write("\", ");
		}

		RawProto* exposeProto = NULL;

		if (myExpose != NULL) {
			// if the node being exposed is one of my protos, we need to put it inline
			for (uint32_t i = 0; i < myProtos.getNum(); ++i) {
				if (myProtos[i]->getName() == myExpose->getTypeName()) {
					exposeProto = myProtos[i];
					break;
				}
			}

			if (exposeProto != NULL) {
				exposeProto->emit(file, indent);
			}
			else {
				file->write(myExpose->getTypeName().getString());
			}
		}
		else {
			file->write("TransformNode");
		}
		file->write(", function(self)\n");
		indent++;

		uint32_t i;

		// write script text
		file->write(myScriptText.getString());
		file->write("\n");
		INDENT;

		// write expose fields
		if (myExpose != NULL) {
			for (i = 0; i < myExpose->getFields().getNum(); ++i) {
				if (myExpose->getFields()[i] != NULL) {
					myExpose->getFields()[i]->emit(file, this, true, indent);
					file->write("\n");
					INDENT;
				}
			}
		}

		// write protos
		for (i = 0; i < myProtos.getNum(); ++i) {
			if (myProtos[i] == NULL) {
				continue;
			}
			
			file->write(myProtos[i]->myName.getString());
			file->write(" = ");

			if (myProtos[i] == exposeProto) {
				// handle this special, just set the property to the prototype of this object
				file->write("self:getPrototype()\n");
				INDENT;
			}
			else {
				myProtos[i]->emit(file, indent);
			}
		}

		// write fields
		for (i = 0; i < myFields.getNum(); ++i) {
			if (myFields[i] != NULL) {
				if (myFields[i]->emit(file, this, true, indent)) {
					file->write("\n");
					INDENT;
				}
			}
		}

		// write functions
		for (i = 0; i < myFunctions.getNum(); ++i) {
			if (myFunctions[i] != NULL) {
				myFunctions[i]->emit(file, this, indent);
				file->write("\n");
				INDENT;
			}
		}

		// do the __initialize method, if needed
		file->write("function __initialize(self,o)\n");
		indent++;
		INDENT;
		file->write("initNodeNames()\n");

		// write expose fields initializations
		if (myExpose != NULL) {
			for (uint32_t i = 0; i < myExpose->getFields().getNum(); ++i) {
				if (myExpose->getFields()[i] != NULL) {
					INDENT;
					myExpose->getFields()[i]->emit(file, this, false, indent);
					file->write("\n");
				}
			}
		}

		// write fields
		for (i = 0; i < myFields.getNum(); ++i) {
			if (myFields[i] != NULL) {
				INDENT;
				myFields[i]->emit(file, this, false, indent);
				file->write("\n");
			}
		}

		// write content if needed
		if (myContent.getNum() > 0) {
			INDENT;
			file->write("self:setContent {\n");
			indent++;
			INDENT;

			bool needContentComma = false;

			for (i = 0; i < myContent.getNum(); ++i) {
				if (needContentComma) {
					file->write(",\n");
					INDENT;
				}
				if (myContent[i] != NULL) {
					myContent[i]->emit(file, this, indent);
					needContentComma = true;
				}
			}
			file->write("\n");
			indent--;
			INDENT;
			file->write("}\n");
		}

		// write function which will collect node names
		INDENT;
		file->write("setNodeNames(self)\n");
		INDENT;

		// write implements
		// TODO: CFM - For now we are not dealing with the interface, so we pass a second
		// parameter of nil. Eventually we need to pass the actual Interface object as the
		// second param
		for (i = 0; i < myImplements.getNum(); ++i) {
			file->write("self:registerInterface(\"");
			file->write(myImplements.getKey(i).getString());
			file->write("\", nil, \"");
			file->write(myImplements[i].getString());
			file->write("\")\n");
			INDENT;
		}

		// write routes
		for (i = 0; i < myRoutes.getNum(); ++i) {
			if (myRoutes[i] != NULL) {
				INDENT;
				myRoutes[i]->emit(file, this, indent);
				file->write("\n");
			}
		}

		INDENT;
		file->write("initPropsFromTable(self,o)\n");

		indent--;
		INDENT;
		file->write("end\n");

		indent--;
		INDENT;
		file->write("end)\n");
		INDENT;
	}
	else {
		// filename-based proto
		file->write("require \"");
		file->write(myURL.getString());
		file->write("\"\n");
		INDENT;
	}

	return true;
}

