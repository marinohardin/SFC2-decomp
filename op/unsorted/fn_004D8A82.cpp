// Unit:      unsorted/fn_004D8A82.cpp
// Functions: 0x004d8a82 to 0x004d8c10, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>

// HYPOTHESIS: a 16-byte record ordered by the float at its start; the types of the other members are
// not known.
struct fn_004d8a82_element
{
	// HYPOTHESIS: a constructor, declared because _Median returns its result as VC6 does for a class
	// that has one.
	fn_004d8a82_element() {}

	bool operator<( const fn_004d8a82_element& other ) const
	{
		return m00 < other.m00;
	}

	float m00;
	int m04;
	int m08;
	int m0c;
};

// HYPOTHESIS: the library's helpers of std::sort (<algorithm>), instantiated for this record.
// MATCH-ONLY: written as specializations so their bodies sit in this unit.
namespace std
{
template<> fn_004d8a82_element _Median( fn_004d8a82_element _X, fn_004d8a82_element _Y, fn_004d8a82_element _Z );
template<> fn_004d8a82_element* _Unguarded_partition( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element _Piv );

// FUNCTION: STARFLEETOP 0x004d8a82
template<> void _Sort( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element* )
{
	for (; _SORT_MAX < _L - _F; )
	{
		fn_004d8a82_element* _M = _Unguarded_partition(_F, _L, _Median(fn_004d8a82_element(*_F),
			fn_004d8a82_element(*(_F + (_L - _F) / 2)), fn_004d8a82_element(*(_L - 1))));
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, (fn_004d8a82_element*)0), _L = _M;
		else
			_Sort(_F, _M, (fn_004d8a82_element*)0), _F = _M;
	}
}

// FUNCTION: STARFLEETOP 0x004d8b35
template<> void _Insertion_sort_1( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element* )
{
	if (_F != _L)
		for (fn_004d8a82_element* _M = _F; ++_M != _L; )
		{
			fn_004d8a82_element _V = *_M;
			if (!(_V < *_F))
				_Unguarded_insert(_M, _V);
			else
			{
				copy_backward(_F, _M, _M + 1);
				*_F = _V;
			}
		}
}

// FUNCTION: STARFLEETOP 0x004d8bb7
template<> fn_004d8a82_element _Median( fn_004d8a82_element _X, fn_004d8a82_element _Y, fn_004d8a82_element _Z )
{
	if (_X < _Y)
		return (_Y < _Z ? _Y : _X < _Z ? _Z : _X);
	else
		return (_X < _Z ? _X : _Y < _Z ? _Z : _Y);
}

// FUNCTION: STARFLEETOP 0x004d8c10
template<> fn_004d8a82_element* _Unguarded_partition( fn_004d8a82_element* _F, fn_004d8a82_element* _L, fn_004d8a82_element _Piv )
{
	for (; ; ++_F)
	{
		for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L);
	}
}
}
