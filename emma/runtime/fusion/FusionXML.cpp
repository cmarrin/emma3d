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

#include "FusionXML.h"
#include "FusionEngine.h"
#include "FusionFile.h"

using namespace Fusion;

ResultType
XML::initializeClass()
{
	registerFunction("parse", &XML::_parse);
	registerFunction("toLua", &XML::_toLua);
	registerFunction("loadStream", &XML::_toLua);
	
	getEngine()->getGlobal().callProperty("registerStreamHandler", "xml", "text/xml", this);
	return OK;
}

ResultType
XML::finalizeClass()
{
	return OK;
}

int
XML::getIndex(lua_State* l)
{
	// Stack: self,key
	// Return: value
	Args args(l);

	/*if (args.isEqual("extension", -1)) {
		Value v = getProperty("filename");
		String filename = v.getString();
		int32_t i = filename.last('.');
		args.pop(2);
		args.push((i >= 0) ? filename.getSubString(i+1) : String());
		return 1;
	}
	else
	*/
		return Object::getIndex(l);
}

Value
XML::parse(DataStream* ds)
{
	// parse the incoming data and return a tree of tables containing the results
	return Value();
}

Value
XML::_parse(const Value& file)
{
	if (file.isString()) {
		DataStream stream;
		stream.openString(file.getString());
		return parse(&stream);
	}
	else {
		File* f = dynamic_cast<File*>(file.getObject());
		if (f)
			return parse(f->getDataStream());
	}
	
	return Value();
}

Value
XML::_toLua(const Value& file)
{
	if (file.isString()) {
		DataStream stream;
		stream.openString(file.getString());
		return toLua(&stream);
	}
	else {
		File* f = dynamic_cast<File*>(file.getObject());
		if (f)
			return toLua(f->getDataStream());
	}
	
	return Value();
}

static void
_indent(DataStream& stream, int i, int line, int xmlline)
{
	stream.write("--[[");
	if (line < 10)
		stream.write(" ");
	if (line < 100)
		stream.write(" ");
	if (line < 1000)
		stream.write(" ");
	if (line < 10000)
		stream.write(" ");
	stream.write(line);
	stream.write(":");
	if (xmlline < 0) 
		stream.write("-----");
	else {
		if (xmlline < 10)
			stream.write(" ");
		if (xmlline < 100)
			stream.write(" ");
		if (xmlline < 1000)
			stream.write(" ");
		if (xmlline < 10000)
			stream.write(" ");
		stream.write(xmlline);
	}
	stream.write("]] ");
	while (i-- > 0) stream.write("    ");
}

