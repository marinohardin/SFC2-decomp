// Unit:      unsorted/fn_005C8CAF.cpp
// Functions: 0x005c8caf to 0x005c8caf, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized with throw() as in
// unsorted/fn_00461000.cpp: the original's compiler knew that it cannot throw and keeps no unwind
// state for the string the function below returns.
template<> inline void std::string::_Tidy( bool _Built ) throw()
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// Copies a1 without the characters that a2 holds; every caller passes a single space.
// FUNCTION: STARFLEETOP 0x005c8caf
std::string __cdecl fn_005c8caf( const std::string & a1, const std::string & a2 )
{
	std::string result;
	for( std::string::const_iterator it = a1.begin(); it != a1.end(); ++it )
	{
		for( std::string::const_iterator other = a2.begin(); other != a2.end(); ++other )
		{
			if( *it != *other )
			{
				result.append( 1, *it );
			}
		}
	}
	return result;
}
