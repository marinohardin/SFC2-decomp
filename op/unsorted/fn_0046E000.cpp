// Unit:      unsorted/fn_0046E000.cpp
// Functions: 0x0046eae8 to 0x0046ed41, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <string>

// The specializations defined further down, declared before their first use.
template <>
bool std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Grow( size_type _N, bool _Trim );
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >& std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::assign( const wchar_t* _S, size_type _N );
template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Copy( size_type _N );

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

// FUNCTION: STARFLEETOP 0x0046eb57
template <>
std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >& std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::assign( const wchar_t* _S, size_type _N )
{
	if (_Grow( _N, true ))
	{
		std::char_traits<wchar_t>::copy( _Ptr, _S, _N );
		_Eos( _N );
	}
	return (*this);
}

// The original's _Grow has no _FROZEN reference-count test, as in std::string's (0x00403dae).
// FUNCTION: STARFLEETOP 0x0046eb99
template <>
bool std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Grow( size_type _N, bool _Trim )
{
	if (max_size() < _N)
		_Xlen();
	if (_Trim)
		_Len = 0;
	else if (_N < _Len)
		_Len = _N;
	if (_Ptr == 0 || _Refcnt( _Ptr ) == 0)
	{
		if (_N == 0)
		{
			if (_Trim)
				_Tidy( true );
			else if (_Ptr != 0)
				_Eos( 0 );
			return (false);
		}
		if (_Trim)
		{
			if (_Res <= 0x1f && _Res >= _N)
				return (true);
			_Tidy( true );
		}
		else if (_Res >= _N)
			return (true);
	}
	else if (_N == 0)
	{
		_Tidy( true );
		return (false);
	}
	_Copy( _N );
	return (true);
}

// FUNCTION: STARFLEETOP 0x0046ec27
template <>
void std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::_Copy( size_type _N )
{
	size_type _Ns = _N | _MIN_SIZE;
	if (max_size() < _Ns)
		_Ns = _N;
	wchar_t* _S;
	_TRY_BEGIN
		_S = allocator.allocate( _Ns + 2, (void*)0 );
	_CATCH_ALL
		_Ns = _N;
		_S = allocator.allocate( _Ns + 2, (void*)0 );
	_CATCH_END
	if (0 < _Len)
		std::char_traits<wchar_t>::copy( _S + 1, _Ptr, _Len );
	size_type _Olen = _Len;
	_Tidy( true );
	_Ptr = _S + 1;
	_Refcnt( _Ptr ) = 0;
	_Res = _Ns;
	_Eos( _Olen );
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0046ed29
void fn_0046ed29()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0046ed35
void fn_0046ed35()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0046ed41
void fn_0046ed41()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix at 0x00910660; its name is not known.
// FUNCTION: STARFLEETOP 0x0046ed52
tMatrix g_00910660;

// MATCH-ONLY: a helper that is never called; it uses the two specializations above, so that VC6
// emits them: with inlining off, so that it calls the constructor instead of expanding it.
#pragma inline_depth( 0 )
void fn_0046eae8_emit( const wchar_t* text )
{
	std::wstring string( text );
}
#pragma inline_depth()
