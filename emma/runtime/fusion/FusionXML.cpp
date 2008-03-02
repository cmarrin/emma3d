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
#include "FusionArray.h"

using namespace Fusion;

ResultType
XML::initializeClass()
{
	registerFunction("parse", &XML::_parse);
	registerFunction("toLua", &XML::_toLua);
	registerFunction("loadStream", &XML::_toLua);
	
	getEngine()->getGlobal().callProperty("registerStreamHandler", "xml", "text/xml", this);
	getEngine()->getGlobal().callProperty("registerStreamHandler", "svg", "text/svg", this);
	getEngine()->getGlobal().callProperty("registerStreamHandler", "xma", "text/x-xma", this);
	return OK;
}

ResultType
XML::finalizeClass()
{
	return OK;
}

Value
XML::parse(DataStream* stream)
{
	// parse the incoming data and return a tree of tables containing the results
	// parse the passed stream into a hierarchy of Lua tables
	// Format is taken from the lom, part of luaexpat
	myStack = Value::createTable();
	myStack.insert(Value::createTable());

	myParser = XML_ParserCreate(NULL);
	XML_SetElementHandler(myParser, _startElement, _endElement);
    XML_SetCharacterDataHandler(myParser, _characterData);
    XML_SetStartDoctypeDeclHandler(myParser, _startDoctypeDecl);
    XML_SetUserData(myParser, this);

	int done;
	char buf[1024];
	
	do {
		int32_t len = stream->read(buf, 1024);
		if (len == 0)
			break;
		done = len < sizeof(buf);
		if (!XML_Parse(myParser, buf, len, done)) {
			getEngine()->log(L_ERROR, "fusion", "%hs at line %d\n", 
							XML_ErrorString(XML_GetErrorCode(myParser)), XML_GetCurrentLineNumber(myParser));
			myNumErrors++;
			done = 1;
		}
	} while (!done);
	
	XML_ParserFree(myParser);
	
	Value root = myStack.remove();
	root = root.getProperty(1);
	myStack = Value();
	
	root.setProperty("__fileBase", stream->getResolvedFileName().getFileBase());
	return root;
}