Value
XML::toLua(DataStream* stream)
{
    char* chars = new char[1024];
    int32_t size = stream->read(chars, 4);
	
	/*
     * Create a progressive parsing context, the 2 first arguments
     * are not used since we want to build a tree and not use a SAX
     * parsing interface. We also pass the first bytes of the document
     * to allow encoding detection when creating the parser but this
     * is optional.
     */
	xmlLineNumbersDefault(1);
    xmlParserCtxtPtr ctxt = xmlCreatePushParserCtxt(NULL, NULL, chars, size, stream->getFileName());
	
    // parse the doc
	int error = XML_ERR_OK;
	
    while ((size = stream->read(chars, 1024)) > 0) {
        error = xmlParseChunk(ctxt, chars, size, 0);
		if (error != XML_ERR_OK)
			break;
    }
	
    // there is no more input, indicate the parsing is finished.
	if (error == XML_ERR_OK)
		error = xmlParseChunk(ctxt, chars, 0, 1);
	
    /*
     * collect the document back and if it was wellformed
     * and destroy the parser context.
     */
	if (myDoc != NULL)
		xmlFreeDoc(myDoc);
	
	if (error == XML_ERR_OK)
		myDoc = ctxt->myDoc;
	else {
		//xmlErrorPtr	err = xmlCtxtGetLastError(ctxt);
		getEngine()->log(L_ERROR, "engine", "*** XML error");
	}
	
    xmlFreeParserCtxt(ctxt);
	delete chars;
	if (myDoc == NULL)
		return Value();
	
	// generate javascript
	xmlNode* rootNode = xmlDocGetRootElement(myDoc);
	
	myLine = 5;
	
	// first generate the header
	myOStream.openString();
	myOStream.write(
		"--[[\n"
		" * Generated by Fusion\n"
		"]]\n"
		"\n"
		"--[[    5]] fusion = require(\"fusion\")\n"
		"--[[    6]]\n"
		//"proto = function(self, parent, attributes)\n"
	);
	
	//xmlNode* node = rootNode;
	
	// emit as a proto
	_emitProto(rootNode, 0);
	
	/*
	// find all the protos and emit them
    for (node = rootNode->children; node; node = node->next) {
        if (node->type == XML_ELEMENT_NODE && String((char*) node->name) == "proto")
			_emitProto(node);
    }
	
	// emit the attributes of the root node as a properties list
	myOStream.write("\n    self.__properties = {");
	bool needComma = false;
	
	for (xmlAttr* attr = rootNode->properties; attr; attr = attr->next) {
		if (needComma)
			myOStream.write(", ");
			
		myOStream.write((char*) attr->name);
		myOStream.write("=\"");
		if (attr->children != NULL && attr->children->content != NULL)
			myOStream.write((char*) attr->children->content);
		myOStream.write("\"");
		needComma = true;
	}
	myOStream.write("}");

	// now emit the preamble before the nodes are emitted
	myOStream.write("\n    self.__children = {\n");
	
	// next list the elements (recursively)
	needComma = false;
	
    for (node = rootNode->children; node; node = node->next) {
        if (node->type == XML_ELEMENT_NODE &&
						String((char*) node->name) != "script" && String((char*) node->name) != "proto") {
			if (needComma)
				myOStream.write(",\n");
				
			_emitNode(node, 2);
			needComma = true;
		}
    }
	
	myOStream.write("\n    }\n\n");

	// now go find all the top-level scripts and emit them
    for (node = rootNode->children; node; node = node->next) {
        if (node->type == XML_ELEMENT_NODE && String((char*) node->name) == "script") {
			for (xmlNode* text = node->children; text; text = text->next) {
				if ((text->type == XML_TEXT_NODE || text->type == XML_CDATA_SECTION_NODE) && text->content != NULL)
					myOStream.write((char*) text->content);
			}
		}
    }
	
	myOStream.write("\n");
	*/
	
	// finish up
	_indent(myOStream, 0, ++myLine, -1);
	myOStream.write("\n");
	_indent(myOStream, 0, ++myLine, -1);
	myOStream.write("return proto\n");
	
#if 1
	printf("=================== XML => JS =========================\n\n");
	printf(myOStream.getString());
	printf("=======================================================\n\n");
#endif

	// now run the code
	Value retval;
	String name = "@";
	name += stream->getFileName().getFileTail();
	myOStream.seek(0, ST_SET);
	myOStream.setMimeType("application/x-lua");
	getEngine()->load(&myOStream, retval, Value(), name.getString());
	return retval;
}

static String
_stripwhite(const char* s)
{
	int32_t start;
	for (start = 0; s[start] != '\0'; ++start)
		if (!isspace(s[start]))
			break;
			
	if (s[start] == '\0')
		return String();
	
	int32_t end;
	for (end = strlen(s)-1; end > start; --end)
		if (!isspace(s[end]))
			break;
			
	return String(s).getSubString(start, end);
}

