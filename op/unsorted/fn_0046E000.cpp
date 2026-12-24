// Unit:      unsorted/fn_0046E000.cpp
// Functions: 0x0046eae8 to 0x0046ed41, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

// FUNCTION: STARFLEETOP 0x0046eae8
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string( const wchar_t* _S, const std::allocator<wchar_t>& _Al )
    : allocator(_Al)
{
    _Tidy(), assign(_S);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0046eb16_owner
{
public:
	int fn_0046eb16();
	int fn_0046eb1e(int);
};

// FUNCTION: STARFLEETOP 0x0046eb16
int fn_0046eb16_owner::fn_0046eb16()
{
	return fn_0046eb1e(1);
}

// FUNCTION: STARFLEETOP 0x0046eb1e
template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Tidy( bool _Built )
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt( _Ptr ) == 0 || _Refcnt( _Ptr ) == _FROZEN)
		allocator.deallocate( _Ptr - 1, _Res + 2 );
	else
		--_Refcnt( _Ptr );
	_Ptr = 0, _Len = 0, _Res = 0;
}

// MATCH-ONLY: a helper that is never called; it uses the two specializations above, so that VC6
// emits them: with inlining off, so that it calls the constructor instead of expanding it.
#pragma inline_depth( 0 )
void fn_0046eae8_emit( const wchar_t* text )
{
	std::wstring string( text );
}
#pragma inline_depth()
