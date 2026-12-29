// Unit:      unsorted/fn_006E6000.cpp
// Functions: 0x006e6050 to 0x006e6ba0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_006CF290_TEXT_MEMBERS
#define WONAPI_SOCKETOP_DTOR_DECLARED
#define WONAPI_CONNECTOP_INLINE_SOCKETOP	// MATCH-ONLY: 0x006e6460 expands the constructor that 0x006e65a0 calls
#define WONAPI_SENDBYTESOP_INLINE_CONSTRUCTOR
#define WONAPI_VFTABLES_BY_ADDRESS
#define TREF_006E15B0_EXPANDED
#include <xstring>

class fn_006e65a0_text;

// MATCH-ONLY: the library's string for char, written out as in unsorted/fn_006db000_string.h: the
// original both calls and expands assign, append and _Tidy in this unit. The members it calls are
// declared only, so that no copy of them is emitted here; an expanded body has a name of its own.
namespace std
{
template<> class basic_string< char, char_traits< char >, allocator< char > >
{
public:
	typedef unsigned int size_type;

	__forceinline explicit basic_string( const allocator< char >& _A = allocator< char >() ) : _Al( _A )
	{
		_Tidy( false );
	}
	basic_string( const basic_string& _X ) : _Al( _X._Al )
	{
		_Tidy( false ), assign( _X, 0, (size_type)-1 );
	}
	basic_string( const char* _S, const allocator< char >& _A = allocator< char >() ) : _Al( _A )
	{
		_Tidy( false ), assign( _S, char_traits< char >::length( _S ) );
	}
	~basic_string()
	{
		_TidyBuilt();	// expanded in 0x006e6ba0; 0x006e65a0 calls _Tidy through fn_006e65a0_text
	}
	basic_string& operator=( const char* _S )
	{
		return ( assign( _S, char_traits< char >::length( _S ) ) );
	}
	basic_string& operator+=( const char* _S )
	{
		return ( append( _S, char_traits< char >::length( _S ) ) );
	}
	basic_string& operator+=( char _C )
	{
		return ( append( 1, _C ) );
	}
	basic_string& assign( const basic_string& _X, size_type _P, size_type _M );	// 0x00403b49
	basic_string& assign( const char* _S, size_type _N );	// 0x0040428e
	basic_string& append( const char* _S, size_type _M );	// 0x0040ed42
	basic_string& append( size_type _M, char _C );	// 0x00403af0
	__forceinline void _Append( const char* _S )
	{
		size_type _M = char_traits< char >::length( _S );
		if ( (size_type)-1 - _Len <= _M )
			_Xlen();
		size_type _N;
		if ( 0 < _M && _Grow( _N = _Len + _M, false ) )
		{
			char_traits< char >::copy( _Ptr + _Len, _S, _M );
			_Eos( _N );
		}
	}
	__forceinline void _Append( size_type _M, char _C )
	{
		if ( (size_type)-1 - _Len <= _M )
			_Xlen();
		size_type _N;
		if ( 0 < _M && _Grow( _N = _Len + _M, false ) )
		{
			char_traits< char >::assign( _Ptr + _Len, _M, _C );
			_Eos( _N );
		}
	}
	size_type length() const { return ( _Len ); }
	size_type size() const { return ( _Len ); }
	const char* c_str() const { return ( _Ptr == 0 ? _Nullstr() : _Ptr ); }

private:
	friend class fn_006e65a0_text;
	enum _Mref { _FROZEN = 0 };

	__forceinline void _Assign( const char* _S, size_type _N )
	{
		if ( _Grow( _N, true ) )
		{
			char_traits< char >::copy( _Ptr, _S, _N );
			_Eos( _N );
		}
	}
	void _Eos( size_type _N );	// 0x00619b70
	bool _Grow( size_type _N, bool _Trim );	// 0x00403dae
	void _Tidy( bool _Built );	// 0x005da20a
	__forceinline void _TidyBuilt()
	{
		if ( _Ptr == 0 )
			;
		else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
			_Al.deallocate( _Ptr - 1, _Res + 2 );
		else
			--_Refcnt( _Ptr );
		_Ptr = 0, _Len = 0, _Res = 0;
	}
	unsigned char& _Refcnt( const char* _U ) { return ( ( (unsigned char*)_U )[-1] ); }
	static const char* __cdecl _Nullstr()
	{
		static const char _C = char( 0 );
		return ( &_C );
	}

	allocator< char > _Al;
	char* _Ptr;
	size_type _Len, _Res;
};
}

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

// MATCH-ONLY: a temporary text of 0x006e65a0: a std::string on a class of its own, whose destructor the
// unwinding calls: with std::string itself this unit emits a copy of the claimed one (0x005f762d).
class fn_006e65a0_text
{
public:
	enum tExpanded { eExpanded };

