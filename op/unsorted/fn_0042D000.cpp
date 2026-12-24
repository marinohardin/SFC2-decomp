// Unit:      unsorted/fn_0042D000.cpp
// Functions: 0x0042d079 to 0x0042d347, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>
#include "unsorted/fn_005c95e7_str.h"

// Defined in unsorted/fn_0042C000.cpp.
extern std::string g_008f5330;

template<> std::string::size_type std::string::find_first_of( const char* _S, size_type _P, size_type _N ) const;
template<> std::string::size_type std::string::find_first_not_of( const char* _S, size_type _P, size_type _N ) const;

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
