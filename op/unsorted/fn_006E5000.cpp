// Unit:      unsorted/fn_006E5000.cpp
// Functions: 0x006e5190 to 0x006e5e90, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
// MATCH-ONLY: the library's assignment of text with its calls written out: 0x006e5e90 expands the first
// _Tidy( true ) of _Grow and calls the claimed copy (0x005da20a) for the others; 0x006e5cf0 calls all
// three, through assign.
template<> inline std::string& std::string::operator=( const char* _S )
{
	size_type _N = _Tr::length( _S );
	if ( max_size() < _N )
		_Xlen();
	_Len = 0;
	if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
	{
		if ( _N == 0 )
		{
			if ( _Ptr == 0 )
				;
			else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
				allocator.deallocate( _Ptr - 1, _Res + 2 );
			else
				--_Refcnt( _Ptr );
			_Ptr = 0, _Len = 0, _Res = 0;
			return ( *this );
		}
		_Copy( _N );
	}
	else if ( _N == 0 )
	{
		_Tidy( true );
		return ( *this );
	}
	else if ( _MIN_SIZE < _Res || _Res < _N )
	{
		_Tidy( true );
		_Copy( _N );
	}
	_Tr::copy( _Ptr, _S, _N );
	_Eos( _N );
	return ( *this );
}

#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_005d6967_object.h"
#include "unsorted/fn_006e5cf0_object.h"
#include "unsorted/tObject_006e3240.h"

// HYPOTHESIS: a reference-counted owner with two further fields that pick the state it ends in;
// the class is not known.
class fn_006e5310_object : public fn_006e0520_owner
{
public:
	void fn_006e5310();

	char pad3c[0x58];
	int m94;
	int m98;
};

// FUNCTION: STARFLEETOP 0x006e5310
void fn_006e5310_object::fn_006e5310()
{
	if ( m94 )
		fn_006e0530( 0x186ef );
	else if ( m98 )
		fn_006e0530( 0x186f0 );
	else
		fn_006e0530( 0 );
}

// HYPOTHESIS: a finished download as 0x006e5350 reads it: its status at +0x30, a second result and
// a flag; the class is not known.
class fn_006e5350_object
{
public:
	char m_00[0x30];
	long m_30;
	char m_34[0xdc];
	long m_110;
	bool m_114;
};

void fn_00736af0(void* stream);

// Keeps a download's results; the stored file's first character says whether there is a text.
// MATCH-ONLY: the cast: 0x00736af0 is the library's fgetc, which another unit declares without its
// result.
// FUNCTION: STARFLEETOP 0x006e5350
void fn_005d6967_object::fn_006e5350( fn_006e5350_object* download, int index )
{
	m_94[index] = download->m_30;
	m_9c[index] = download->m_110;
	if( download->m_30 == 0 )
	{
		(&m_90)[index] = download->m_114;
		FILE* file = fopen( m_a4[index].c_str(), "r" );
		if( file )
		{
			int c = ( (int (*)( void* ))fn_00736af0 )( file );
			if( c == EOF )
			{
				(&m_90)[index] = false;
				fclose( file );
				return;
			}
			if( toupper( (unsigned char)c ) != '1' )
				(&m_90)[index] = true;
			fclose( file );
		}
	}
}

// Reads a stored file, without its first character, into a counted block.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// HYPOTHESIS: the bytes agree; not exact only because the evidence knows the shared body at
// 0x006e33f0, called here as the buffer's, under two library names.
// FUNCTION: STARFLEETOP 0x006e5790
fn_006e5790_result fn_005d6967_object::fn_006e5790( int flag )
{
	FILE* file = fopen( m_a4[flag].c_str(), "r" );
	if( !file )
		return fn_006e5790_result();

	WONAPI::WriteBuffer buffer( 0 );
	fn_00736af0( file );
	while( !feof( file ) )
	{
		char data[1024];
		int length = fread( data, 1, sizeof( data ), file );
		if( length > 0 )
			reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33b0( data, length );
	}
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 0 );
	fclose( file );
	return fn_006e5790_result( reinterpret_cast< tObject_006e3240& >( buffer ) );
}

// FUNCTION: STARFLEETOP 0x006e5be0
void fn_006e5cf0_object::fn_006e5be0( fn_006e0520_owner* object, int value )
{
	m118.set( object );
	m11c = value;
}

// FUNCTION: STARFLEETOP 0x006e5c50
bool fn_006e5cf0_object::fn_006e5c50( int error )
{
	if( !error )
		return true;
	fn_006e0530( error );
	return false;
}

// Reads the status from the first line of a reply.
// FUNCTION: STARFLEETOP 0x006e5c70
bool fn_006e5cf0_object::fn_006e5c70( const char* line )
{
	char version[0x34];
	if( sscanf( line, "%s%d", version, &m110 ) != 2 )
	{
		fn_006e0530( 0x186eb );
		return false;
	}
	if( m110 >= 200 && m110 <= 302 )
		return true;
	fn_006e0530( 0x186ec );
	return false;
}

// Splits an address into its host and its path.
// HYPOTHESIS: not exact: in both expanded assigns the original loads ecx before it pushes _Copy's
// argument, and before the jump to that call; here the push comes first. Tried without effect: a
// reference or pointer to the string, an inline helper, _Copy and _Tidy left without their bodies.
// FUNCTION: STARFLEETOP 0x006e5cf0
bool fn_006e5cf0_object::fn_006e5cf0( const char* url )
{
	const char* host = strstr( url, "://" );
	if( !host )
	{
		fn_006e0530( 0x186ed );
		return false;
	}
	host += 3;
	const char* path = strchr( host, '/' );
	if( !path )
	{
		fn_006e0530( 0x186ed );
		return false;
	}
	m_cc.assign( host, path - host );
	m_dc.assign( path );
	return true;
}

// The names of the header lines a reply is read for.
extern const char* g_008893c4[4];

long fn_006e6050( const char* text, int param_2 );

// Reads one header line of a reply.
// HYPOTHESIS: not exact: the same instructions, but the original orders a few otherwise (ecx before
// _Copy's argument, as in 0x006e5cf0; this after strchr's), turns the inner loop's end round, tests
// the first character in memory and gives the expanded _Tidy other registers. No closer:
// inline helpers for the comparison and the spaces, goto for the flag, assign for =.
// FUNCTION: STARFLEETOP 0x006e5e90
bool fn_006e5cf0_object::fn_006e5e90( const char* line )
{
	const char* colon = strchr( line, ':' );
	if( !colon )
		return true;
	int field;
	for( field = 0; field < 4; field++ )
	{
		bool match = true;
		int i = 0;
		for( const char* text = line; text != colon; text++, i++ )
		{
			if( toupper( *text ) != toupper( g_008893c4[field][i] ) )
			{
				match = false;
				break;
			}
		}
		if( match )
			break;
	}
	const char* value;
	for( value = ++colon; *value == ' '; value++ )
		;
	switch( field )
	{
	case 0:
		m_108 = atoi( value );
		break;
	case 1:
		m_f8 = value;
		break;
	case 2:
		m_ec = fn_006e6050( colon, 1 );
		break;
	case 3:
		return fn_006e5cf0( value );
	}
	return true;
}
