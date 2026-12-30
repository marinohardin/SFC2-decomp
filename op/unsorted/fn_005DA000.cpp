// Unit:      unsorted/fn_005DA000.cpp
// Functions: 0x005da0ed to 0x005da2a0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a second copy of the basic_string<char> members, whose traits copy character by
// character and whose _Grow calls its own _Copy (0x005da242). A reduced stand-in of the standard
// class keeps the call to _Tidy (0x005da20a) under its name.
#include "unsorted/fn_005da180_string.h"












































// HYPOTHESIS: this copy's npos; it is not the one of std::string (0x00795648).
extern const unsigned int g_007b4be8;

// FUNCTION: STARFLEETOP 0x005da0ed
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_005da0ed(const char* _S, unsigned int _M)
{
	if (g_007b4be8 - _Len <= _M)
		_Xlen();
	unsigned int _N;
	if (0 < _M && fn_005da180(_N = _Len + _M, false))
	{
		std::char_traits<char>::copy(_Ptr + _Len, _S, _M);
		_Eos(_N);
	}
	return (*this);
}

// FUNCTION: STARFLEETOP 0x005da143
std::basic_string<char, std::char_traits<char>, std::allocator<char> >& std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_005da143(const char* _S, unsigned int _N)
{
	if (fn_005da180(_N, true))
	{
		std::char_traits<char>::copy(_Ptr, _S, _N);
		_Eos(_N);
	}
	return (*this);
}

// FUNCTION: STARFLEETOP 0x005da180
bool std::basic_string<char, std::char_traits<char>, std::allocator<char> >::fn_005da180(unsigned int _N, bool _Trim)
{
	if (max_size() < _N)
		_Xlen();
	if (_Trim)
		_Len = 0;
	else if (_N < _Len)
		_Len = _N;
	if (_Ptr == 0 || ((unsigned char*)_Ptr)[-1] == 0)
	{
		if (_N == 0)
		{
			if (_Trim)
			{
				_Tidy(true);
				return (false);
			}
			if (_Ptr == 0)
				return (false);
			_Len = 0;
			_Eos(0);
			return (false);
		}
		if (_Trim)
		{
			if (_Res <= 0x1f && _Res >= _N)
				return (true);
			_Tidy(true);
		}
		else if (_Res >= _N)
			return (true);
	}
	else if (_N == 0)
	{
		_Tidy(true);
		return (false);
	}
	return (fn_005da242(_N), true);
}

// FUNCTION: STARFLEETOP 0x005da20a
template <class C, class Tr, class A>
void std::basic_string<C, Tr, A>::_Tidy(bool _Built)
{
	if (!_Built || _Ptr == 0)
		;
	else if (_Refcnt(_Ptr) != 0)
		--_Refcnt(_Ptr);
	else
		_Al.deallocate(_Ptr - 1, _Res + 2);
	_Ptr = 0, _Len = 0, _Res = 0;
}

// The library's _Copy; its tail after the catch block starts at 0x005da2a0.
// HYPOTHESIS: one instruction differs: the store of the end character has its base and index
// registers the other way round (the original's is [edi+eax]). Tried: _Eos written out, the index
// first, an integer sum, _Olen declared first, _N in its place.
// FUNCTION: STARFLEETOP 0x005da242
template <class C, class Tr, class A>
void std::basic_string<C, Tr, A>::fn_005da242(unsigned int _N)
{
	unsigned int _Ns = _N | 0x1f;
	if (max_size() < _Ns)
		_Ns = _N;
	C* _S;
	try
	{
		_S = _Al.allocate(_Ns + 2, (void*)0);
	}
	catch (...)
	{
		_Ns = _N;
		_S = _Al.allocate(_Ns + 2, (void*)0);
	}
	if (0 < _Len)
		Tr::copy(_S + 1, _Ptr, _Len);
	unsigned int _Olen = _Len;
	_Tidy(true);
	_Ptr = _S + 1;
	_Refcnt(_Ptr) = 0;
	_Res = _Ns;
	_Eos(_Olen);
}
