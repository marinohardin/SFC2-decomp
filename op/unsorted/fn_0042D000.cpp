// Unit:      unsorted/fn_0042D000.cpp
// Functions: 0x0042d079 to 0x0042d347, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"
#include <string>
#include "unsorted/fn_0042cfd9_Class.h"
#include "unsorted/fn_005c95e7_str.h"

// Defined in unsorted/fn_0042C000.cpp.
extern std::string g_008f5330;

template<> inline void std::string::_Tidy( bool _Built );
template<> std::string::size_type std::string::find_first_of( const char* _S, size_type _P, size_type _N ) const;
template<> std::string::size_type std::string::find_first_not_of( const char* _S, size_type _P, size_type _N ) const;

// The string inserter (unsorted/fn_00404000.cpp) and str() below.
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
template<> inline std::string std::stringbuf::str() const;
template<> std::string std::stringstream::str() const;

// FUNCTION: STARFLEETOP 0x0042d079
std::string fn_0042cfd9_Class::fn_0042d079()
{
	std::stringstream ss;
	fn_00404e8a( fn_00404e8a( ss, g_008f5330 ), *this );
	return ss.str();
}

// HYPOTHESIS: a free function; only its code shows its signature.
// FUNCTION: STARFLEETOP 0x0042d100
std::string fn_0042d100( const std::string& a1 )
{
	std::string::size_type pos = a1.find_first_not_of( g_008f5330 );
	if( pos != std::string::npos )
	{
		return a1.substr( pos );
	}
	return "";
}

// FUNCTION: STARFLEETOP 0x0042d171
std::string fn_005c95e7_str::fn_0042d171( const std::string & a1 )
{
	std::string::size_type pos = a1.find_first_of( g_008f5330 );
	if( pos == std::string::npos )
	{
		return a1;
	}
	return a1.substr( 0, pos );
}

// FUNCTION: STARFLEETOP 0x0042d1de
std::string fn_005c95e7_str::fn_0042d1de( const std::string & a1 )
{
	std::string name = fn_0042d171( a1 );
	std::string::size_type pos = a1.find_first_not_of( name );
	if( pos == std::string::npos )
	{
		return "";
	}
	return a1.substr( pos );
}

// The library's stringstream::str().
// MATCH-ONLY: written as a specialization so its body sits in this unit.
// FUNCTION: STARFLEETOP 0x0042d292
template<> std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> >::str() const
{
	return _Sb.str();
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
std::string fn_0042d292_use( const std::stringstream& stream )
{
	return stream.str();
}

// The library's string::find_first_of(const char*, size_type, size_type), out of line.
// FUNCTION: STARFLEETOP 0x0042d2ac
template<> std::string::size_type std::string::find_first_of( const char* _S, size_type _P, size_type _N ) const
{
	if ( 0 < _N && _P < _Len )
	{
		const char* const _V = _Ptr + _Len;
		for ( const char* _U = _Ptr + _P; _U < _V; ++_U )
			if ( std::char_traits<char>::find( _S, _N, *_U ) != 0 )
				return ( _U - _Ptr );
	}
	return ( npos );
}

// The library's string::find_first_not_of(const char*, size_type, size_type), out of line.
// FUNCTION: STARFLEETOP 0x0042d2fd
template<> std::string::size_type std::string::find_first_not_of( const char* _S, size_type _P, size_type _N ) const
{
	if ( _P < _Len )
	{
		const char* const _V = _Ptr + _Len;
		for ( const char* _U = _Ptr + _P; _U < _V; ++_U )
			if ( std::char_traits<char>::find( _S, _N, *_U ) == 0 )
				return ( _U - _Ptr );
	}
	return ( npos );
}

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized here so that VC6 compiles it before str()
// below. The original's compiler had, so it knew that _Tidy cannot throw and set no unwind state
// before the string destructors; the functions above were compiled without that knowledge.
template<> inline void std::string::_Tidy( bool _Built )
{
	if ( !_Built || _Ptr == 0 )
		;
	else if ( _Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN )
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The library's stringbuf::str(), which stringstream::str() above calls.
// MATCH-ONLY: written as a specialization so its body sits in this unit; inline, as the library's
// own is, because other units emit the library's copy.
// FUNCTION: STARFLEETOP 0x0042d347
template<> inline std::basic_string<char, std::char_traits<char>, std::allocator<char> > std::basic_stringbuf<char, std::char_traits<char>, std::allocator<char> >::str() const
{
	if ( !( _Strmode & _Constant ) && pptr() != 0 )
	{
		std::string _Str( pbase(), ( _Seekhigh < pptr() ? pptr() : _Seekhigh ) - pbase() );
		return ( _Str );
	}
	else if ( !( _Strmode & _Noread ) && gptr() != 0 )
	{
		std::string _Str( eback(), egptr() - eback() );
		return ( _Str );
	}
	else
	{
		std::string _Str;
		return ( _Str );
	}
}
