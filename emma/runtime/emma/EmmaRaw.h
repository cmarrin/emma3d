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
#include "FusionString.h"
#include "FusionVector.h"
#include "FusionFile.h"

namespace Fusion {
	class File;
}

namespace Emma {

#define INDENT for (int __i=0; __i<indent; ++__i) file->write("    ")
#define INDENT_1 for (int __i=0; __i<=indent; ++__i) file->write("    ")

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawValue
	//
	//  container for initialization values
	//
	//////////////////////////////////////////////////////////////////////////////

	class EMMA_EXPORT RawValue {
	public:
		enum Type {
			RVT_DOUBLE, RVT_INT32, RVT_STRING, RVT_BOOLEAN, 
			RVT_FUNCTION, RVT_NODE, RVT_SCRIPT, RVT_TO,
			RVT_DEREF, RVT_EXPR, RVT_OPENBRACKET, RVT_CLOSEBRACKET,
			RVT_TEXT, RVT_UNDEFINED
		};

		RawValue() : myType(RVT_UNDEFINED) { }
		RawValue(const RawValue& v);

		virtual ~RawValue();

		FUSION_EXPORT friend bool operator ==(const RawValue &v1, const RawValue &v2)
		{
			if (v1.myType != v2.myType)
				return false;
			switch(v1.myType) {
				case RVT_DOUBLE:		return v1.u.myDouble == v2.u.myDouble;
				case RVT_INT32:		return v1.u.myInt32 == v2.u.myInt32;
				case RVT_BOOLEAN:	return v1.u.myBoolean == v2.u.myBoolean;
				case RVT_FUNCTION:	return v1.u.myFunction == v2.u.myFunction;
				case RVT_NODE:		return v1.u.myNode == v2.u.myNode;
				case RVT_STRING:
				case RVT_SCRIPT:
				case RVT_TO:
				case RVT_DEREF:
				case RVT_TEXT:
				case RVT_EXPR:		return strcmp(v1.u.myString, v2.u.myString) == 0;
			}

			return true;
		}

		void set(double v)			{ myType = RVT_DOUBLE; u.myDouble = v; }
		void set(int32_t v)			{ myType = RVT_INT32; u.myInt32 = v; }
		void set(bool v)			{ myType = RVT_BOOLEAN; u.myBoolean = v; }
		void set(const char* v)		{ set(RVT_STRING, v); }
		void set(RawNode* v);
		void set(RawFunction* v);
		void set()					{ myType = RVT_UNDEFINED; }
		void set(Type t, const char* s = NULL)
		{
			myType = t;
			switch(t) {
				case RVT_DOUBLE:		u.myDouble = 0;				break;
				case RVT_INT32:		u.myInt32 = 0;				break;
				case RVT_BOOLEAN:	u.myBoolean = false;		break;
				case RVT_FUNCTION:	u.myFunction = NULL;		break;
				case RVT_NODE:		u.myNode = NULL;			break;
				case RVT_DEREF:
				case RVT_EXPR:
				case RVT_TEXT:
				case RVT_TO:
				case RVT_SCRIPT:
				case RVT_STRING:
					u.myString = s ? strdup(s) : NULL;
					break;
			}
		}

		Type			getType() const		{ return myType; }
		const char*		getString() const	{ return u.myString; }
		RawFunction*	getFunction()		{ return u.myFunction; }
		bool			emit(Fusion::File* file, RawProto* proto, const Fusion::String& fieldName, bool preComma, uint32_t i, int indent);

	private:
		Type			myType;
		union {
			double			myDouble;
			int32_t			myInt32;
			bool			myBoolean;
			const char*		myString;
			RawNode*		myNode;
			RawFunction*	myFunction;
		} u;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawRoute
	//
	//  container for explicit route declarations
	//
	//////////////////////////////////////////////////////////////////////////////

	class RawRoute {
	public:
		RawRoute(const Fusion::String& fromExpr, bool isDO, const Fusion::String& toExpr)
		{
			myFromExpr = fromExpr;
			myToValue.set(isDO ? RawValue::RVT_SCRIPT : Emma::RawValue::RVT_TO, toExpr);
		}

		bool	emit(Fusion::File* file, RawProto* proto, int indent);

	private:
		Fusion::String	myFromExpr;
		RawValue			myToValue;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawFunction
	//
	//  container for function declarations
	//
	//////////////////////////////////////////////////////////////////////////////

