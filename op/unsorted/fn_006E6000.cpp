// Unit:      unsorted/fn_006E6000.cpp
// Functions: 0x006e6050 to 0x006e6ba0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006CF290_TEXT_MEMBERS
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_SOCKETOP_INLINE_CONSTRUCTOR
#define WONAPI_SENDBYTESOP_INLINE_CONSTRUCTOR
#define TREF_006E15B0_EXPANDED
#include <string>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e5cf0_object.h"
#include "unsorted/fn_006ceb80_owner.h"
#include "unsorted/tObject_006e3240.h"

// Declared as defined elsewhere, so this unit only calls them (0x0057aa2e, 0x00450d17).
namespace std
{
string operator+( const char* _L, const string& _R );
template<> string __cdecl operator+(const string& _L, const char* _R);
}

// HYPOTHESIS: the C library's _stat and _snprintf; the symbol table has no names for them.
int fn_00738dcf( const char* path, struct _stat* buffer );
int fn_0073ac85( char* buffer, unsigned int count, const char* format, ... );
// HYPOTHESIS: writes a time as an HTTP date.
std::string fn_006e6ba0( long time );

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

// MATCH-ONLY: leaves no code. Its calls below take a share of VC6's inline budget, so that the
// string's assign( text, length ) stays a call for every text but the last, as in the original;
// what used that budget is not recovered.
inline int fn_006e65a0_budget( const long* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: an inline member that queues an operation on the socket, as 0x006deec0 does.
inline void fn_006e65a0_queue( fn_006e5cf0_object* download, WONAPI::SendBytesOp* op, int a2 )
{
	fn_006d0110_owner* socket = download->m_80;
	socket->fn_006d0110( reinterpret_cast< fn_006deec0_owner* >( download )->fn_006e13f0(
		reinterpret_cast< int >( op ), a2 ), -1 );
}

// HYPOTHESIS: an inline member that sends the data within the time the operation has left.
inline int fn_006e65a0_send( fn_006e5cf0_object* download, tObject_006e15b0* data )
{
	fn_006d0110_owner* socket = download->m_80;
	return reinterpret_cast< fn_006ceb80_owner* >( socket )->fn_006cec70(
		reinterpret_cast< fn_0046de63_object* >( data ), download->fn_006e0920() );
}

// Sends the request for the file, from where a stored part of it ends.
// MATCH-ONLY: the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006e65a0
bool fn_006e5cf0_object::fn_006e65a0()
{
	WONAPI::WriteBuffer buffer( 0 );
	tObject_006e3240& request = reinterpret_cast< tObject_006e3240& >( buffer );
	request.FUN_006e3480( "GET ", 0 );
	if( m_b8.length() != 0 )
		request.FUN_006e3480( "http://" + m_84, 0 );
	request.FUN_006e3480( m_94 + " HTTP/1.1\r\n", 0 );
	request.FUN_006e3480( "Host: " + m_84 + "\r\n", 0 );
	request.FUN_006e3480( "Connection: close\r\n", 0 );
	if( m_a4.length() != 0 )
	{
		struct _stat status;
		if( fn_00738dcf( m_a4.c_str(), &status ) == 0 )
		{
			m_f4 = status.st_size;
			m_f0 = status.st_mtime;
			request.FUN_006e3480( "If-Range: " + fn_006e6ba0( status.st_mtime ) + "\r\n", 0 );
			request.FUN_006e3480( "Range: bytes=", 0 );
			char size[20];
			fn_0073ac85( size, 10, "%d", m_f4 );
			request.FUN_006e3480( size, 0 );
			request.FUN_006e3480( "-\r\n", 0 );
		}
	}
	request.FUN_006e3480( "\r\n", 0 );
	if( m2c == 1 )
	{
		fn_006e65a0_queue( this, new WONAPI::SendBytesOp(
			reinterpret_cast< fn_0046de63_object* >( request.FUN_006e3570().get() ), 0 ), 0 );
		reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e7160( 2 );
		return false;
	}
	fn_006e65a0_send( this, request.FUN_006e3570().get() );
	fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec );
	fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec );
	fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec ); fn_006e65a0_budget( &m_ec );
	return true;
}

// The names of the months.
extern const char* g_00889394[];

// Writes a time as an HTTP date ("Sun, 06 Nov 1994 08:49:37 GMT").
// FUNCTION: STARFLEETOP 0x006e6ba0
std::string fn_006e6ba0( long time )
{
	tm date = *localtime( &time );
	std::string text;
	switch( date.tm_wday )
	{
	case 0:
		text = "Sun";
		break;
	case 1:
		text = "Mon";
		break;
	case 2:
		text = "Tue";
		break;
	case 3:
		text = "Wed";
		break;
	case 4:
		text = "Thu";
		break;
	case 5:
		text = "Fri";
		break;
	default:
		text = "Sat";
		break;
	}
	text += ", ";
	text += (char)( date.tm_mday / 10 % 10 + '0' );
	text += (char)( date.tm_mday % 10 + '0' );
	text += " ";
	text += g_00889394[date.tm_mon % 12];
	text += " ";
	unsigned short year = date.tm_year + 1900;
	text += (char)( year / 1000 % 10 + '0' );
	text += (char)( year / 100 % 10 + '0' );
	text += (char)( year / 10 % 10 + '0' );
	text += (char)( year % 10 + '0' );
	text += " ";
	text += (char)( date.tm_hour / 10 % 10 + '0' );
	text += (char)( date.tm_hour % 10 + '0' );
	text += ":";
	text += (char)( date.tm_min / 10 % 10 + '0' );
	text += (char)( date.tm_min % 10 + '0' );
	text += ":";
	text += (char)( date.tm_sec / 10 % 10 + '0' );
	text += (char)( date.tm_sec % 10 + '0' );
	text += " GMT";
	return text;
}
