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

#include "FusionDate.h"
#include "FusionArgs.h"
#include "FusionValue.h"

// This code is taken from SpiderMonkey

#define jsdouble		double
#define jsint			int32_t
#define intN			int32_t
#define JSBool			bool
#define int64			int64_t

#define HalfTimeDomain  8.64e15
#define HoursPerDay     24.0
#define MinutesPerDay   (HoursPerDay * MinutesPerHour)
#define MinutesPerHour  60.0
#define SecondsPerDay   (MinutesPerDay * SecondsPerMinute)
#define SecondsPerHour  (MinutesPerHour * SecondsPerMinute)
#define SecondsPerMinute 60.0

#define msPerDay        (SecondsPerDay * msPerSecond)
#define msPerHour       (SecondsPerHour * msPerSecond)
#define msPerMinute     (SecondsPerMinute * msPerSecond)
#define msPerSecond     1000.0

#define Day(t)          floor((t) / msPerDay)

static jsdouble
TimeWithinDay(jsdouble t)
{
    jsdouble result;
    result = fmod(t, msPerDay);
    if (result < 0)
	result += msPerDay;
    return result;
}

#define DaysInYear(y)   ((y) % 4 == 0 && ((y) % 100 || ((y) % 400 == 0))  \
			 ? 366 : 365)

/* math here has to be f.p, because we need
 *  floor((1968 - 1969) / 4) == -1
 */
#define DayFromYear(y)  (365 * ((y)-1970) + floor(((y)-1969)/4.0)            \
			 - floor(((y)-1901)/100.0) + floor(((y)-1601)/400.0))
#define TimeFromYear(y) (DayFromYear(y) * msPerDay)

static jsint
YearFromTime(jsdouble t)
{
    jsint y = (jsint) floor(t /(msPerDay*365.2425)) + 1970;
    jsdouble t2 = (jsdouble) TimeFromYear(y);

    if (t2 > t) {
        y--;
    } else {
        if (t2 + msPerDay * DaysInYear(y) <= t)
            y++;
    }
    return y;
}

#define InLeapYear(t)   (JSBool) (DaysInYear(YearFromTime(t)) == 366)

#define DayWithinYear(t, year) ((intN) (Day(t) - DayFromYear(year)))

/*
 * The following array contains the day of year for the first day of
 * each month, where index 0 is January, and day 0 is January 1.
 */
static jsdouble firstDayOfMonth[2][12] = {
    {0.0, 31.0, 59.0, 90.0, 120.0, 151.0, 181.0, 212.0, 243.0, 273.0, 304.0, 334.0},
    {0.0, 31.0, 60.0, 91.0, 121.0, 152.0, 182.0, 213.0, 244.0, 274.0, 305.0, 335.0}
};

#define DayFromMonth(m, leap) firstDayOfMonth[leap][(intN)m];

static intN
MonthFromTime(jsdouble t)
{
    intN d, step;
    jsint year = YearFromTime(t);
    d = DayWithinYear(t, year);

    if (d < (step = 31))
	return 0;
    step += (InLeapYear(t) ? 29 : 28);
    if (d < step)
	return 1;
    if (d < (step += 31))
	return 2;
    if (d < (step += 30))
	return 3;
    if (d < (step += 31))
	return 4;
    if (d < (step += 30))
	return 5;
    if (d < (step += 31))
	return 6;
    if (d < (step += 31))
	return 7;
    if (d < (step += 30))
	return 8;
    if (d < (step += 31))
	return 9;
    if (d < (step += 30))
	return 10;
    return 11;
}

static intN
DateFromTime(jsdouble t)
{
    intN d, step, next;
    jsint year = YearFromTime(t);
    d = DayWithinYear(t, year);

    if (d <= (next = 30))
	return d + 1;
    step = next;
    next += (InLeapYear(t) ? 29 : 28);
    if (d <= next)
	return d - step;
    step = next;
    if (d <= (next += 31))
	return d - step;
    step = next;
    if (d <= (next += 30))
	return d - step;
    step = next;
    if (d <= (next += 31))
	return d - step;
    step = next;
    if (d <= (next += 30))
	return d - step;
    step = next;
    if (d <= (next += 31))
	return d - step;
    step = next;
    if (d <= (next += 31))
	return d - step;
    step = next;
    if (d <= (next += 30))
	return d - step;
    step = next;
    if (d <= (next += 31))
	return d - step;
    step = next;
    if (d <= (next += 30))
	return d - step;
    step = next;
    return d - step;
}