	class RawFunction {
	protected:
		~RawFunction()		{ }

	public:
		RawFunction(const Fusion::String& name) : myHasEllipsis(false), myRefCount(0), myName(name)		{ }

		void	ref()
		{
			assert(myRefCount >= 0);
			myRefCount++;
		}

		void	unref()
		{
			assert(myRefCount > 0);
			if (--myRefCount <= 0)
				delete this;
		}

		bool	emit(Fusion::File* file, RawProto* proto, int indent);

		void	setHasEllipsis(bool b)						{ myHasEllipsis = b; }
		void	setScript(const Fusion::String& s)		{ myScript = s; }
		void	addArg(const Fusion::String& s)			{ myArgs.append(s); }

	private:
		int32_t								myRefCount;
		bool								myHasEllipsis;
		Fusion::String					myName;
		Fusion::Vector<Fusion::String>	myArgs;
		Fusion::String					myScript;

	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawField
	//
	//  container for field declarations
	//
	//////////////////////////////////////////////////////////////////////////////

	class RawField {
	public:
		EMMA_EXPORT RawField(const Fusion::String& name, const Fusion::String& type);

		EMMA_EXPORT void				append(const Fusion::String& v)	{ myValues.append().set(v.getString()); }
		EMMA_EXPORT void				append(double v)		{ myValues.append().set(v); }
		EMMA_EXPORT void				append(int32_t v)		{ myValues.append().set(v);	}
		EMMA_EXPORT void				append(bool v)			{ myValues.append().set(v);	}
		EMMA_EXPORT void				append(RawNode* v)		{ myValues.append().set(v); }
		EMMA_EXPORT void				append(RawFunction* v)	{ myValues.append().set(v); }
		EMMA_EXPORT void				append()				{ myValues.append().set(); }

		EMMA_EXPORT void				appendBracket(bool open)
		{
			myValues.append().set(open ? RawValue::RVT_OPENBRACKET : RawValue::RVT_CLOSEBRACKET);
		}

		EMMA_EXPORT void				appendDeref(const Fusion::String& v)
		{
			myValues.append().set(RawValue::RVT_DEREF, v.getString());
		}

		EMMA_EXPORT void				appendExpr(const Fusion::String& expr)
		{
			myValues.append().set(RawValue::RVT_EXPR, expr.getString());
		}

		EMMA_EXPORT bool	emit(Fusion::File* file, RawProto* proto, bool definition, int indent);

		EMMA_EXPORT const Fusion::String& getName() const		{ return myName; }

		void addFunction(const Fusion::String& name)
		{
			append(new RawFunction(name));
		}

		void setFunctionScript(const Fusion::String& s)
		{
			if (myValues.empty() || myValues[myValues.getNum()-1].getType() != RawValue::RVT_FUNCTION)
				return;
			myValues[myValues.getNum()-1].getFunction()->setScript(s);
		}

		void addFunctionArg(const Fusion::String& s)
		{
			if (myValues.empty() || myValues[myValues.getNum()-1].getType() != RawValue::RVT_FUNCTION)
				return;
			myValues[myValues.getNum()-1].getFunction()->addArg(s);
		}

		void setFunctionHasEllipsis(bool f)
		{
			if (myValues.empty() || myValues[myValues.getNum()-1].getType() != RawValue::RVT_FUNCTION)
				return;
			myValues[myValues.getNum()-1].getFunction()->setHasEllipsis(f);
		}

	private:
		Fusion::String			myName, myType;
		Fusion::Vector<RawValue>	myValues;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawNode
	//
	//  container for nodes
	//
	//////////////////////////////////////////////////////////////////////////////

	class RawNode {
	public:
		RawNode() : myRefCount(0) { }

		bool	emit(Fusion::File* file, RawProto*proto, int indent);

		void	ref()
		{
			assert(myRefCount >= 0);
			myRefCount++;
		}

		void	unref()
		{
			assert(myRefCount > 0);
			if (--myRefCount <= 0)
				delete this;
		}

		void						setDEFName(const Fusion::String& name)		{ myDEFName = name; }
		const Fusion::String&		getDEFName()								{ return myDEFName; }

		void						setTypeName(const Fusion::String& name)		{ myTypeName = name; }
		const Fusion::String&		getTypeName()								{ return myTypeName; }

		void						setURL(const Fusion::String& url)			{ myURL = url; }
		const Fusion::String&		getURL()									{ return myURL; }

