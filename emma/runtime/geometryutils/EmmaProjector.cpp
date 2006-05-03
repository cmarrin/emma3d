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

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// This uses code extracted from SGI's OpenInventor code, from the file:
// lib/database/src/sb/projectors/SbProjector.c++
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

#include "EmmaProjector.h"
#include "EmmaLine.h"
#include "EmmaMatrix.h"
#include "FusionVec2f.h"
	
using namespace Emma;
using namespace Fusion;
	
Projector::Projector()
{
    setWorkingSpace(Matrix::getIdentityMatrix());
}

void
Projector::setViewVolume(const ViewVolume &vol)
{
    viewVol = vol;
}

void
Projector::setWorkingSpace(const Matrix &space)
{
    workingToWorld = space;
    worldToWorking = workingToWorld.inverse();
}

Line
Projector::getWorkingLine(const Vec2f &point) const
{
    // First project the line to the world space line, then tranform
    // that line into working space.

    Line worldLine;
    viewVol.projectPointToLine(point, worldLine);

    Line workingLine;
    worldToWorking.multLineMatrix(worldLine, workingLine);

    return workingLine;
}


