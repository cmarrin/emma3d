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

#include "EmmaMFRotation.h"

using namespace Emma;
using namespace Fusion;

ResultType
MFRotation::initializeClass()
{
	return OK;
}

ResultType
MFRotation::finalizeClass()
{
	return OK;
}

bool
MFRotation::get1Value(int32_t i, Value& val) const
{
	if (i < 0 || i >= (int32_t) myValue.getNum())
		return false;

	Rotation v;
	get1Value(i, v);
	val.setValue(v);
	return true;
}