		Fusion::Vector<RawField*>&	getFields()									{ return myFields; }

		void appendField(RawField* field)
		{
			myFields.append(field);
		}

		void appendContent(RawNode* node)
		{
			myNodes.append(node);
		}

	protected:
		~RawNode()
		{
			for (uint32_t i = 0; i < myFields.getNum(); ++i)
				if (myFields[i] != NULL)
					delete myFields[i];
		}

	private:
		int32_t						myRefCount;
		Fusion::String				myTypeName, myDEFName, myURL;
		Fusion::Vector<RawField*>	myFields;
		Fusion::Vector<RawNode*>	myNodes;
	};

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: RawProto
	//
	//  container for prototypes, including top-level proto
	//
	//////////////////////////////////////////////////////////////////////////////

	class RawProto {
	public:
		EMMA_EXPORT RawProto() : myExpose(NULL) { }

		EMMA_EXPORT ~RawProto()
		{
			for (uint32_t i = 0; i < myContent.getNum(); ++i)
				if (myContent[i] != NULL)
					myContent[i]->unref();

			for (uint32_t i = 0; i < myRoutes.getNum(); ++i)
				if (myRoutes[i] != NULL)
					delete myRoutes[i];

			for (uint32_t i = 0; i < myFields.getNum(); ++i)
				if (myFields[i] != NULL)
					delete myFields[i];

			for (uint32_t i = 0; i < myProtos.getNum(); ++i)
				if (myProtos[i] != NULL)
					delete myProtos[i];

			for (uint32_t i = 0; i < myFunctions.getNum(); ++i)
				if (myFunctions[i] != NULL)
					myFunctions[i]->unref();
			if (myExpose != NULL)
				myExpose->unref();
		}

		EMMA_EXPORT void addRoute(const Fusion::String& fromExpr, bool isDO, const Fusion::String& toExpr)
		{
			myRoutes.append(new RawRoute(fromExpr, isDO, toExpr));
		}

		void addScriptText(const Fusion::String& script)
		{
			myScriptText += script;
		}

		void addFunction(const Fusion::String& name)
		{
			appendFunction(new RawFunction(name));
		}

		void setFunctionScript(const Fusion::String& s)
		{
			if (myFunctions.empty())
				return;
			myFunctions[myFunctions.getNum()-1]->setScript(s);
		}

		void addFunctionArg(const Fusion::String& s)
		{
			if (myFunctions.empty())
				return;
			myFunctions[myFunctions.getNum()-1]->addArg(s);
		}

		void setFunctionHasEllipsis(bool f)
		{
			if (myFunctions.empty())
				return;
			myFunctions[myFunctions.getNum()-1]->setHasEllipsis(f);
		}

		EMMA_EXPORT void setExpose(RawNode* n){
			if (myExpose != NULL)
				myExpose->unref();
			myExpose = n;
			if (myExpose != NULL)
				myExpose->ref();
		}

		EMMA_EXPORT bool	emit(Fusion::File* file, int indent);

		EMMA_EXPORT void	appendContent(RawNode* node)
		{
			if (node != NULL)
				node->ref();
			myContent.append(node);
		}

		EMMA_EXPORT void	appendFunction(RawFunction* func)
		{
			if (func != NULL)
				func->ref();
			myFunctions.append(func);
		}

		void appendField(RawField* field)
		{
			myFields.append(field);
		}

		void appendProto(RawProto* proto)
		{
			myProtos.append(proto);
		}

		void setName(const Fusion::String& name)					{ myName = name; }
		Fusion::String getName() const								{ return myName; }

		void setURL(const Fusion::String& url)						{ myURL = url; }

		EMMA_EXPORT Fusion::Vector<RawNode*>&		getContent()		{ return myContent; }

		void	addImplement(const Fusion::String& name, const Fusion::String& id)
		{
			myImplements.insert(name, id);
		}

	private:
		Fusion::OrderedArray<Fusion::String, Fusion::String>		myImplements;

		Fusion::Vector<RawRoute*>		myRoutes;
		Fusion::Vector<RawNode*>		myContent;
		Fusion::Vector<RawFunction*>	myFunctions;
		Fusion::String				myName;
		Fusion::Vector<RawField*>		myFields;
		Fusion::Vector<RawProto*>		myProtos;
		Fusion::String				myURL;
		RawNode*						myExpose;
		Fusion::String				myScriptText;
	};
}