static intN
WeekDay(jsdouble t)
{
    jsint result;
    result = (jsint) Day(t) + 4;
    result = result % 7;
    if (result < 0)
	result += 7;
    return (intN) result;
}

#define AdjustTime(t)   fmod(myLocalTZA + _getDSTAdjustment(t), msPerDay)

#define LocalTime(t)    ((t) + AdjustTime(t))

#define UTCTime(t)		((t) - AdjustTime((t)-myLocalTZA))

static intN
HourFromTime(jsdouble t)
{
    intN result = (intN) fmod(floor(t/msPerHour), HoursPerDay);
    if (result < 0)
	result += (intN)HoursPerDay;
    return result;
}

static intN
MinFromTime(jsdouble t)
{
    intN result = (intN) fmod(floor(t / msPerMinute), MinutesPerHour);
    if (result < 0)
	result += (intN)MinutesPerHour;
    return result;
}

static intN
SecFromTime(jsdouble t)
{
    intN result = (intN) fmod(floor(t / msPerSecond), SecondsPerMinute);
    if (result < 0)
	result += (intN)SecondsPerMinute;
    return result;
}

static intN
msFromTime(jsdouble t)
{
    intN result = (intN) fmod(t, msPerSecond);
    if (result < 0)
	result += (intN)msPerSecond;
    return result;
}

#define MakeTime(hour, min, sec, ms) \
(((hour * MinutesPerHour + min) * SecondsPerMinute + sec) * msPerSecond + ms)

static jsdouble
MakeDay(jsdouble year, jsdouble month, jsdouble date)
{
    jsdouble result;
    JSBool leap;
    jsdouble yearday;
    jsdouble monthday;

    year += floor(month / 12);

    month = fmod(month, 12.0);
    if (month < 0)
	month += 12;

    leap = (DaysInYear((jsint) year) == 366);

    yearday = floor(TimeFromYear(year) / msPerDay);
    monthday = DayFromMonth(month, leap);

    result = yearday
	     + monthday
	     + date - 1;
    return result;
}

#define MakeDate(day, time) (day * msPerDay + time)

#define TIMECLIP(d) ((JSDOUBLE_IS_FINITE(d) \
		      && !((d < 0 ? -d : d) > HalfTimeDomain)) \
		     ? js_DoubleToInteger(d + (+0.)) : *cx->runtime->jsNaN)

/* find UTC time from given date... no 1900 correction! */
static jsdouble
date_msecFromDate(jsdouble year, jsdouble mon, jsdouble mday, jsdouble hour,
		  jsdouble min, jsdouble sec, jsdouble msec)
{
    jsdouble day;
    jsdouble msec_time;
    jsdouble result;

    day = MakeDay(year, mon, mday);
    msec_time = MakeTime(hour, min, sec, msec);
    result = MakeDate(day, msec_time);
    return result;
}

using namespace Fusion;

double Date::myLocalTZA = M_NAN;