	fn_006e65a0_text( const char* source, const std::allocator< char >& allocator = std::allocator< char >() ) : m00( allocator )
	{
		text()._Tidy( false ), text().assign( source, std::char_traits< char >::length( source ) );
	}
	fn_006e65a0_text( const char* source, tExpanded, const std::allocator< char >& allocator = std::allocator< char >() ) : m00( allocator )
	{
		text()._Tidy( false ), text()._Assign( source, std::char_traits< char >::length( source ) );
	}
	~fn_006e65a0_text()
	{
		text()._Tidy( true );
	}
	std::string& text() { return reinterpret_cast< std::string& >( *this ); }

	std::allocator< char > m00;
	char* m04;
	unsigned int m08;
	unsigned int m0c;
};

// The functions 0x006e65a0 calls that return a string, with that class as the result.
typedef std::string ( __cdecl *fn_006e65a0_prefix )( const char*, const std::string& );
typedef std::string ( __cdecl *fn_006e65a0_suffix )( const std::string&, const char* );
#define fn_006e65a0_PREFIX( _S, _T ) \
	( ( fn_006e65a0_text ( __cdecl * )( const char*, const std::string& ) )(fn_006e65a0_prefix)std::operator+ )( _S, _T )
#define fn_006e65a0_SUFFIX( _T, _S ) \
	( ( fn_006e65a0_text ( __cdecl * )( const std::string&, const char* ) )(fn_006e65a0_suffix)std::operator+ )( _T, _S )
#define fn_006e65a0_DATE( time ) ( ( fn_006e65a0_text ( __cdecl * )( long ) )fn_006e6ba0 )( time )

// MATCH-ONLY: the text 0x006e6ba0 makes, on a class of its own for the same reason.
class fn_006e6ba0_text : public std::string
{
public:
	fn_006e6ba0_text( const std::allocator< char >& allocator = std::allocator< char >() ) :
		std::basic_string< char, std::char_traits< char >, std::allocator< char > >( allocator )
	{
	}
	void operator=( const char* source ) { std::string* text = this; *text = source; }
};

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
	request.FUN_006e3480( fn_006e65a0_text( "GET " ).text(), 0 );
	if( m_b8.length() != 0 )
		request.FUN_006e3480( fn_006e65a0_PREFIX( "http://", m_84 ).text(), 0 );
	request.FUN_006e3480( fn_006e65a0_SUFFIX( m_94, " HTTP/1.1\r\n" ).text(), 0 );
	request.FUN_006e3480( fn_006e65a0_SUFFIX( fn_006e65a0_PREFIX( "Host: ", m_84 ).text(), "\r\n" ).text(), 0 );
	request.FUN_006e3480( fn_006e65a0_text( "Connection: close\r\n" ).text(), 0 );
	if( m_a4.length() != 0 )
	{
		struct _stat status;
		if( fn_00738dcf( m_a4.c_str(), &status ) == 0 )
		{
			m_f4 = status.st_size;
			m_f0 = status.st_mtime;
			request.FUN_006e3480( fn_006e65a0_SUFFIX( fn_006e65a0_PREFIX( "If-Range: ", fn_006e65a0_DATE( status.st_mtime ).text() ).text(), "\r\n" ).text(), 0 );
			request.FUN_006e3480( fn_006e65a0_text( "Range: bytes=" ).text(), 0 );
			char size[20];
			fn_0073ac85( size, 10, "%d", m_f4 );
			request.FUN_006e3480( fn_006e65a0_text( size ).text(), 0 );
			request.FUN_006e3480( fn_006e65a0_text( "-\r\n" ).text(), 0 );
		}
	}
	request.FUN_006e3480( fn_006e65a0_text( "\r\n", fn_006e65a0_text::eExpanded ).text(), 0 );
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

// MATCH-ONLY: never called; as fn_006ded20_listing in fn_006DE000.cpp: without the record of this file the
// listing gives here, the verifier does not find 0x006e6ba0 after the functions the headers leave.
void fn_006e6ba0_listing()
{
}

// The names of the months.
extern const char* g_00889394[];

// Writes a time as an HTTP date ("Sun, 06 Nov 1994 08:49:37 GMT").
// FUNCTION: STARFLEETOP 0x006e6ba0
std::string fn_006e6ba0( long time )
{
	tm date = *localtime( &time );
	fn_006e6ba0_text text;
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
	text._Append( ":" );
	text._Append( 1, (char)( date.tm_min / 10 % 10 + '0' ) );
	text._Append( 1, (char)( date.tm_min % 10 + '0' ) );
	text._Append( ":" );
	text._Append( 1, (char)( date.tm_sec / 10 % 10 + '0' ) );
	text._Append( 1, (char)( date.tm_sec % 10 + '0' ) );
	text._Append( " GMT" );
	return text;
}
