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
#include "EmmaNode.h"
#include "EmmaIMaterial.h"
#include "EmmaIRenderable.h"

namespace Emma {
	
	#ifdef CDK
	/// MaterialNode
	/// <b>Authoring Interface:</b>
	/// @code
	/// MaterialNode {
	/// }
	/// @endcode
	///
	/// <p>
	/// <b>Functionality:</b>
	/// <p>
	/// XXX To be written
	/// </p>
	#endif //CDK

	#ifdef SDK
	/// MaterialNode
	/// <p>
	/// @remarks Base class Node
	/// @author Murat Aktihanoglu @date 6/8/2005
	#endif // SDK
	
	class MaterialNode : public Node, public IMaterial {
	public:
		MaterialNode() : myRenderable(NULL) { }
		virtual ~MaterialNode() 
		{ 
			if (myRenderable)
			{ 
				myRenderable->finalize(); 
				myRenderable=NULL; 
			}
		}

		DECLARE_CLASS(MaterialNode, Node);

		// implementing interface IMaterial
		//Material will override this, MaterialInline can use this
		virtual Fusion::Value get_material() 
		{ 
			if ( myRenderable )
			{
				return myRenderable->getMaterialName();
			}
			return Fusion::Value("");
		}
		virtual void		  set_material(Fusion::Value v) 
		{ 
			setProperty("name",v);
		}
		virtual void		  addGeometry(Fusion::IObject* obj);
		virtual void		  removeGeometry(Fusion::IObject* obj);
		// end of implementing interface IMaterial

		virtual Fusion::ResultType	beginFieldFiring(const char* property, const Fusion::Value& value) { return Fusion::FAILED; }

		IRenderable*		getIRenderable() { return myRenderable; }

	protected:
		void				_updateGeometry();

		IRenderable*		myRenderable;
	};
}