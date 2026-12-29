// Unit:      unsorted/fn_00755000.cpp
// Functions: 0x0075580f to 0x00755f92, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00405f77_assign.h"
#include "unsorted/fn_00406540_Iter.h"
#include <errno.h>
#include <istream>
#include <locale>
#include <stdlib.h>

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_00755e2d_Iter;

// FUNCTION: STARFLEETOP 0x00755e2d
template<> std::ios_base::iostate __cdecl std::time_get<char, fn_00755e2d_Iter>::_Getint(
	fn_00755e2d_Iter& first, fn_00755e2d_Iter& last, int low, int high, int& result )
{
	char text[32];
	char* p = text;
	if ( first != last )
	{
		if ( *first == '+' )
		{
			*p++ = '+';
			++first;
		}
		else if ( *first == '-' )
		{
			*p++ = '-';
			++first;
		}
	}

	bool seen = false;
	while ( first != last && *first == '0' )
	{
		seen = true;
		++first;
	}
	if ( seen )
		*p++ = '0';
	while ( first != last && ( *p = *first ) >= '0' && *p <= '9' )
	{
		if ( p < text + sizeof( text ) - 1 )
			++p;
		seen = true;
		++first;
	}
	if ( !seen )
		p = text;
	*p = 0;

	errno = 0;
	std::ios_base::iostate state = std::ios_base::goodbit;
	char* end;
	long parsed = strtol( text, &end, 10 );
	if ( first == last )
		state |= std::ios_base::eofbit;
	if ( end == text || errno || parsed < low || high < parsed )
		state |= std::ios_base::failbit;
	else
		result = parsed;
	return state;
}

// MATCH-ONLY: VC6 otherwise omits the time field parser at 0x00755e2d.
template class std::time_get<char>;
