// Unit:      unsorted/fn_006E6000.cpp
// Functions: 0x006e6050 to 0x006e6ba0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006CF290_TEXT_MEMBERS
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#include <string>
#include <time.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"

long fn_0073aa93( tm* time );

// Reads an HTTP date in any of its three forms ("Sun, 06 Nov 1994 08:49:37 GMT",
// "Sunday, 06-Nov-94 08:49:37 GMT", "Sun Nov  6 08:49:37 1994"); 0 when it is none of them.
// FUNCTION: STARFLEETOP 0x006e6050
long fn_006e6050( const char* text, int param_2 )
{
	while( *text == ' ' )
		text++;
	while( *text != ' ' )
	{
		if( *text == 0 )
			return 0;
		text++;
	}
	while( *text == ' ' )
		text++;

	bool haveDay = false;
	int day = 0;
	if( *text >= '0' && *text <= '9' )
	{
		while( *text != ' ' && *text != '-' )
		{
			if( *text == 0 )
				return 0;
			day = day * 10 + *text - '0';
			text++;
		}
		while( *text == ' ' || *text == '-' )
			text++;
		haveDay = true;
	}

	unsigned long name = *text++ << 16;
	name += *text++ << 8;
	name += *text++;
	int month;
	switch( name )
	{
	case 'Jan':
	case 'JAN':
		month = 0;
		break;
	case 'Feb':
	case 'FEB':
		month = 1;
		break;
	case 'Mar':
	case 'MAR':
		month = 2;
		break;
	case 'Apr':
	case 'APR':
		month = 3;
		break;
	case 'May':
	case 'MAY':
		month = 4;
		break;
	case 'Jun':
	case 'JUN':
		month = 5;
		break;
	case 'Jul':
	case 'JUL':
		month = 6;
		break;
	case 'Aug':
	case 'AUG':
		month = 7;
		break;
	case 'Sep':
	case 'SEP':
		month = 8;
		break;
	case 'Oct':
	case 'OCT':
		month = 9;
		break;
	case 'Nov':
	case 'NOV':
		month = 10;
		break;
	case 'Dec':
	case 'DEC':
		month = 11;
		break;
	default:
		return 0;
	}
	while( *text == ' ' || *text == '-' )
		text++;

	if( !haveDay )
	{
		while( *text != ' ' && *text != '-' )
		{
			if( *text == 0 )
				return 0;
			day = day * 10 + *text - '0';
			text++;
		}
		while( *text == ' ' || *text == '-' )
			text++;
	}

	int year = 0;
	bool haveYear = false;
	if( text[2] != ':' )
	{
		while( *text != ' ' )
		{
			if( *text == 0 )
			{
				if( year == 0 )
					return 0;
				break;
			}
			year = year * 10 + *text - '0';
			text++;
		}
		haveYear = true;
	}
	while( *text == ' ' )
		text++;

	int hour;
	int minute;
	int second;
	if( *text < '0' || *text > '9' )
		return 0;
	hour = ( *text++ - '0' ) * 10;
	if( *text < '0' || *text > '9' )
		return 0;
	hour += *text++ - '0';
	if( *text != ':' )
		return 0;
	text++;
	if( *text < '0' || *text > '9' )
		return 0;
	minute = ( *text++ - '0' ) * 10;
	if( *text < '0' || *text > '9' )
		return 0;
	minute += *text++ - '0';
	if( *text != ':' )
		return 0;
	text++;
	if( *text < '0' || *text > '9' )
		return 0;
	second = ( *text++ - '0' ) * 10;
	if( *text < '0' || *text > '9' )
		return 0;
	second += *text++ - '0';
	while( *text == ' ' )
		text++;

	if( !haveYear )
	{
		while( *text != ' ' )
		{
			if( *text == 0 )
			{
				if( year == 0 )
					return 0;
				break;
			}
			year = year * 10 + *text - '0';
			text++;
		}
	}
	if( year < 100 )
		year += 1900;

	tm time;
	time.tm_sec = second;
	time.tm_min = minute;
	time.tm_hour = hour;
	time.tm_mday = day;
	time.tm_mon = month;
	time.tm_year = year - 1900;
	time.tm_wday = 0;
	time.tm_yday = 0;
	time.tm_isdst = 0;
	return fn_0073aa93( &time );
}

// Connects the download's socket, at once or through a queued operation.
// MATCH-ONLY: the cast: 0x006e13f0 is known on the class of 0x006deec0.
// FUNCTION: STARFLEETOP 0x006e6460
bool fn_006e5cf0_object::fn_006e6460()
{
	fn_006cf290_object address;
	if( m_b8.length() != 0 )
		address.fn_006cf600( m_b8, m_c8 );
	else
		address.fn_006cf600( m_84, 80 );
	if( m2c == 1 )
	{
		WONAPI::ConnectOp* op = new WONAPI::ConnectOp( address, 0 );
		fn_006d0110_owner* socket = m_80;
		socket->fn_006d0110( reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e13f0(
			reinterpret_cast< int >( op ), 1 ), -1 );
		return false;
	}
	fn_006d0110_owner* socket = m_80;
	return fn_006e5c50( socket->fn_006ceb80( address, fn_006e0920() ) );
}