Value
XML::_parse(Value& file)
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
XML::_toLua(Value& val)
{
	// val can be a string (filename), a File object (file stream), or
	// a table (the root of a parsed XML file)
	if (val.isString()) {
		DataStream stream;
		stream.openString(val.getString());
		return toLua(&stream);
	}
	else {
		File* f = dynamic_cast<File*>(val.getObject());
		if (f)
			return toLua(f->getDataStream());
		else {
			// this must be the root of a parsed XML file
			return toLua(val);
		}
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
	Value root = parse(stream);
	return toLua(root);
}

void
XML::startElement(const Fusion::String& name, const Value& attrs)
{
	Value node = Value::createTable();
	node.setProperty("tag", name);
	node.setProperty("attr", attrs);
	node.setProperty("line", Value((int32_t) XML_GetCurrentLineNumber(myParser)));
	myStack.insert(node);
}

void
XML::endElement(const Fusion::String& name)
{
	Value node = myStack.remove();
	
	if (node.getProperty("tag").getString() != name)
		getEngine()->log(L_ERROR, "fusion", "invalid end tag, is '%s', should be '%s'", name.getString(), node.getProperty("tag").getString().getString());
	myStack.getProperty(myStack.getNum()).insert(node);
}

void
XML::characterData(const Fusion::String& s)
{
	Value node = myStack.getProperty(myStack.getNum());
	uint32_t n = node.getNum();
	Value elt = node.getProperty(n);
	if (elt.isString()) {
		String elts = elt.getString();
		elts += s;
		node.setProperty(n, elts);
	}
	else {
		node.insert(Value(s));
	}
}

void
XML::startDoctypeDecl(const Fusion::String& doctypeName, const Fusion::String& sysid, const Fusion::String& pubid, bool intSubset)
{
	// for now just remember the doctypeName so we can validate
	myDoctypeName = doctypeName;
}

Value
XML::toLua(const Value& root)
{
	// root contains the root table of a parsed XML document
	myFileBase = root.getProperty("__fileBase").getString();
	if (myFileBase.isEmpty())
		myFileBase = getFileBase();
	
	// generate lua
	myLine = 6;
	
	// make sure the root element matches the doctype
	if (root.getProperty("tag").getString() != myDoctypeName) {
		getEngine()->log(L_ERROR, "fusion", "root element does not match doctype, root element is '%s', doctype name is '%s'", 
						root.getProperty("tag").getString().getString(), myDoctypeName.getString());
		return Value();
	}
	
	// first generate the header
	myOStream.openString();
	myOStream.write(
		"--[[\n"
		" * Generated by Fusion\n"
		"]]\n"
		"\n"
		"--[[    5:-----]] fusion = require(\"fusion\")\n"
		"--[[    6:-----]] emma = fusion\n"
	);
	
	if (myDoctypeName != "fusion" && myDoctypeName != "emma") {
		_indent(myOStream, 0, ++myLine, -1);
		myOStream.write(myDoctypeName.getString());
		myOStream.write(" = require(\"");
		myOStream.write(myDoctypeName.getString());
		myOStream.write("\")\n");
	}
	
	_indent(myOStream, 0, ++myLine, -1);
	myOStream.write("\n");

	// emit as a proto
	_emitProto(root, 0);
		
	// finish up
	_indent(myOStream, 0, ++myLine, -1);
	myOStream.write("\n");
	_indent(myOStream, 0, ++myLine, -1);
	myOStream.write("return proto\n");
	
#if 1
	printf("=================== XML => Lua =========================\n\n");
	printf((const char*) myOStream.getBuffer());
	printf("=======================================================\n\n");
#endif

	// now run the code
	Value retval;
	String name = "@";
	name += root.getProperty("__fileName").getString().getFileTail();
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
	for (end = (int32_t) strlen(s)-1; end > start; --end)
		if (!isspace(s[end]))
			break;
			
	return String(s).getSubString(start, end);
}

static String
_singleQuoteString(const String& string)
{
	String s = string;
	bool isEscaped = false;
	for (uint32_t i = 0; i < s.getLength(); ++i) {
		if (isEscaped) {
			isEscaped = false;
			continue;
		}
		if (s[i] == '\\') {
			isEscaped = true;
			continue;
		}
		if (s[i] == '"')
			s.replace(i, '\'');
	}
	return s;
}

void
XML::_emitNode(const Value& node, int indent)
{
	String tag = node.getProperty("tag").getString();
	int32_t line = node.getProperty("line").getInt32();
	String ns;
	
	Vector<String> tagarray;
	tag.split(":", tagarray);
	if (tagarray.getNum() < 1 || tagarray.getNum() > 2)
		getEngine()->log(L_ERROR, "fusion", "invalid tag syntax for '%s'", tag.getString());
		
	if (tagarray.getNum() > 1) {
		ns = tagarray[0];
		tag = tagarray[1];
	}
	
	if (tag == "script" || tag == "proto" || tag == "expose")
		return;
		
	// write the node
	// If the namespace is default, look up the name using the find() function.
	// Otherwise use the form: <namespace>.<nodename>
	_indent(myOStream, indent, ++myLine, line);
	
	if (ns.isEmpty()) {
		myOStream.write("obj:find(\"");
		myOStream.write(tag.getString());
		myOStream.write("\", ");
		myOStream.write(myDoctypeName.getString());
		myOStream.write(")(obj, {");
	}
	else {
		myOStream.write(ns.getString());
		myOStream.write(".");
		myOStream.write(tag.getString());
		myOStream.write("(obj, {");
	}
	
	// write the attrs
	bool needComma = false;
	
	for (Value::Iterator it(node.getProperty("attr")); !it.isDone(); it.next()) {
		if (it.key().isNumber())
			continue;
			
		if (needComma)
			myOStream.write(", ");
			
		myOStream.write("['");
		myOStream.write(it.key().getString().getString());
		myOStream.write("']=\"");
		myOStream.write(_singleQuoteString(it.value().getString()).getString());
		myOStream.write("\"");
		needComma = true;
	}
	myOStream.write("}");
	
	// now add the contents
	needComma = true;

	for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (it.key().isNumber()) {
			Value val = it.value();
			
			if (!val.isString()) {
				if (needComma)
					myOStream.write(",\n");
					
				_emitNode(val, indent+1);
				needComma = true;
			}
			else {
				String text = _stripwhite(val.getString().getString());
				if (!text.isEmpty()) {
					// format the lines of text
					Vector<String> array;
					text.split("\n", array);
					
					myOStream.write(", \"");					
					for (uint32_t i = 0; i < array.getNum(); ++i) {
						String sline = _stripwhite(array[i].getString());
						if (i != 0)
							myOStream.write("\\n");
						myOStream.write(_singleQuoteString(sline).getString());
					}
					myOStream.write("\"");
				}
			}
		}
	}
	
	myOStream.write(")");
}