void
XML::_emitNode(xmlNode* node, int indent)
{
	if (node->type != XML_ELEMENT_NODE || 
			String((char*) node->name) == "script" || String((char*) node->name) == "proto" || String((char*) node->name) == "expose")
		return;
		
	// write the node
	_indent(myOStream, indent, ++myLine, node->line);
	myOStream.write("obj:find(\"");
	myOStream.write((char*) node->name);
	myOStream.write("\")(obj, {");
	
	// write the attrs
	bool needComma = false;
	
	for (xmlAttr* attr = node->properties; attr; attr = attr->next) {
		if (needComma)
			myOStream.write(", ");
			
		myOStream.write((char*) attr->name);
		myOStream.write("=\"");
		if (attr->children != NULL && attr->children->content != NULL)
			myOStream.write((char*) attr->children->content);
		myOStream.write("\"");
		needComma = true;
	}
	myOStream.write("}");
	
	// now add the contents
	if (node->children) {
		bool needComma = true;

		for (node = node->children; node; node = node->next) {
			if (node->type == XML_ELEMENT_NODE) {
				if (needComma)
					myOStream.write(",\n");
					
				_emitNode(node, indent+1);
				needComma = true;
			}
			else if (node->type == XML_TEXT_NODE && node->content != NULL) {
				String text = _stripwhite((char*) node->content);
				if (!text.isEmpty()) {
					_indent(myOStream, indent+1, ++myLine, node->line);
					myOStream.write("\"");
					myOStream.write(text.getString());
					myOStream.write("\"");
				}
			}
		}
	}
	
	myOStream.write(")");
}