ResultType
Date::initializeClass()
{
	registerFunction("getDate", &Date::getDate);
	registerFunction("getUTCDate", &Date::getUTCDate);
	registerFunction("getDay", &Date::getDay);
	registerFunction("getUTCDay", &Date::getUTCDay);
	registerFunction("getHours", &Date::getHours);
	registerFunction("getUTCHours", &Date::getUTCHours);
	registerFunction("getMinutes", &Date::getMinutes);
	registerFunction("getUTCMinutes", &Date::getUTCMinutes);
	registerFunction("getMonth", &Date::getMonth);
	registerFunction("getUTCMonth", &Date::getUTCMonth);
	registerFunction("getSeconds", &Date::getSeconds);
	registerFunction("getUTCSeconds", &Date::getUTCSeconds);
	registerFunction("getMilliseconds", &Date::getMilliseconds);
	registerFunction("getUTCMilliseconds", &Date::getUTCMilliseconds);
	registerFunction("getTime", &Date::getTime);
	registerFunction("getTimezoneOffset", &Date::getTimezoneOffset);
	registerFunction("getFullYear", &Date::getFullYear);
	registerFunction("getUTCFullYear", &Date::getUTCFullYear);
	registerFunction("setDate", &Date::setDate);
	registerFunction("setUTCDate", &Date::setUTCDate);
	registerFunction("setHours", &Date::setHours);
	registerFunction("setUTCHours", &Date::setUTCHours);
	registerFunction("setMinutes", &Date::setMinutes);
	registerFunction("setUTCMinutes", &Date::setUTCMinutes);
	registerFunction("setMonth", &Date::setMonth);
	registerFunction("setUTCMonth", &Date::setUTCMonth);
	registerFunction("setSeconds", &Date::setSeconds);
	registerFunction("setUTCSeconds", &Date::setUTCSeconds);
	registerFunction("setMilliseconds", &Date::setMilliseconds);
	registerFunction("setUTCMilliseconds", &Date::setUTCMilliseconds);
	registerFunction("setTime", &Date::setTime);
	registerFunction("setFullYear", &Date::setFullYear);
	registerFunction("setUTCFullYear", &Date::setUTCFullYear);

	registerFunction("toUTCString", &Date::toUTCString);
	registerFunction("toDateString", &Date::toDateString);
	registerFunction("toTimeString", &Date::toTimeString);
	registerFunction("toLocaleString", &Date::toLocaleString);
	registerFunction("toLocaleDateString", &Date::toDateString);
	registerFunction("toLocaleTimeString", &Date::toTimeString);

	registerFunction("parse", &Date::parse);
	registerFunction("UTC", &Date::UTC);

	return OK;
}

ResultType
Date::finalizeClass()
{
	return OK;
}

ResultType
Date::initialize(int32_t nargs)
{
	// init myLocalTZA. This is done with some hackery. We take the current time
	// and convert it into a date string. Then we parse that string and the result
	// is in UTC. Subtract the two and we're set.
	if (IS_NAN(myLocalTZA)) {
		double t = _getCurrentTime();
		String tzs = _getDateString(t, "%c");
		tzs += " utc";
		double tt = parse(tzs);
		myLocalTZA = tt - t;
	}

	// If there are no params, a Date object with the current time is created.
	// If there is one param and it is a string, parse the string to produce a date.
	// Otherwise, convert the param to a number and set that as the time in ms.
	// Otherwise params are year, month, date, hours, minutes, seconds, ms. All
	// except year and month are optional.
	Value val;

	Args args(getEngine());

	if (nargs <= 0) {
		myValue = _getCurrentTime();
		return OK;
	}

	if (nargs <= 1) {
		Value val = args[-1];
		if (val.isString() || (val.isObject() && val.getObject()->isString())) {
			myValue = parse(val.getString());
		}
		else {
			myValue = val.getNumber();
		}
		return OK;
	}

	int32_t year, month;
	int32_t date = 1;
	int32_t hours = 0;
	int32_t minutes = 0;
	int32_t seconds = 0;
	int32_t ms = 0;

	year = args[-nargs].getInt32();
	month = args[-nargs+1].getInt32();

	if (nargs > 2) {
		date = args[-nargs+2].getInt32();
		if (nargs > 3) {
			hours = args[-nargs+3].getInt32();
			if (nargs > 4) {
				minutes = args[-nargs+4].getInt32();
				if (nargs > 5) {
					seconds = args[-nargs+5].getInt32();
					if (nargs > 6) {
						ms = args[-nargs+6].getInt32();
					}
				}
			}
		}
	}

	myValue = UTCTime(MakeDate(MakeDay(date, month, year), MakeTime(hours, minutes, seconds, ms)));
	
	return OK;
}

double
Date::_getDSTAdjustment(double t) const
{
	// TODO: CFM - need to implement this for getting DST
	return 0;
}

double
Date::_getCurrentTime() const
{
	// get the current time from os.time(), which may have been
	// overridden to get an application specific notion of time
	// Assumes time is UTC time
	Args args(getEngine());
	args.pushProperty("os");
	args.pushProperty("time", -1);
	args.call(0, 1);
	double t = args[-1].getNumber();
	args.pop(2);
	return t*1000;
}

String
Date::_getDateString(double t, const Fusion::String& format) const
{
	// get the date string from os.date()
	t /= 1000;
	Args args(getEngine());
	args.pushProperty("os");
	args.pushProperty("date", -1);
	args.push(format);
	args.push(t);
	args.call(2, 1);
	String s = args[-1].getString();
	args.pop(2);
	return s;
}

