// Unit:      unsorted/fn_00702000.cpp
// Functions: 0x00702a10 to 0x00702d40, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_00404b5e_ctype.h"	// MATCH-ONLY: use_facet of ctype<char> is called, never emitted here
#include <istream>
#include <string>
#include "unsorted/fn_00402bb6_Streambuf.h"

// MATCH-ONLY: ipfx (0x00403eda) is called, never emitted here.
template<> bool std::istream::ipfx( bool _Noskip );

// MATCH-ONLY: the library's snextc, with the streambuf's sgetc called by the name it is claimed
// under (0x00402cc1).
template<> inline std::streambuf::int_type std::streambuf::snextc()
{
	return ( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), sbumpc() )
		? std::char_traits<char>::eof() : ( (fn_00402bb6_Streambuf*)this )->fn_00402cc1() );
}

// The library's basic_istream::get( char*, streamsize, char ) and ignore, as its header writes them.
// MATCH-ONLY: written as specializations so the copies' bodies sit in this unit; inline, as the
// library's templates are, so that a linker takes them beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x00702a10
template<> inline std::istream& std::istream::get( char* _S, std::streamsize _N, char _D )
{
	iostate _St = goodbit;
	_Chcount = 0;
	const sentry _Ok( *this, true );
	if( _Ok && 0 < _N )
	{
		_TRY_IO_BEGIN
		int_type _C = rdbuf()->sgetc();
		for( ; 0 < --_N; _C = rdbuf()->snextc() )
			if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), _C ) )
			{
				_St |= eofbit;
				break;
			}
			else if( std::char_traits<char>::to_char_type( _C ) == _D )
				break;
			else
				*_S++ = std::char_traits<char>::to_char_type( _C ), ++_Chcount;
		_CATCH_IO_END
	}
	setstate( _Chcount == 0 ? _St | failbit : _St );
	*_S = char( 0 );
	return (*this);
}

// FUNCTION: STARFLEETOP 0x00702b90
template<> inline std::istream& std::istream::ignore( std::streamsize _N, std::istream::int_type _Di )
{
	iostate _St = goodbit;
	_Chcount = 0;
	const sentry _Ok( *this, true );
	if( _Ok && 0 < _N )
	{
		_TRY_IO_BEGIN
		for( ; ; )
		{
			int_type _C;
			if( _N != INT_MAX && --_N < 0 )
				break;
			else if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(), _C = rdbuf()->sbumpc() ) )
			{
				_St |= eofbit;
				break;
			}
			else
			{
				++_Chcount;
				if( _C == _Di )
					break;
			}
		}
		_CATCH_IO_END
	}
	setstate( _St );
	return (*this);
}

// MATCH-ONLY: never called; makes VC6 emit the two specializations above.
void fn_emit_00702a10( std::istream* stream, char* text )
{
	std::istream& (std::istream::*get)( char*, std::streamsize, char ) = &std::istream::get;
	std::istream& (std::istream::*ignore)( std::streamsize, std::istream::int_type ) = &std::istream::ignore;
	(stream->*get)( text, 1, 0 );
	(stream->*ignore)( 1, 0 );
}

// The library's basic_string::find_last_not_of( const char*, size_type, size_type ).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit; inline, as the
// library's template is, so that a linker takes it beside the copies other units emit.
// FUNCTION: STARFLEETOP 0x00702cb0
template<> inline std::string::size_type std::string::find_last_not_of( const char* _S, size_type _P, size_type _N ) const
{
	if ( 0 < _Len )
		for ( const char* _U = _Ptr + ( _P < _Len ? _P : _Len - 1 ); ; --_U )
			if ( std::char_traits<char>::find( _S, _N, *_U ) == 0 )
				return ( _U - _Ptr );
			else if ( _U == _Ptr )
				break;
	return ( npos );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00702cb0_use( const std::string* s, const char* set )
{
	std::string::size_type (std::string::*find)( const char*, std::string::size_type, std::string::size_type ) const = &std::string::find_last_not_of;
	(s->*find)( set, 0, 1 );
}

extern "C" int atexit( void ( __cdecl * )() );
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x00702d40
void fn_00702d40()
{
	atexit( fn_004bd431 );
}
