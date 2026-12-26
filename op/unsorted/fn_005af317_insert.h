//	fn_005af317_insert.h: the fill insert of a vector of the class of 0x005af139.
// Evidence:  0x005af317, the library's insert; its callees are claimed in unsorted/fn_005AF000.cpp.

#if !defined( fn_005af317_insert_h )
#define fn_005af317_insert_h

#include <algorithm>
#include <vector>
#include "unsorted/fn_005af139_object.h"

// HYPOTHESIS: a member of unidentified type, assigned through 0x0053e0e7.
class fn_0053e0e7_object
{
public:
	void fn_0053e0e7( const fn_0053e0e7_object &other );
};

// The library's helpers for the same class, defined in unsorted/fn_005AF000.cpp; the insert
// and the erase call them.
namespace std
{
template<> fn_005af139_object* copy( fn_005af139_object* _F, fn_005af139_object* _L, fn_005af139_object* _X );
template<> fn_005af139_object* copy_backward( fn_005af139_object* _F, fn_005af139_object* _L, fn_005af139_object* _X );
template<> void _Construct( fn_005af139_object* _P, const fn_005af139_object& _V );
}

// HYPOTHESIS: a word and the member assigned through 0x0053e0e7; the class is not identified.
class fn_005afaa6_object
{
public:
	fn_005afaa6_object &operator=( const fn_005afaa6_object &other );

	int field_00;
	fn_0053e0e7_object field_04;
};

// MATCH-ONLY: the library's fill for the insert below. The original's first fill assigns the inner
// pair through 0x005afaa6, which the casts name.
inline void fn_005af317_fill( fn_005af139_object* _F, fn_005af139_object* _L, const fn_005af139_object& _X )
{
	for (; _F != _L; ++_F)
	{
		_F->field_00.first = _X.field_00.first;
		*(fn_005afaa6_object*)&_F->field_00.second = *(const fn_005afaa6_object*)&_X.field_00.second;
	}
}

// The library's vector::insert( iterator, size_type, const T& ) for the class of 0x005af139.
// MATCH-ONLY: written as an inline specialization so that every unit that emits it compiles the
// same copy.
// FUNCTION: STARFLEETOP 0x005af317
template<> inline void std::vector<fn_005af139_object>::insert( iterator _P, size_type _M, const fn_005af139_object& _X )
{
	if (_End - _Last < _M)
	{
		size_type _N = size() + (_M < size() ? size() : _M);
		iterator _S = allocator.allocate(_N, (void *)0);
		iterator _Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if (_Last - _P < _M)
	{
		_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		fn_005af317_fill(_P, _Last, _X);
		_Last += _M;
	}
	else if (0 < _M)
	{
		_Ucopy(_Last - _M, _Last, _Last);
		copy_backward(_P, _Last - _M, _Last);
		fill(_P, _P + _M, _X);
		_Last += _M;
	}
}

#endif
