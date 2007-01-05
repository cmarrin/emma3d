/*-------------------------------------------------------------------------
This source file is a part of Fusion
(Javascript/Lua Object Model System)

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

#include "Fusion.h"
#include "FusionObject.h"

namespace Fusion {

	//////////////////////////////////////////////////////////////////////////////
	//
	//  Class: Date
	//
	//  ECMAScript Date object
	//
	//////////////////////////////////////////////////////////////////////////////

		#ifdef CDK
		/// Date provides an ECMAScript-compatible Date object.
		#endif //CDK

		#ifdef SDK
		/// Date provides an ECMAScript-compatible Date object.
		/// @remarks Base class <i>none</i>
		/// @author Chris Marrin @date 1/5/2006
		#endif // SDK

	class Date : public Object {
	protected:
		virtual ~Date() { }

	public:
		Date() : myValue(0) { }

		DECLARE_CLASS(Date, Object);

		virtual ResultType	initialize(int32_t nargs);
		
		virtual Fusion::ResultType	toString(Fusion::String& s) const	{ s = toLocaleString(); return OK; }

		double	getDate() const;
		double	getUTCDate() const;
		double	getDay() const;
		double	getUTCDay() const;
		double	getHours() const;
		double	getUTCHours() const;
		double	getMinutes() const;
		double	getUTCMinutes() const;
		double	getMonth() const;
		double	getUTCMonth() const;
		double	getSeconds() const;
		double	getUTCSeconds() const;
		double	getMilliseconds() const;
		double	getUTCMilliseconds() const;
		double	getTime() const;
		double	getTimezoneOffset() const;
		double	getFullYear() const;
		double	getUTCFullYear() const;

		void	setDate(double v);
		void	setUTCDate(double v);
		void	setHours(double v);
		void	setUTCHours(double v);
		void	setMinutes(double v);
		void	setUTCMinutes(double v);
		void	setMonth(double v);
		void	setUTCMonth(double v);
		void	setSeconds(double v);
		void	setUTCSeconds(double v);
		void	setMilliseconds(double v);
		void	setUTCMilliseconds(double v);
		void	setTime(double v);
		void	setFullYear(double v);
		void	setUTCFullYear(double v);

		Fusion::String	toUTCString() const;
		Fusion::String	toDateString() const;
		Fusion::String	toTimeString() const;
		Fusion::String	toLocaleString() const;

		double	parse(const Fusion::String&) const;
		double	UTC(Fusion::Args& args) const;

	protected:
		double				_getCurrentTime() const;
		Fusion::String	_getDateString(double t, const Fusion::String& format) const;
		double				_getDSTAdjustment(double t) const;

	private:
		double	myValue;
		static double  myLocalTZA;
	};
}
