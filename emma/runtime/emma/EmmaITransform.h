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

#include "FusionValue.h"

#define ITRANSFORM "{ get_translation='', set_translation='' }"

namespace Emma {

	/** interface implemented by any node that is derived from TransformNode
	*/
	class ITransform
	{
	public :
		virtual Fusion::Value get_translation()=0;
		virtual void  set_translation(Fusion::Value)=0;
		virtual Fusion::Value get_rotation()=0;
		virtual void  set_rotation(Fusion::Value)=0;
		virtual Fusion::Value get_scale()=0;
		virtual void  set_scale(Fusion::Value)=0;
		virtual Fusion::Value get_visible()=0;
		virtual void  set_visible(Fusion::Value)=0;
		virtual Fusion::Value get_pickable()=0;
		virtual void  set_pickable(Fusion::Value)=0;
	};

} // end namespace

