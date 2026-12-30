//	fn_00754a9f_time_get.h: the narrow time_get's parsing members.
// Evidence:  library (STL); the units fn_00754000.cpp to fn_00756000.cpp each emit them

#ifndef fn_00754a9f_time_get_h
#define fn_00754a9f_time_get_h 1

#include "unsorted/fn_00406540_Iter.h"
#include "unsorted/fn_00754586_facets.h"

// MATCH-ONLY: the bodies are here, inline, because VC6 compiles the library's own wherever a unit builds
// the facet's table and sees the members declared only; every unit now compiles the claimed copies.

// MATCH-ONLY: the library iterator's operator*, calling _Peek (0x00405fdf) by the name equal uses.
inline const char& fn_emit_00754a9f(const fn_00754586_Iter& position)
{
	if (!((const fn_00406540_Iter&)position)._Got)
		((fn_00406540_Iter*)&position)->fn_00405fdf();
	return ((const fn_00406540_Iter&)position)._Val;
}

// FUNCTION: STARFLEETOP 0x00754a9f
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_time(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	state |= _Getint(first, last, 0, 23, time->tm_hour);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ':')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 0, 59, time->tm_min);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ':')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 0, 59, time->tm_sec);
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754b50
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_date(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base& stream, std::ios_base::iostate& state, tm* time) const
{
	first = do_get_monthname(first, last, stream, state, time);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ' ')
		state |= std::ios_base::failbit;
	else
		state |= _Getint(++first, last, 1, 31, time->tm_mday);
	if (state != std::ios_base::goodbit || fn_emit_00754a9f(first) != ',')
		state |= std::ios_base::failbit;
	else if (++first == last || fn_emit_00754a9f(first) != ' ')
		state |= std::ios_base::failbit;
	else
		first = do_get_year(++first, last, stream, state, time);
	if (first == last)
		state |= std::ios_base::eofbit;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754c65
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_weekday(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int index = fn_0040619c(first, last, (size_t)0, _Days);
	if (index < 0)
		state |= std::ios_base::failbit;
	else
		time->tm_wday = index >> 1;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754ca3
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_monthname(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int index = fn_0040619c(first, last, (size_t)0, _Months);
	if (index < 0)
		state |= std::ios_base::failbit;
	else
		time->tm_mon = index >> 1;
	return (first);
}

// FUNCTION: STARFLEETOP 0x00754ce1
template<> inline fn_00754586_Iter std::time_get<char, fn_00754586_Iter>::do_get_year(fn_00754586_Iter first,
	fn_00754586_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time) const
{
	int year;
	state |= _Getint(first, last, 0, 2035, year);
	if (state & std::ios_base::failbit)
		;
	else if (1900 <= year)
		year -= 1900;
	else if (2035 - 1900 < year)
		state |= std::ios_base::failbit;
	if (!(state & std::ios_base::failbit))
		time->tm_year = year;
	return (first);
}

#endif	// fn_00754a9f_time_get_h
