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

namespace Emma {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Stream
	//
	//  Stream class for loading media
	//
	//////////////////////////////////////////////////////////////////////////////
		
		#ifdef CDK
		/// Stream provides an interface for loading external media.
		#endif //CDK

		#ifdef SDK
		/// Stream provides an interface for loading external media.
		/// @remarks Base class Object
		/// @author Chris Marrin @date 5/19/2005
		#endif // SDK

	class Stream : public Fusion::Object {
	protected:
		EMMA_EXPORT virtual ~Stream()
		{
			setObject(NULL);
		}

	public:
		EMMA_EXPORT Stream() : myObject(0),myFileBase("") { }

		DECLARE_CLASS_LINKAGE(EMMA_EXPORT, Stream, Object);
		
		EMMA_EXPORT virtual Fusion::ResultType	initialize();

		EMMA_EXPORT virtual bool		setStatus(const Fusion::String& status);

		EMMA_EXPORT virtual Fusion::IObject*	renderImage(int32_t i=0)		{ return NULL; }
		EMMA_EXPORT virtual Fusion::IObject*	renderSound(int32_t i=0)		{ return NULL; }
		EMMA_EXPORT virtual Fusion::IObject*	renderObject(int32_t i=0)		{ return getObject(); }

		EMMA_EXPORT Fusion::String			getFileBase() const				{ return myFileBase; }

	protected:
		EMMA_EXPORT void				setFileBase(const Fusion::String& s)	{ myFileBase = s; }
		EMMA_EXPORT void				setObject(Fusion::IObject* obj);
		EMMA_EXPORT IObject*			getObject();


	private:
		Fusion::String	myFileBase;
		int32_t				myObject;
	};

}
