// Unit:      unsorted/fn_006F8000.cpp
// Functions: 0x006f80b0 to 0x006f87b0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#include "unsorted/fn_006f7fa0_sort.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "unsorted/fn_0074d41f_Object.h"

extern "C" int atexit(void (*func)(void));

// The library's _Unguarded_insert and _Insertion_sort_1 (<algorithm>) for strings in descending order.
// MATCH-ONLY: written as specializations so their bodies sit in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006f80b0
template<> void _Unguarded_insert( string* _L, string _V, greater< string > _P )
{
	for (string* _M = _L; _P(_V, *--_M); _L = _M)
		*_L = *_M;
	*_L = _V;
}

// FUNCTION: STARFLEETOP 0x006f8220
template<> void _Insertion_sort_1( string* _F, string* _L, greater< string > _P, string* )
{
	if (_F != _L)
		for (string* _M = _F; ++_M != _L; )
			{string _V = *_M;
			if (!_P(_V, *_F))
				_Unguarded_insert(_M, _V, _P);
			else
				{copy_backward(_F, _M, _M + 1);
				*_F = _V; }}
}
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f859; its name is not known.
// FUNCTION: STARFLEETOP 0x006f8760
fn_0074d41f_Object g_00c7f859;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f8780 is not defined in a unit yet.
void fn_006f8780();

// FUNCTION: STARFLEETOP 0x006f8770
void fn_006f8770()
{
	atexit(fn_006f8780);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f858; its name is not known.
// FUNCTION: STARFLEETOP 0x006f87c0
// FUNCTION: STARFLEETOP 0x006f87b0
// FUNCTION: STARFLEETOP 0x006f87a0
fn_0074d8ad_Object g_00c7f858;