void
XML::_emitProto(xmlNode* node, int indent)
{
	if (node->type != XML_ELEMENT_NODE || (String((char*) node->name) != "proto" && String((char*) node->name) != "fusion"))
		return;
	
	xmlAttr* attr;
	bool isRoot = String((char*) node->name) == "fusion";
	
	// get the name
	String protoName = "__unnamed";
	for (attr = node->properties; attr; attr = attr->next) {
		if (String((char*) attr->name) == "id") {
			if (attr->children != NULL && attr->children->content != NULL)
				protoName = (char*) attr->children->content;
			if (protoName.isEmpty())
				protoName = "__unnamed";
			break;
		}
	}
	
	// find the expose entry
	String exposeName = "Object";
	
	xmlNode* exposenode;
	
	for (exposenode = node->children; exposenode; exposenode = exposenode->next) {
        if (exposenode->type != XML_ELEMENT_NODE || String((char*) exposenode->name) != "expose")
			continue;
		for (attr = exposenode->properties; attr; attr = attr->next) {
			if (String((char*) attr->name) == "id") {
				if (attr->children != NULL && attr->children->content != NULL)
					exposeName = (char*) attr->children->content;
				if (exposeName.isEmpty())
					exposeName = "Object";
				break;
			}
		}
		break;
	}
	
	// write the proto
	_indent(myOStream, indent, ++myLine, node->line);
	if (isRoot)
		myOStream.write("local proto");
	else {
		myOStream.write("obj.");
		myOStream.write(protoName.getString());
	}
	
	myOStream.write(" = function(container, attr, ...)\n");
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("if not container then container = fusion end\n");
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("local obj = container:find(\"");
	myOStream.write(exposeName.getString());
	myOStream.write("\")()\n");
	
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("setfenv(1, obj:getTable())\n");
	
	// find all the nested protos and emit them
    for (xmlNode* protonode = node->children; protonode; protonode = protonode->next) {
        if (protonode->type == XML_ELEMENT_NODE && String((char*) protonode->name) == "proto")
			_emitProto(protonode, indent+1);
    }

	// write the properties
	for (xmlNode* propnode = node->children; propnode; propnode = propnode->next) {
        if (propnode->type != XML_ELEMENT_NODE || String((char*) propnode->name) != "property")
			continue;
			
		// collect the interesting attrs
		Fusion::String propid;
		Fusion::String tostr;
		Fusion::String dostr;
		Fusion::String valuestr;
		
		for (attr = propnode->properties; attr; attr = attr->next) {
			if (String((char*) attr->name) == "id") {
				if (attr->children != NULL && attr->children->content != NULL)
					propid = (char*) attr->children->content;
			}
			else if (String((char*) attr->name) == "to") {
				if (attr->children != NULL && attr->children->content != NULL)
					tostr = (char*) attr->children->content;
			}
			else if (String((char*) attr->name) == "do") {
				if (attr->children != NULL && attr->children->content != NULL)
					dostr = (char*) attr->children->content;
			}
			else if (String((char*) attr->name) == "value") {
				if (attr->children != NULL && attr->children->content != NULL)
					valuestr = (char*) attr->children->content;
			}
		}
		
		// write the prop line(s). If there is both a do and a to, ignore the to
		if (!valuestr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propnode->line);
			myOStream.write("obj.");
			myOStream.write(propid.getString());
			myOStream.write(" = ");
			myOStream.write(valuestr.getString());
			myOStream.write("\n");
		}
		
		if (!dostr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propnode->line);
			myOStream.write("obj:addEventProperty(obj, \"");
			myOStream.write(propid.getString());
			myOStream.write("\", function(self, value) ");
			myOStream.write(dostr.getString());
			myOStream.write(" end)\n");
		}
		else if (!tostr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propnode->line);
			myOStream.write("obj:addEventProperty(obj, \"");
			myOStream.write(propid.getString());
			myOStream.write("\", function(self, value) ");
			myOStream.write(tostr.getString());
			myOStream.write(" = value end)\n");
		}
	}

	// write the local attrs from the expose
	if (exposenode) {
		for (attr = exposenode->properties; attr; attr = attr->next) {
			if (String((char*) attr->name) == "id")
				continue;
				
			if (attr->children != NULL && attr->children->content != NULL) {
				_indent(myOStream, indent+1, ++myLine, exposenode->line);
				myOStream.write("obj.");
				myOStream.write((char*) attr->name);
				myOStream.write(" = \"");
				myOStream.write((char*) attr->children->content);
				myOStream.write("\"\n");
			}
		}
	
		// write the contents of the expose
		for (exposenode = exposenode->children; exposenode; exposenode = exposenode->next) {
			if (exposenode->type != XML_ELEMENT_NODE)
				continue;
			_indent(myOStream, indent+1, ++myLine, exposenode->line);
			myOStream.write("obj:addChild(\n");
			_emitNode(node, indent+2);
			myOStream.write("\n");
			_indent(myOStream, indent+1, ++myLine, exposenode->line);
			myOStream.write(")\n");
		}
	}
	
	// write the contents
	for (exposenode = node->children; exposenode; exposenode = exposenode->next) {
        if (exposenode->type == XML_ELEMENT_NODE && String((char*) exposenode->name) != "expose" && String((char*) exposenode->name) != "property" &&
				String((char*) exposenode->name) != "script" && String((char*) exposenode->name) != "proto") {
			_indent(myOStream, indent+1, ++myLine, exposenode->line);
			myOStream.write("obj:addChild(\n");
			_emitNode(exposenode, indent+2);
			myOStream.write("\n");
			_indent(myOStream, indent+1, ++myLine, exposenode->line);
			myOStream.write(")\n");
		}
	}
	
	// write the incoming param setting stuff
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("obj:addAttrs(attr)\n");
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("for i = 2, #{...}, 1 do\n");
	_indent(myOStream, indent+2, ++myLine, node->line);
	myOStream.write("obj:addChild(({...})[i])\n");
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("end\n");
	
	// now go find all the top-level scripts and emit them
    for (exposenode = node->children; exposenode; exposenode = exposenode->next) {
        if (exposenode->type == XML_ELEMENT_NODE && String((char*) exposenode->name) == "script") {
			for (xmlNode* text = exposenode->children; text; text = text->next) {
				if ((text->type == XML_TEXT_NODE || text->type == XML_CDATA_SECTION_NODE) && text->content != NULL) {
					String content = String((char*) text->content);
					Vector<String> array;
					content.split("\n", array);
					int xmlline = exposenode->line;
					for (int i = 0; i < array.getNum(); ++i) {
						_indent(myOStream, indent, ++myLine, xmlline++);
						myOStream.write(array[i].getString());
						myOStream.write("\n");
					}
				}
			}
		}
    }
	
	myOStream.write("\n");
	_indent(myOStream, indent+1, ++myLine, node->line);
	myOStream.write("return obj\n");
	_indent(myOStream, indent, ++myLine, node->line);
	myOStream.write("end\n");
}