void
XML::_emitProto(const Value& node, int indent)
{
	String tag = node.getProperty("tag").getString();
	int32_t line = node.getProperty("line").getInt32();
	String ns;
	
	Vector<String> tagarray;
	tag.split(":", tagarray);
	if (tagarray.getNum() < 1 || tagarray.getNum() > 2)
		getEngine()->log(L_ERROR, "fusion", "invalid tag syntax for '%s'", tag.getString());
		
	if (tagarray.getNum() > 1) {
		ns = tagarray[0];
		tag = tagarray[1];
	}
	
	if (tag != "proto" && tag != myDoctypeName)
		return;
	
	bool isRoot = tag == myDoctypeName;
	
	Value attr = node.getProperty("attr");
	
	// get the name
	String protoName = attr.getProperty("id").getString();
	
	// see if this is an external proto
	String src = attr.getProperty("src").getString();
	if (!src.isEmpty()) {
		// a proto with a src attr, must have no contents
		if (node.getNum() > 0) {
			getEngine()->log(L_ERROR, "fusion", "proto with a 'src' property can have no contents");
			return;
		}
		
		if (protoName.isEmpty()) {
			getEngine()->log(L_ERROR, "fusion", "proto with a 'src' property must have an 'id' property");
			return;
		}

		// emit the extern proto
		_indent(myOStream, indent, ++myLine, line);
		myOStream.write("obj.");
		myOStream.write(protoName.getString());
		myOStream.write(" = require(\"");
		myOStream.write(src.getString());
		myOStream.write("\")\n");
		return;
	}
	
	if (protoName.isEmpty())
		protoName = "__unnamed";
		
	// find the expose entry
	String exposeName = "Object";
	
	Value exposenode;
	
	for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (it.key().isNumber() && it.value().isTable() && it.value().getProperty("tag").getString() == "expose") {
			exposenode = it.value();
			break;
		}
	}
	
	if (exposenode.isTable()) {
		exposeName = exposenode.getProperty("attr").getProperty("id").getString();
		if (exposeName.isEmpty())
			exposeName = "Object";
	}
	
	// if this is the root, check the 'profile' property and handle it
	// TODO: CFM - we need to handle multiple profiles and aliases
	String prefix;
	if (isRoot)
		prefix = attr.getProperty("profile").getString();
	
	if (!prefix.isEmpty()) {
		_indent(myOStream, indent, ++myLine, line);
		myOStream.write(prefix.getString());
		myOStream.write(" = require \"");
		myOStream.write(prefix.getString());
		myOStream.write("\"\n");
		_indent(myOStream, indent, ++myLine, line);
		myOStream.write("\n");
	}
	
	// write the proto
	_indent(myOStream, indent, ++myLine, line);
	if (isRoot)
		myOStream.write("local proto");
	else {
		myOStream.write("obj.");
		myOStream.write(protoName.getString());
	}
	
	myOStream.write(" = function(container, attr, ...)\n");
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("if not container then container = fusion end\n");
	_indent(myOStream, indent+1, ++myLine, line);
	
	// If the exposeName has a namespace (separated by ':'), use the form
	// <namespace>.<nodename>. Otherwise, use find()
	int32_t colon = exposeName.first(":");
	String exposens;
	if (colon > 0) {
		exposens = exposeName.getSubString(0, colon-1);
		exposeName = exposeName.getSubString(colon+1);
	}
	
	if (exposens.isEmpty()) {
		myOStream.write("local obj = container:find(\"");
		myOStream.write(exposeName.getString());
		myOStream.write("\")()\n");
	}
	else {
		myOStream.write("local obj = ");
		myOStream.write(exposens.getString());
		myOStream.write(".");
		myOStream.write(exposeName.getString());
		myOStream.write("(container)\n");
	}
	
	// set the fenv to this object
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("setfenv(1, obj:getTable())\n");
	
	// add all the properties from the proto
	for (Value::Iterator it(attr); !it.isDone(); it.next()) {
		if (it.key().isString()) {
			_indent(myOStream, indent+1, ++myLine, line);
			myOStream.write("obj[\"");
			myOStream.write(it.key().getString().getString());
			myOStream.write("\"] = \"");
			myOStream.write(_singleQuoteString(it.value().getString()).getString());
			myOStream.write("\"\n");
		}
	}
	
	// set the fileBase
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("obj.__fileBase = \"");
	myOStream.write(myFileBase.getString());
	myOStream.write("\"\n");
	
	// find all the nested protos and emit them
    for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (it.key().isNumber()) {
			Value val = it.value();
			if (val.isTable() && val.getProperty("tag").getString() == "proto")
			_emitProto(val, indent+1);
		}
    }

	// write the properties
    for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (!it.key().isNumber())
			continue;
			
		Value val = it.value();
		if (!val.isTable() || val.getProperty("tag").getString() != "property")
			continue;
			
		// collect the interesting attrs
		int32_t propline = val.getProperty("line").getInt32();
		Value propattr = val.getProperty("attr");
		String propid = propattr.getProperty("id").getString();
		String tostr = propattr.getProperty("to").getString();
		String dostr = propattr.getProperty("do").getString();
		String valuestr = propattr.getProperty("value").getString();
				
		// write the prop line(s). If there is both a do and a to, ignore the to
		if (!valuestr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propline);
			myOStream.write("obj.");
			myOStream.write(propid.getString());
			myOStream.write(" = \"");
			myOStream.write(_singleQuoteString(valuestr).getString());
			myOStream.write("\"\n");
		}
		
		if (!dostr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propline);
			myOStream.write("obj:addEventProperty(obj, \"");
			myOStream.write(propid.getString());
			myOStream.write("\", function(self, value) ");
			myOStream.write(dostr.getString());
			myOStream.write(" end)\n");
		}
		else if (!tostr.isEmpty()) {
			_indent(myOStream, indent+1, ++myLine, propline);
			myOStream.write("obj:addEventProperty(obj, \"");
			myOStream.write(propid.getString());
			myOStream.write("\", function(self, value) ");
			myOStream.write(tostr.getString());
			myOStream.write(" = value end)\n");
		}
	}

	// write the local attrs from the expose
	if (exposenode.isTable()) {
		int32_t exposeline = exposenode.getProperty("line").getInt32();
		
		for (Value::Iterator it(exposenode.getProperty("attr")); !it.isDone(); it.next()) {
			if (it.key().isNumber() || it.key().getString() == "id")
				continue;
				
			_indent(myOStream, indent+1, ++myLine, exposeline);
			myOStream.write("obj.");
			myOStream.write(it.key().getString().getString());
			myOStream.write(" = \"");
			myOStream.write(_singleQuoteString(it.value().getString()).getString());
			myOStream.write("\"\n");
		}
	
		// write the contents of the expose
		for (Value::Iterator it(exposenode); !it.isDone(); it.next()) {
			if (!it.key().isNumber() || !it.value().isTable())
				continue;
				
			_indent(myOStream, indent+1, ++myLine, exposeline);
			myOStream.write("obj:addChild(\n");
			_emitNode(it.value(), indent+2);
			myOStream.write("\n");
			_indent(myOStream, indent+1, ++myLine, exposeline);
			myOStream.write(")\n");
		}
	}
	
	// write the contents
	for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (!it.key().isNumber() || !it.value().isTable())
			continue;
			
		Value val = it.value();
		String tag = val.getProperty("tag").getString();
        if (tag != "expose" && tag != "property" && tag != "script" && tag != "proto") {
			int32_t l = val.getProperty("line").getInt32();
			_indent(myOStream, indent+1, ++myLine, l);
			myOStream.write("obj:addChild(\n");
			_emitNode(val, indent+2);
			myOStream.write("\n");
			_indent(myOStream, indent+1, ++myLine, l);
			myOStream.write(")\n");
		}
	}
	
	// write the incoming param setting stuff
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("obj:addAttrs(attr)\n");
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("for i = 1, #{...}, 1 do\n");
	_indent(myOStream, indent+2, ++myLine, line);
	myOStream.write("obj:addChild(({...})[i])\n");
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("end\n");
	
	// now go find all the top-level scripts and emit them
	for (Value::Iterator it(node); !it.isDone(); it.next()) {
		if (!it.key().isNumber() || !it.value().isTable() || it.value().getProperty("tag").getString() != "script")
			continue;
			
		Value val = it.value();
		for (Value::Iterator scriptit(val); !scriptit.isDone(); scriptit.next()) {
			if (!scriptit.key().isNumber() || !scriptit.value().isString())
				continue;

			String content = scriptit.value().getString();
			Vector<String> array;
			content.split("\n", array);
			int32_t xmlline = val.getProperty("line").getInt32();
			for (uint32_t i = 0; i < array.getNum(); ++i) {
				_indent(myOStream, indent, ++myLine, xmlline++);
				myOStream.write(array[i].getString());
				myOStream.write("\n");
			}
		}
    }
	
	myOStream.write("\n");
	_indent(myOStream, indent+1, ++myLine, line);
	myOStream.write("return obj\n");
	_indent(myOStream, indent, ++myLine, line);
	myOStream.write("end\n");
}

Value
XML::createAttrs(const XML_Char** atts)
{
	int32_t i = 0;
    String name;
    String value;
	Value attr = Value::createTable();
	int32_t j = 1;

    while (atts[i] != NULL) {
		name = atts[i++];
		value = atts[i++];
		
		attr.setProperty(j++, name);
		attr.setProperty(name, value);
    }
	
	return attr;
}
