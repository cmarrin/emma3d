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

namespace Emma {

	/** The base interface to use Emma
	@remarks
		A client should first call createApplication to use Emma
		Then createInstance should be called to create an instance of Emma
	*/
	class EMMA_EXPORT IBaseApp
	{
	public :
		/** Creates the singleton application object and returns
		@remarks
			A client should first get this object to use Emma
		*/
		static IBaseApp* createBaseApp(const Fusion::String& appPath);
		
		/** A client should call this last
		@remarks
			Returns false if there are still instances that are not destroyed
		*/
		virtual Fusion::ResultType destroyBaseApp()=0;
		
		/** This method creates a new instance of Emma
		@remarks	
			A client can create many instances of Emma
		*/
		virtual IInstance* createInstance(const Fusion::String& filename, const Fusion::String& evalstr)=0;

		/** This cleans up the resources used by this instance
		@remarks
			This method destroys the Instance object so the
			IInstance pointer cannot be used and should be set to NULL after this call.
		*/
		virtual Fusion::ResultType destroyInstance(IInstance*)=0;
	};

} // end namespace