double
Date::getDate() const
{
    return DateFromTime(LocalTime(myValue));
}

double
Date::getUTCDate() const
{
    return DateFromTime(myValue);
}

double
Date::getDay() const
{
    return WeekDay(LocalTime(myValue));
}

double
Date::getUTCDay() const
{
    return WeekDay(myValue);
}

double
Date::getHours() const
{
    return HourFromTime(LocalTime(myValue));
}

double
Date::getUTCHours() const
{
    return HourFromTime(myValue);
}

double
Date::getMinutes() const
{
    return MinFromTime(LocalTime(myValue));
}

double
Date::getUTCMinutes() const
{
    return MinFromTime(myValue);
}

double
Date::getMonth() const
{
    return MonthFromTime(LocalTime(myValue));
}

double
Date::getUTCMonth() const
{
    return MonthFromTime(myValue);
}

double
Date::getSeconds() const
{
    return SecFromTime(LocalTime(myValue));
}

double
Date::getUTCSeconds() const
{
    return SecFromTime(myValue);
}

double
Date::getMilliseconds() const
{
    return msFromTime(LocalTime(myValue));
}

double
Date::getUTCMilliseconds() const
{
    return msFromTime(myValue);
}

double
Date::getTime() const
{
	return myValue;
}

double
Date::getTimezoneOffset() const
{
    return (myValue - LocalTime(myValue)) / msPerMinute;
}

double
Date::getFullYear() const
{
    return YearFromTime(LocalTime(myValue));
}

double
Date::getUTCFullYear() const
{
    return YearFromTime(myValue);
}


void
Date::setDate(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				MonthFromTime(local),
				v,
				HourFromTime(local),
				MinFromTime(local),
				SecFromTime(local),
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCDate(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				MonthFromTime(myValue),
				v,
				HourFromTime(myValue),
				MinFromTime(myValue),
				SecFromTime(myValue),
				msFromTime(myValue));
}

void
Date::setHours(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				MonthFromTime(local),
				DateFromTime(local),
				v,
				MinFromTime(local),
				SecFromTime(local),
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCHours(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				MonthFromTime(myValue),
				DateFromTime(myValue),
				v,
				MinFromTime(myValue),
				SecFromTime(myValue),
				msFromTime(myValue));
}

void
Date::setMinutes(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				MonthFromTime(local),
				DateFromTime(local),
				HourFromTime(local),
				v,
				SecFromTime(local),
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCMinutes(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				MonthFromTime(myValue),
				DateFromTime(myValue),
				HourFromTime(myValue),
				v,
				SecFromTime(myValue),
				msFromTime(myValue));
}

void
Date::setMonth(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				v,
				DateFromTime(local),
				HourFromTime(local),
				MinFromTime(local),
				SecFromTime(local),
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCMonth(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				v,
				DateFromTime(myValue),
				HourFromTime(myValue),
				MinFromTime(myValue),
				SecFromTime(myValue),
				msFromTime(myValue));
}

void
Date::setSeconds(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				MonthFromTime(local),
				DateFromTime(local),
				HourFromTime(local),
				MinFromTime(local),
				v,
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCSeconds(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				MonthFromTime(myValue),
				DateFromTime(myValue),
				HourFromTime(myValue),
				MinFromTime(myValue),
				v,
				msFromTime(myValue));
}

void
Date::setMilliseconds(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				YearFromTime(local),
				MonthFromTime(local),
				DateFromTime(local),
				HourFromTime(local),
				MinFromTime(local),
				SecFromTime(local),
				v);
	myValue = UTCTime(local);
}

void
Date::setUTCMilliseconds(double v)
{
	myValue = date_msecFromDate(
				YearFromTime(myValue),
				MonthFromTime(myValue),
				DateFromTime(myValue),
				HourFromTime(myValue),
				MinFromTime(myValue),
				SecFromTime(myValue),
				v);
}

void
Date::setTime(double v)
{
	myValue = v;
}

void
Date::setFullYear(double v)
{
	double local = LocalTime(myValue);

	local = date_msecFromDate(
				v,
				MonthFromTime(local),
				DateFromTime(local),
				HourFromTime(local),
				MinFromTime(local),
				SecFromTime(local),
				msFromTime(local));
	myValue = UTCTime(local);
}

