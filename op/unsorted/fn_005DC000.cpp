// Unit:      unsorted/fn_005DC000.cpp
// Functions: 0x005dc040 to 0x005dc621, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include <algorithm>
#include "unsorted/fn_005dc089_elem.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the library's construct helper held out of line for this value, as 0x005a2162.
// FUNCTION: STARFLEETOP 0x005dc089
void fn_005dc089(fn_005dc089_value* dest, const fn_005dc089_value& src)
{
	new ((void*)dest) fn_005dc089_value(src);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc0ff
void fn_005dc0ff()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc10b
void fn_005dc10b()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005dc117
void fn_005dc117()
{
	atexit(fn_004bd431);
}

// The library's _Sort_0 (the body of std::sort) and _Sort (<algorithm>) for the server list's
// entries, and the helpers they call: _Unguarded_insert (0x005dc2c6), _Insertion_sort_1
// (0x005dc3b1), _Median (0x005dc4b0) and _Unguarded_partition (0x005dc5b6).
// MATCH-ONLY: written as specializations so the bodies sit in this unit.
namespace std
{
template<> void _Sort( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem* );
template<> void _Unguarded_insert( fn_005dc089_elem* _L, fn_005dc089_elem _V );
template<> void _Insertion_sort_1( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem* );
template<> fn_005dc089_elem _Median( fn_005dc089_elem _X, fn_005dc089_elem _Y, fn_005dc089_elem _Z );
template<> fn_005dc089_elem* _Unguarded_partition( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem _Piv );

// FUNCTION: STARFLEETOP 0x005dc123
template<> void _Sort_0( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L);
	else
	{
		_Sort(_F, _L, (fn_005dc089_elem*)0);
		_Insertion_sort(_F, _F + _SORT_MAX);
		for (_F += _SORT_MAX; _F != _L; ++_F)
			_Unguarded_insert(_F, fn_005dc089_elem(*_F));
	}
}

// FUNCTION: STARFLEETOP 0x005dc1a3
template<> void _Sort( fn_005dc089_elem* _F, fn_005dc089_elem* _L, fn_005dc089_elem* )
{
	for (; _SORT_MAX < _L - _F; )
		{fn_005dc089_elem* _M = _Unguarded_partition(_F, _L, _Median(fn_005dc089_elem(*_F),
			fn_005dc089_elem(*(_F + (_L - _F) / 2)), fn_005dc089_elem(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (fn_005dc089_elem*)0), _L = _M;
		else
			_Sort(_F, _M, (fn_005dc089_elem*)0), _F = _M; }
}
}

// The implicit copy constructor of fn_005dc089_value.
// FUNCTION: STARFLEETOP 0x005dc2a9 ??0fn_005dc089_value@@QAE@ABU0@@Z

// MATCH-ONLY: with inline expansion off, makes this unit emit the constructor above. Not a
// function of the original.
#pragma inline_depth( 0 )
void fn_emit_fn_005dc089_value(void* dest, const fn_005dc089_value& src)
{
	new (dest) fn_005dc089_value(src);
}
#pragma inline_depth()
