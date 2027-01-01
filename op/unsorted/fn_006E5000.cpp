// Unit:      unsorted/fn_006E5000.cpp
// Functions: 0x006e5190 to 0x006e5e90, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define WONAPI_GETMOTDOP_DTOR_EXPANDED	// MATCH-ONLY: 0x006e51b0 is made from the members
#define WONAPI_HTTPGETOP_MEMBERS	// MATCH-ONLY: 0x006e58a0 and 0x006e5a30 are made from the members
#define SIMULATOR_AS_DOWNLOAD	// MATCH-ONLY: 0x006e5440 has the class as an empty smart pointer
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define _XSTRING_	// MATCH-ONLY: these two keep out the headers that declare basic_string again
#define _STRING_
#include <xmemory>
class fn_006e5a30_text;

// MATCH-ONLY: the library's string for char, written out as in unsorted/fn_006E6000.cpp: the original
// both calls and expands assign, _Grow and _Eos in this unit. The members it calls are declared only,
// so that no copy of them is emitted here; an expanded body has a name or a parameter type of its own.
// _Tidy has its body: 0x006e58a0 and 0x006e5a30 both call and expand it. A template, not a specialization:
// VC6 then compiles it after the functions below and keeps the unwind states around its calls.
namespace std
{
void __cdecl _Xlen();
template< class C, class Tr, class A > class basic_string
{
public:
	typedef unsigned int size_type;
	enum _Mref { _FROZEN = 0 };
	enum _Npos { npos = -1 };

	basic_string( const char* _S, const allocator< char >& _A = allocator< char >() ) : _Al( _A )
	{
		_Tidy( false ), assign( _S, char_traits< char >::length( _S ) );
	}
	// The same constructor with its assign expanded, for a text that is not const: 0x006e5440 has both.
	basic_string( char* _S, const allocator< char >& _A = allocator< char >() ) : _Al( _A )
	{
		_Tidy( false ), _Assign( _S, char_traits< char >::length( _S ) );
	}
	explicit basic_string( const allocator< char >& _A = allocator< char >() ) : _Al( _A )
	{
		_Tidy( false );
	}
	basic_string( const basic_string& _X ) : _Al( _X._Al )
	{
		_Tidy( false ), assign( _X, 0, npos );
	}
	~basic_string()
	{
		_Tidy( true );
	}
	// 0x006e5e90 expands the first _Tidy( true ) of _Grow and calls the claimed copy (0x005da20a) for
	// the others; 0x006e5cf0 calls all three, through assign.
	basic_string& operator=( const char* _S )
	{
		size_type _N = char_traits< char >::length( _S );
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
					_Al.deallocate( _Ptr - 1, _Res + 2 );
				else
					--_Refcnt( _Ptr );
				_Ptr = 0, _Len = 0, _Res = 0;
				return ( *this );
			}
			_Copy( _N );
		}
		else if ( _N == 0 )
		{
			_TidyCalled( true );
			return ( *this );
		}
		else if ( _MIN_SIZE < _Res || _Res < _N )
		{
			_TidyCalled( true );
			_Copy( _N );
		}
		char_traits< char >::copy( _Ptr, _S, _N );
		_EosExpanded( _N );
		return ( *this );
	}
	basic_string& assign( const basic_string& _X, size_type _P, size_type _M );	// 0x00403b49
	basic_string& assign( const char* _S, size_type _N );	// 0x0040428e
	basic_string& assign( const char* _S, int _N )	// the same body, for 0x006e5cf0, which expands it
	{
		if ( _GrowExpanded( _N, true ) )
		{
			char_traits< char >::copy( _Ptr, _S, _N );
			_EosExpanded( _N );
		}
		return ( *this );
	}
	basic_string& assign( const char* _S )
	{
		return ( assign( _S, (int)char_traits< char >::length( _S ) ) );
	}
	const char* c_str() const { return ( _Ptr == 0 ? _Nullstr() : _Ptr ); }
	size_type length() const { return ( _Len ); }
	size_type size() const { return ( _Len ); }
	__forceinline size_type max_size() const	// MATCH-ONLY: the budget of 0x006e5cf0 ends before the last call
	{
		size_type _N = _Al.max_size();
		return ( _N <= 2 ? 1 : _N - 2 );
	}

