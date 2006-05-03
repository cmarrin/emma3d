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

#include "EmmaTranslator.h"
#include "EmmaIInstance.h"
#include "FusionFile.h"

extern int yyparse (void *YYPARSE_PARAM);

using namespace Emma;
using namespace Fusion;

ResultType
Translator::initializeClass()
{
	registerFunction("addMeta", &Translator::addMeta);
	registerFunction("getMeta", &Translator::getMeta);
	registerFunction("isProtoStackEmpty", &Translator::isProtoStackEmpty);
	registerFunction("createProto", &Translator::createProto);
	registerFunction("enterProto", &Translator::enterProto);
	registerFunction("leaveProto", &Translator::leaveProto);
	registerFunction("enterNode", &Translator::enterNode);
	registerFunction("leaveNode", &Translator::leaveNode);
	registerFunction("enterField", &Translator::enterField);
	registerFunction("leaveField", &Translator::leaveField);
	registerFunction("appendFieldValue", &Translator::_appendFieldValue);
	registerFunction("appendFieldText", &Translator::appendFieldText);
	registerFunction("addRoute", &Translator::addRoute);
	registerFunction("addFROM", &Translator::addFROM);
	registerFunction("addTO", &Translator::addTO);
	registerFunction("addDO", &Translator::addDO);
	registerFunction("addScriptText", &Translator::addScriptText);
	registerFunction("addImplement", &Translator::addImplement);
	registerFunction("emit", &Translator::_emit);
	return OK;
}

ResultType
Translator::finalizeClass()
{
	return OK;
}

Translator::Translator() :	myAutoDEFNum(1)
{
	Args args(getEngine());
	args.createTable();
	myMeta = args[-1];
	args.pop();
}

Translator::~Translator()
{
	while(getCurrentProto() != NULL) {
		RawProto* p = getCurrentProto();
		leaveProto();
		if (getCurrentProto() == NULL) {
			delete p;
		}
	}
}

void
Translator::addMeta(const Fusion::Value& val)
{
	// metadata is a table of tables of metadata
	myMeta.setProperty(myMeta.getNum(), val);
}

bool
Translator::_emit(Fusion::IObject* obj)
{
	return emit(dynamic_cast<File*>(obj));
}

bool
Translator::emit(File* file)
{
	if (myRootProto == NULL) {
		return false;
	}

	// convert the raw proto to a string
	file->write("return ");
	bool ret = false;
	if (myRootProto != NULL) {
		ret = myRootProto->emit(file, 0);
	}

	return ret;
}

void
Translator::enterProto(const Fusion::String& name)
{
	RawProto* proto = new RawProto();

	if (getCurrentProto() == NULL) {
		myRootProto = proto;
	}

	myProtoStack.push(proto);
	proto->setName(name);
}

void
Translator::leaveProto()
{
	assert(!myProtoStack.empty());
	if (myProtoStack.empty())
		return;
	RawProto* proto = myProtoStack.top();
	myProtoStack.pop();
	if (getCurrentProto() != NULL) {
		getCurrentProto()->appendProto(proto);
	}
}

void
Translator::createProto(const Fusion::String& name, const Fusion::String& url)
{
	enterProto(name);
	getCurrentProto()->setURL(url);
	leaveProto();
}

void
Translator::enterNode(const String& defname, const String& name, const String& src)
{
	// One of name or src must be empty and the other must not
	if (name.isEmpty() && src.isEmpty()) {
		IInstance::log(L_ERROR,"stream","node class and src cannot both be empty strings");
	}
	else if (!name.isEmpty() && !src.isEmpty()) {
		IInstance::log(L_ERROR,"stream","node class and src cannot both be non-empty strings");
	}

	RawNode* node = new RawNode();
	node->setTypeName(name);
	node->setURL(src);
	myNodeStack.push(node);
	node->setDEFName(defname);
}

void
Translator::leaveNode(bool isExpose)
{
	assert(!myNodeStack.empty());
	if (myNodeStack.empty())
		return;
	RawNode* node = myNodeStack.top();
	myNodeStack.pop();

	// now put it someplace
	if (getCurrentField()) {
		getCurrentField()->append(node);
	}
	else if (getCurrentNode()) {
		getCurrentNode()->appendContent(node);
	}
	else if (getCurrentProto()) {
		if (isExpose) {
			getCurrentProto()->setExpose(node);
		}
		else {
			getCurrentProto()->appendContent(node);
		}
	}
}