void
Date::setUTCFullYear(double v)
{
	myValue = date_msecFromDate(
				v,
				MonthFromTime(myValue),
				DateFromTime(myValue),
				HourFromTime(myValue),
				MinFromTime(myValue),
				SecFromTime(myValue),
				msFromTime(myValue));
}

String
Date::toUTCString() const
{
	// Date makes an adjustment for TZ, so we undo that here so we get the right UTC time
	return _getDateString(UTCTime(myValue), "%c");
}

String
Date::toLocaleString() const
{
	// Date makes an adjustment for TZ, so we just pass the UTC time here to get the local time
	return _getDateString(myValue, "%c");
}

String
Date::toDateString() const
{
	// Date makes an adjustment for TZ, so we just pass the UTC time here to get the local time
	return _getDateString(myValue, "%x");
}

String
Date::toTimeString() const
{
	// Date makes an adjustment for TZ, so we just pass the UTC time here to get the local time
	return _getDateString(myValue, "%X");
}

static const char* wtb[] = {
    "am", "pm",
    "monday", "tuesday", "wednesday", "thursday", "friday",
    "saturday", "sunday",
    "january", "february", "march", "april", "may", "june",
    "july", "august", "september", "october", "november", "december",
    "gmt", "ut", "utc",
    "est", "edt",
    "cst", "cdt",
    "mst", "mdt",
    "pst", "pdt"
    /* time zone table needs to be expanded */
};

static int ttb[] = {
    -1, -2, 0, 0, 0, 0, 0, 0, 0,       /* AM/PM */
    2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
    10000 + 0, 10000 + 0, 10000 + 0,   /* GMT/UT/UTC */
    10000 + 5 * 60, 10000 + 4 * 60,    /* EST/EDT */
    10000 + 6 * 60, 10000 + 5 * 60,    /* CST/CDT */
    10000 + 7 * 60, 10000 + 6 * 60,    /* MST/MDT */
    10000 + 8 * 60, 10000 + 7 * 60     /* PST/PDT */
};

/* helper for date_parse */
static bool
date_regionMatches(const char* s1, int s1off, const char* s2, size_t s2off,
				   size_t count, bool ignoreCase)
{
	bool result = false;
	/* return true if matches, otherwise, false */

	while (count > 0 && s1[s1off] && s2[s2off]) {
		if (ignoreCase) {
			if (::tolower((char)s1[s1off]) != tolower(s2[s2off])) {
				break;
			}
		} else {
			if ((char)s1[s1off] != s2[s2off]) {
				break;
			}
		}
		s1off++;
		s2off++;
		count--;
	}

	if (count == 0) {
		result = true;
	}

	return result;
}