private:
	friend class ::fn_006e5a30_text;	// WONAPI__HTTPGetOp.h: a string whose destructor calls _Tidy
	enum { _MIN_SIZE = 31 };

	__forceinline void _Assign( const char* _S, size_type _N )
	{
		if ( _Grow( _N, true ) )
		{
			char_traits< char >::copy( _Ptr, _S, _N );
			_Eos( _N );
		}
	}
	void _Copy( size_type _N );
	void _Eos( size_type _N );	// 0x00619b70
	void _EosExpanded( size_type _N )
	{
		char_traits< char >::assign( _Ptr[_Len = _N], char( 0 ) );
	}
	bool _Grow( size_type _N, bool _Trim );	// 0x00403dae
	bool _GrowExpanded( size_type _N, bool _Trim )
	{
		if ( max_size() < _N )
			_Xlen();
		if ( _Trim )
			_Len = 0;
		else if ( _N < _Len )
			_Len = _N;
		if ( _Ptr != 0 && _Refcnt( _Ptr ) != 0 && _Refcnt( _Ptr ) != _FROZEN )
			if ( _N == 0 )
			{
				_Tidy( true );
				return ( false );
			}
			else
			{
				_Copy( _N );
				return ( true );
			}
		if ( _N == 0 )
		{
			if ( _Trim )
				_Tidy( true );
			else if ( _Ptr != 0 )
				_EosExpanded( 0 );
			return ( false );
		}
		else
		{
			if ( _Trim && ( _MIN_SIZE < _Res || _Res < _N ) )
			{
				_Tidy( true );
				_Copy( _N );
			}
			else if ( !_Trim && _Res < _N )
				_Copy( _N );
			return ( true );
		}
	}
	void _Tidy( bool _Built )	// 0x005da20a
	{
		if ( !_Built || _Ptr == 0 )
			;
		else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
			_Al.deallocate( _Ptr - 1, _Res + 2 );
		else
			--_Refcnt( _Ptr );
		_Ptr = 0, _Len = 0, _Res = 0;
	}
	// _Tidy through a pointer to the member, or VC6 expands it.
	void _TidyCalled( bool _Built )
	{
		typedef void (basic_string::*iTidy)( bool );
		iTidy tidy = &basic_string::_Tidy;
		( this->*tidy )( _Built );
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

// Declared as defined elsewhere, so this unit only calls them (0x0057aa2e, 0x00450d17).
namespace std
{
typedef basic_string< char, char_traits< char >, allocator< char > > string;
typedef basic_string< wchar_t, char_traits< wchar_t >, allocator< wchar_t > > wstring;
string operator+( const char* _L, const string& _R );
template< class C, class Tr, class A > basic_string< C, Tr, A > __cdecl operator+( const basic_string< C, Tr, A >& _L, const C* _R );
}

#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_005d6967_object.h"
#include "unsorted/fn_006e5cf0_object.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/WONAPI__GetMOTDOp.h"
#include "unsorted/WONAPI__HTTPGetOp.h"
#include "unsorted/fn_006deec0_owner.h"
#include "unsorted/fn_006e7f40_ref.h"
#include "unsorted/tElement_006dbc40.h"
#include "unsorted/tObject_006e3000_shared.h"
#include "unsorted/tSimulator.h"

// The compiler's own destructor, with those of the members and of the tracker expanded.
// HYPOTHESIS: not exact: the calls, the unwind states and the frame are the original's, but VC6 keeps
// the tracker's address in ebp and the first tree's head in memory, the original the reverse (lea esi,
// add esi, 24). With the tracker as a member of a class directly on AsyncOp the registers are right and
// the unwind states wrong; with the tree object as a second base of the tracker VC6 adds a null test.
// FUNCTION: STARFLEETOP 0x006e5190 ??_GGetMOTDOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006e51b0 ??1GetMOTDOp@WONAPI@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructors above, the deleting one by way of the
// vftable that the copy constructor stores; not a function of the original.
void fn_emit_006e51b0( WONAPI::GetMOTDOp* op )
{
	new WONAPI::GetMOTDOp( *op );
	op->GetMOTDOp::~GetMOTDOp();
}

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



// Keeps a download's results; the stored file's first character says whether there is a text.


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
			int c = fgetc( file );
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

// Keeps a text's download; when the tracker has no download left, the operation ends.
// MATCH-ONLY: the casts call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006e5410
bool WONAPI::GetMOTDOp::fn_006e5410( fn_006e5350_object* download, int index )
{
	reinterpret_cast< fn_005d6967_object* >( this )->fn_006e5350( download, index );
	if( !field_3c.field_18.m00.m_size )
		reinterpret_cast< fn_006e5310_object* >( this )->fn_006e5310();
	return true;
}

// HYPOTHESIS: a counted pointer to a download, built empty and released as 0x006dbc40 does it.
// MATCH-ONLY: the empty pointer's constructor is folded with nTestSim::tSimulator's (0x006e7e80), the
// name the symbol table has, as in Switch/SwitchDirectory.cpp.
typedef nTestSim::tSimulator fn_006e5440_ref;
__forceinline nTestSim::tSimulator::~tSimulator()
{
	( (tElement_006dbc40*)this )->tElement_006dbc40::~tElement_006dbc40();
}

__forceinline WONAPI::HTTPGetOp* fn_006e5440_get( fn_006e5440_ref& ref )
{
	return reinterpret_cast< WONAPI::HTTPGetOp*& >( ref );
}

std::string fn_006e2520( const std::string& text );

// Downloads the two texts, the system's and the game's, each into its own file, and keeps the results.
// HYPOTHESIS: with +0x2c at 1 the operation is asynchronous: the downloads are tracked and started, and
// their results come through 0x006e5410.
// MATCH-ONLY: the casts call the members where they are claimed; the second host name is cast so that
// the string's constructor with the expanded assign is taken.
// FUNCTION: STARFLEETOP 0x006e5440
void WONAPI::GetMOTDOp::fn_006e5440()
{
	int i;
	for( i = 0; i < 2; i++ )
	{
		field_90[i] = false;
		field_94[i] = 0x186a4;
		field_9c[i] = 0;
	}

	fn_006e5440_ref downloads[2];
	reinterpret_cast< fn_006e7f40_ref& >( downloads[0] ).fn_006e7f40(
		new WONAPI::HTTPGetOp( (const char*)"216.203.248.212", (const char*)"/motd/sys/motd.txt" ) );
	fn_006e5440_get( downloads[0] )->fn_set_a4( field_a4[0] );
	reinterpret_cast< fn_006e7f40_ref& >( downloads[1] ).fn_006e7f40( new WONAPI::HTTPGetOp(
		(char*)"216.203.248.212",
		"/motd/" + fn_006e2520( reinterpret_cast< const std::string& >( field_80 ) ) + "/motd.txt" ) );
	fn_006e5440_get( downloads[1] )->fn_set_a4( field_a4[1] );

	if( reinterpret_cast< fn_006e0520_owner* >( this )->m2c == 1 )
	{
		for( i = 0; i < 2; i++ )
		{
			reinterpret_cast< fn_006deec0_owner* >( this )->fn_006e13f0(
				reinterpret_cast< int >( fn_006e5440_get( downloads[i] ) ), i );
			reinterpret_cast< tObject_006e3000_shared* >( fn_006e5440_get( downloads[i] ) )->fn_006e08f0( -1 );
		}
		return;
	}
	for( i = 0; i < 2; i++ )
	{
		fn_006e5440_get( downloads[i] )->fn_006e07f0( 2,
			reinterpret_cast< fn_006e0520_owner* >( this )->fn_006e0920() );
		reinterpret_cast< fn_005d6967_object* >( this )->fn_006e5350(
			reinterpret_cast< fn_006e5350_object* >( fn_006e5440_get( downloads[i] ) ), i );
	}
	reinterpret_cast< fn_006e5310_object* >( this )->fn_006e5310();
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
	fgetc( file );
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

// Prepares the download of a path from a host.
// FUNCTION: STARFLEETOP 0x006e58a0
WONAPI::HTTPGetOp::HTTPGetOp( const std::string& host, std::string path ) :
	m_84( host ),
	m_94( path ),
	m_c8( 0 ),
	m_120( 0 )
{
}

// The compiler's own destructors; the constructor above makes this unit emit them with the vftable.
// FUNCTION: STARFLEETOP 0x006e5a10 ??_GHTTPGetOp@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006e5a30 ??1HTTPGetOp@WONAPI@@UAE@XZ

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
	const char* value = colon + 1;
	while( *value == ' ' )
		value++;
	switch( field )
	{
	case 0:
		m_108 = atoi( value );
		break;
	case 1:
		m_f8 = value;
		break;
	case 2:
		m_ec = fn_006e6050( colon + 1, 1 );
		break;
	case 3:
		return fn_006e5cf0( value );
	}
	return true;
}