void
Translator::enterField(const String& name, const String& type)
{
	RawField* field = new RawField(name, type);
	myFieldStack.push(field);
}

void
Translator::leaveField()
{
	assert(!myFieldStack.empty());
	if (myFieldStack.empty())
		return;
	RawField* field = myFieldStack.top();
	myFieldStack.pop();
	appendField(field);
}

String
Translator::_getRouteExpr()
{
	String expr;

	if (!myNodeStack.empty()) {
		if (myNodeStack.top()->getDEFName().isEmpty()) {
			myNodeStack.top()->setDEFName(getAutoDEFName());
		}
		expr = myNodeStack.top()->getDEFName();
		expr += ".";
	}

	expr += myFieldStack.top()->getName();
	return expr;
}

void
Translator::addFROM(const String& fromExpr)
{
	// Handle FROM like ROUTE, except that the TO expr is
	// <node>.<field>, where <node> is the DEF name of the 
	// current node and <field> is the name of the current
	// field. If this is a top-level declaration, <node> is
	// "self". If the node does not have a DEF name, one is
	// auto-generated for it.
	assert(!myFieldStack.empty());
	if (myFieldStack.empty())
		return;

	String toExpr = _getRouteExpr();
	getCurrentProto()->addRoute(fromExpr, false, toExpr);
}

void
Translator::addTO(const String& toExpr)
{
	// Handle TO like ROUTE, except that the FROM expr is
	// <node>.<field>, where <node> is the DEF name of the 
	// current node and <field> is the name of the current
	// field. If this is a top-level declaration, <node> is
	// "self". If the node does not have a DEF name, one is
	// auto-generated for it.
	assert(!myFieldStack.empty());
	if (myFieldStack.empty())
		return;

	String fromExpr = _getRouteExpr();
	getCurrentProto()->addRoute(fromExpr, false, toExpr);
}

void
Translator::addDO(const String& script)
{
	// Handle DO like ROUTE, except that the FROM expr is
	// <node>.<field>, where <node> is the DEF name of the 
	// current node and <field> is the name of the current
	// field. If this is a top-level declaration, <node> is
	// "self". If the node does not have a DEF name, one is
	// auto-generated for it.
	assert(!myFieldStack.empty());
	if (myFieldStack.empty())
		return;

	String fromExpr = _getRouteExpr();
	getCurrentProto()->addRoute(fromExpr, true, script);
}

void
Translator::addScriptText(const String& script)
{
	if (myProtoStack.empty())
		return;

	getCurrentProto()->addScriptText(script);
}

void
Translator::appendFieldText(const Fusion::String& text)
{
	if (!getCurrentField())
		return;

	// parse the text and add the elements to the current field
	Args args(getEngine());

	args.parseString(text);
	int32_t len = args.getTableSize(-1);
	for (int32_t i = 1; i <= len; ++i) {
		args.pushProperty(i, -1);
		Value val = args[-1];
		args.pop();

		if (val.isBoolean()) {
			getCurrentField()->append(val.getBoolean());
		}
		else if (val.isNumber()) {
			getCurrentField()->append(val.getNumber());
		}
		else if (val.isString()) {
			getCurrentField()->append(val.getString());
		}
		else if (val.isTable()) {
			Value expr;
			val.getProperty("expr", expr);
			getCurrentField()->appendExpr(expr.getString());
		}
	}

	//args.pop();
}

void
Translator::_appendFieldValue(const Fusion::Value& v)
{
	if (v.isBoolean()) {
		appendFieldValue(v.getBoolean());
	}
	else if (v.isNumber()) {
		appendFieldValue(v.getNumber());
	}
	else if (v.isInt32()) {
		appendFieldValue(v.getInt32());
	}
	else if (v.isString()) {
		appendFieldValue(v.getString());
	}
}

void
Translator::addImplement(const Fusion::String& name)
{
	if (getCurrentProto() == NULL) {
		return;
	}

	if (getCurrentNode() != NULL) {
		if (getCurrentNode()->getDEFName().isEmpty()) {
			getCurrentNode()->setDEFName(getAutoDEFName());
		}

		getCurrentProto()->addImplement(name, getCurrentNode()->getDEFName());
	}
	else {
		getCurrentProto()->addImplement(name, "");
	}
}