double
Date::parse(const Fusion::String& str) const
{
	double msec;

	const char *s = str.getString();
	size_t limit = str.getLength();
	size_t i = 0;
	int year = -1;
	int mon = -1;
	int mday = -1;
	int hour = -1;
	int min = -1;
	int sec = -1;
	int c = -1;
	int n = -1;
	double tzoffset = -1;
	int prevc = 0;
	bool seenplusminus = false;

	if (limit == 0)
		goto syntax;
	while (i < limit) {
		c = s[i];
		i++;
		if (c <= ' ' || c == ',' || c == '-') {
			if (c == '-' && '0' <= s[i] && s[i] <= '9') {
				prevc = c;
			}
			continue;
		}
		if (c == '(') { /* comments) */
			int depth = 1;
			while (i < limit) {
				c = s[i];
				i++;
				if (c == '(') depth++;
				else if (c == ')')
					if (--depth <= 0)
						break;
			}
			continue;
		}
		if ('0' <= c && c <= '9') {
			n = c - '0';
			while (i < limit && '0' <= (c = s[i]) && c <= '9') {
				n = n * 10 + c - '0';
				i++;
			}

			/* allow TZA before the year, so
			* 'Wed Nov 05 21:49:11 GMT-0800 1997'
			* works */

			/* uses of seenplusminus allow : in TZA, so Java
			* no-timezone style of GMT+4:30 works
			*/

			if ((prevc == '+' || prevc == '-')/*  && year>=0 */) {
				/* make ':' case below change tzoffset */
				seenplusminus = true;

				/* offset */
				if (n < 24)
					n = n * 60; /* EG. "GMT-3" */
				else
					n = n % 100 + n / 100 * 60; /* eg "GMT-0430" */
				if (prevc == '+')       /* plus means east of GMT */
					n = -n;
				if (tzoffset != 0 && tzoffset != -1)
					goto syntax;
				tzoffset = n;
			} else if (n >= 70 ||
				(prevc == '/' && mon >= 0 && mday >= 0 && year < 0)) {
					if (year >= 0)
						goto syntax;
					else if (c <= ' ' || c == ',' || c == '/' || i >= limit)
						year = n < 100 ? n + 2000 : n;
					else
						goto syntax;
				} else if (c == ':') {
					if (hour < 0)
						hour = /*byte*/ n;
					else if (min < 0)
						min = /*byte*/ n;
					else
						goto syntax;
				} else if (c == '/') {
					if (mon < 0)
						mon = /*byte*/ n-1;
					else if (mday < 0)
						mday = /*byte*/ n;
					else
						goto syntax;
				} else if (i < limit && c != ',' && c > ' ' && c != '-') {
					goto syntax;
				} else if (seenplusminus && n < 60) {  /* handle GMT-3:30 */
					if (tzoffset < 0)
						tzoffset -= n;
					else
						tzoffset += n;
				} else if (hour >= 0 && min < 0) {
					min = /*byte*/ n;
				} else if (min >= 0 && sec < 0) {
					sec = /*byte*/ n;
				} else if (mday < 0) {
					mday = /*byte*/ n;
				} else {
					goto syntax;
				}
				prevc = 0;
		} else if (c == '/' || c == ':' || c == '+' || c == '-') {
			prevc = c;
		} else {
			size_t st = i - 1;
			int k;
			while (i < limit) {
				c = s[i];
				if (!(('A' <= c && c <= 'Z') || ('a' <= c && c <= 'z')))
					break;
				i++;
			}
			if (i <= st + 1)
				goto syntax;
			for (k = (sizeof(wtb)/sizeof(char*)); --k >= 0;)
				if (date_regionMatches(wtb[k], 0, s, st, i-st, true)) {
					int action = ttb[k];
					if (action != 0) {
						if (action < 0) {
							/*
							* AM/PM. Count 12:30 AM as 00:30, 12:30 PM as
							* 12:30, instead of blindly adding 12 if PM.
							*/
							assert(action == -1 || action == -2);
							if (hour > 12 || hour < 0) {
								goto syntax;
							} else {
								if (action == -1 && hour == 12) { /* am */
									hour = 0;
								} else if (action == -2 && hour != 12) { /* pm */
									hour += 12;
								}
							}
						} else if (action <= 13) { /* month! */
							if (mon < 0) {
								mon = /*byte*/ (action - 2);
							} else {
								goto syntax;
							}
						} else {
							tzoffset = action - 10000;
						}
					}
					break;
				}
				if (k < 0)
					goto syntax;
				prevc = 0;
		}
	}
	if (year < 0 || mon < 0 || mday < 0)
		goto syntax;
	if (sec < 0)
		sec = 0;
	if (min < 0)
		min = 0;
	if (hour < 0)
		hour = 0;
	if (tzoffset == -1) { /* no time zone specified, have to use local */
		double msec_time;
		msec_time = date_msecFromDate(year, mon, mday, hour, min, sec, 0);

		return UTCTime(msec_time);
	}

	msec = date_msecFromDate(year, mon, mday, hour, min, sec, 0);
	msec += tzoffset * msPerMinute;
	return msec;

syntax:
	/* syntax error */
	return 0;
}

double
Date::UTC(Fusion::Args& args) const
{
	if (args.getNum() < 3) {
		return M_NAN;
	}

	int32_t year, month;
	int32_t date = 1;
	int32_t hours = 0;
	int32_t minutes = 0;
	int32_t seconds = 0;
	int32_t ms = 0;

	year = args[2].getInt32();
	month = args[3].getInt32();

	if (args.getNum() > 3) {
		date = args[4].getInt32();
		if (args.getNum() > 4) {
			hours = args[5].getInt32();
			if (args.getNum() > 5) {
				minutes = args[7].getInt32();
				if (args.getNum() > 6) {
					seconds = args[7].getInt32();
					if (args.getNum() > 7) {
						ms = args[8].getInt32();
					}
				}
			}
		}
	}

	return MakeDate(MakeDay(date, month, year), MakeTime(hours, minutes, seconds, ms));
}
