// Unit:      unsorted/fn_00702000.cpp
// Functions: 0x00702a10 to 0x00702d40, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string>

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
