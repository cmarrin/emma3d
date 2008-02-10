/*-------------------------------------------------------------------------
This source file is a part of Fusion

For the latest info, see http://www.emma3d.org/

Copyright (c) 2006, Murat Aktihanoglu, Chris Marrin, Rob Myers
All rights reserved.

Redistribution and use in source and binary forms, with or without 
modification, are permitted provided that the following conditions are met:

    - Redistributions of source code must retain the above copyright notice, 
	  this list of conditions and the following disclaimer.
	  
    - Redistributions in binary form must reproduce the above copyright 
	  notice, this list of conditions and the following disclaimer in the 
	  documentation and/or other materials provided with the distribution.
	  
    - Neither the name of the <ORGANIZATION> nor the names of its 
	  contributors may be used to endorse or promote products derived from 
	  this software without specific prior written permission.
	  
THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" 
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE 
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE 
ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE 
LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR 
CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF 
SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS 
INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN 
CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) 
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE 
POSSIBILITY OF SUCH DAMAGE.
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
		Date() : myValue(0) { }
		virtual ~Date() { }

	public:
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
