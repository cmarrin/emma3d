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


#pragma once

#include "Emma.h"
#include "FusionObject.h"
#include "FusionString.h"
#include "EmmaRaw.h"
#include <stack>

namespace Fusion {
	class File;
}

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Translator
	//
	//  Builds an internal scene hierarchy and generates Lua from it
	//
	//////////////////////////////////////////////////////////////////////////////

	class EMMA_CW_EXPORT Translator : public Fusion::Object {
	protected:
		virtual ~Translator();

	public:
		EMMA_EXPORT Translator();

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, Translator, Object);

		EMMA_EXPORT bool	emit(Fusion::File* file);

		// parsing functions
		EMMA_EXPORT void		addMeta(const Fusion::Value& val);

		EMMA_EXPORT bool		isProtoStackEmpty()				{ return getCurrentProto() == NULL; }

		EMMA_EXPORT void		enterProto(const Fusion::String& name);
		EMMA_EXPORT void		leaveProto();
		EMMA_EXPORT void		createProto(const Fusion::String& name, const Fusion::String& url);
		EMMA_EXPORT RawProto*	getCurrentProto()			{ return myProtoStack.empty() ? NULL : myProtoStack.top(); }

		EMMA_EXPORT void		enterNode(const Fusion::String& defname, const Fusion::String& name, const Fusion::String& src);
		EMMA_EXPORT void		leaveNode(bool isExpose=false);

		EMMA_EXPORT void		enterField(const Fusion::String& name, const Fusion::String& type=Fusion::String());
		EMMA_EXPORT void		leaveField();

		EMMA_EXPORT void		addImplement(const Fusion::String& name);

		EMMA_EXPORT void		addFunction(const Fusion::String& name)
		{
			if (getCurrentField() != NULL) {
				getCurrentField()->addFunction(name);
			}
			else if (getCurrentProto() != NULL) {
				getCurrentProto()->addFunction(name);
			}
		}

		EMMA_EXPORT void setFunctionScript(const Fusion::String& s)
		{
			if (getCurrentField() != NULL) {
				getCurrentField()->setFunctionScript(s);
			}
			else if (getCurrentProto() != NULL) {
				getCurrentProto()->setFunctionScript(s);
			}
		}

		EMMA_EXPORT void addFunctionArg(const Fusion::String& s)
		{
			if (getCurrentField() != NULL) {
				getCurrentField()->addFunctionArg(s);
			}
			else if (getCurrentProto() != NULL) {
				getCurrentProto()->addFunctionArg(s);
			}
		}

		EMMA_EXPORT void setFunctionHasEllipsis(bool f)
		{
			if (getCurrentField() != NULL) {
				getCurrentField()->setFunctionHasEllipsis(f);
			}
			else if (getCurrentProto() != NULL) {
				getCurrentProto()->setFunctionHasEllipsis(f);
			}
		}

		EMMA_EXPORT void appendField(RawField* field)
		{
			if (getCurrentNode() != NULL) {
				getCurrentNode()->appendField(field);
			}
			else if (getCurrentProto() != NULL) {
				getCurrentProto()->appendField(field);
			}
		}

		EMMA_EXPORT Fusion::String&		getDerefString()					{ return myDerefString; }

		EMMA_EXPORT Fusion::String		getAutoDEFName()
		{
			Fusion::String s = "__DEF";
			s += myAutoDEFNum++;
			return s;
		}

		EMMA_EXPORT void	addFROM(const Fusion::String& fromExpr);
		EMMA_EXPORT void	addTO(const Fusion::String& toExpr);
		EMMA_EXPORT void	addDO(const Fusion::String& script);
		EMMA_EXPORT void	addScriptText(const Fusion::String& script);
		EMMA_EXPORT void	addRoute(const Fusion::String& fromExpr, bool isDO, const Fusion::String& toExpr)
		{
			if (getCurrentProto()) getCurrentProto()->addRoute(fromExpr, isDO, toExpr);
		}


		// field values
		EMMA_EXPORT void	appendFieldValue(const Fusion::String& v)		{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue(double v)							{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue(int32_t v)							{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue(bool v)							{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue(RawNode* v)						{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue(RawFunction* v)					{ if (getCurrentField()) getCurrentField()->append(v); }
		EMMA_EXPORT void	appendFieldValue()									{ if (getCurrentField()) getCurrentField()->append(); }
		EMMA_EXPORT void	appendFieldValueBracket(bool open)					{ if (getCurrentField()) getCurrentField()->appendBracket(open); }
		EMMA_EXPORT void	appendFieldValueDeref(const Fusion::String& v)	{ if (getCurrentField()) getCurrentField()->appendDeref(v); }
		EMMA_EXPORT void	appendFieldValueExpr(const Fusion::String& expr){ if (getCurrentField()) getCurrentField()->appendExpr(expr); }
		EMMA_EXPORT void	appendFieldText(const Fusion::String& text);

		EMMA_EXPORT Fusion::Value	getMeta()	{ return myMeta; }

	protected:
		RawField*			getCurrentField()			{ return myFieldStack.empty() ? NULL : myFieldStack.top(); }
		RawNode*			getCurrentNode()			{ return myNodeStack.empty() ? NULL : myNodeStack.top(); }
		Fusion::String	_getRouteExpr();
		void				_appendFieldValue(const Fusion::Value& v);


	private:
		bool					_emit(Fusion::IObject*);

		std::stack<RawProto*>	myProtoStack;
		std::stack<RawNode*>	myNodeStack;
		std::stack<RawField*>	myFieldStack;
		Fusion::String		myDerefString;
		uint32_t				myAutoDEFNum;
		RawProto*				myRootProto;
		Fusion::Value			myMeta;
	};
}

