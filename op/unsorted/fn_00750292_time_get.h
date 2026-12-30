//	fn_00750292_time_get.h: the wide time_get's parsing members.
// Evidence:  library (STL); the units fn_0074E544.cpp, fn_00750000.cpp and fn_00753000.cpp each emit them

#ifndef fn_00750292_time_get_h
#define fn_00750292_time_get_h 1

#include <locale>
#include <wchar.h>

// MATCH-ONLY: the bodies are here, inline, because VC6 compiles the library's own wherever a unit builds
// the facet's table and sees the members declared only; every unit now compiles the claimed copies.

typedef std::istreambuf_iterator<unsigned short, std::char_traits<unsigned short> > fn_00750487_Iter;

// The token matcher is defined at 0x00753413 in fn_00753000.cpp.
int fn_00753413( fn_00750487_Iter& first, fn_00750487_Iter& last, size_t count, const unsigned short* text );
int fn_0075250a( fn_00750487_Iter& first, fn_00750487_Iter& last, int low, int high, int& value );

// The date parser calls the virtual members themselves, not their public wrappers.

// FUNCTION: STARFLEETOP 0x00750292
template<> inline fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_time( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	const unsigned short colon = btowc( ':' );
	state |= fn_0075250a( first, last, 0, 23, time->tm_hour );
	if( state != std::ios_base::goodbit || *first != colon )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 0, 59, time->tm_min );
	if( state != std::ios_base::goodbit || *first != colon )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 0, 59, time->tm_sec );
	return first;
}

// FUNCTION: STARFLEETOP 0x00750356
template<> inline fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_date( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base& stream, std::ios_base::iostate& state, tm* time ) const
{
	first = do_get_monthname(first, last, stream, state, time );
	if( state != std::ios_base::goodbit || *first != btowc( ' ' ) )
		state |= std::ios_base::failbit;
	else
		state |= fn_0075250a( ++first, last, 1, 31, time->tm_mday );
	if( state != std::ios_base::goodbit || *first != btowc( ',' ) )
		state |= std::ios_base::failbit;
	else if( ++first == last || *first != btowc( ' ' ) )
		state |= std::ios_base::failbit;
	else
		first = do_get_year(++first, last, stream, state, time );
	if( first == last )
		state |= std::ios_base::eofbit;
	return first;
}

// FUNCTION: STARFLEETOP 0x00750487
template<> inline fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_weekday( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int index = fn_00753413( first, last, 0, _Days );
	if( index < 0 )
		state |= std::ios_base::failbit;
	else
		time->tm_wday = index >> 1;
	return first;
}

// FUNCTION: STARFLEETOP 0x007504c5
template<> inline fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_monthname( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int index = fn_00753413( first, last, 0, _Months );
	if( index < 0 )
		state |= std::ios_base::failbit;
	else
		time->tm_mon = index >> 1;
	return first;
}

// FUNCTION: STARFLEETOP 0x00750503
template<> inline fn_00750487_Iter std::time_get<unsigned short, fn_00750487_Iter>::do_get_year( fn_00750487_Iter first,
	fn_00750487_Iter last, std::ios_base&, std::ios_base::iostate& state, tm* time ) const
{
	int year;
	state |= fn_0075250a( first, last, 0, 2035, year );
	if( !( state & std::ios_base::failbit ) )
	{
		if( year >= 1900 )
			year -= 1900;
		else if( 135 < year )
			state |= std::ios_base::failbit;
	}
	if( !( state & std::ios_base::failbit ) )
		time->tm_year = year;
	return first;
}

#endif	// fn_00750292_time_get_h
