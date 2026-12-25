#include <algorithm>
#include <vector>
#include <new>

#include "Common/Database/DatabaseID.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: a member of unidentified type, assigned through 0x0053e0e7.
class fn_0053e0e7_object
{
public:
	void fn_0053e0e7( const fn_0053e0e7_object &other );
};

#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005af139_object.h"

// The order of the characters' sort (0x005afb95): by the hex's first coordinate, then its second.
// FUNCTION: STARFLEETOP 0x005af00b
bool fn_005af00b( const tServCharacter& a, const tServCharacter& b )
{
	if( ( (const fn_005430ad_owner&)a ).fn_005434b1().fn_0055f269() < ( (const fn_005430ad_owner&)b ).fn_005434b1().fn_0055f269() )
		return true;
	if( ( (const fn_005430ad_owner&)a ).fn_005434b1().fn_0055f269() == ( (const fn_005430ad_owner&)b ).fn_005434b1().fn_0055f269()
		&& ( (const fn_005430ad_owner&)a ).fn_005434b1().fn_005e8f21() < ( (const fn_005430ad_owner&)b ).fn_005434b1().fn_005e8f21() )
		return true;
	else
		return false;
}

// FUNCTION: STARFLEETOP 0x005af139
fn_005af139_object::~fn_005af139_object()
{
}

#include "unsorted/fn_005b69e9_element.h"
// The class is in unsorted/fn_005b69e9_element.h; empty lines keep the line numbers.






#include "unsorted/fn_005af141_object.h"

// MATCH-ONLY: the search as an inlined helper, so that the end is read before the start.
inline fn_005b69e9_element* fn_005af141_find(fn_005b69e9_element* first, fn_005b69e9_element* last, int value )
{
	for ( ; first != last; ++first )
	{
		if ( first->fn_005b69e9( value ) )
			break;
	}
	return first;
}

// FUNCTION: STARFLEETOP 0x005af141
bool fn_005af141_object::fn_005af141( int value )
{
	fn_005b69e9_element* found = fn_005af141_find( field_84.begin(), field_84.end(), value );
	bool result = found != field_84.end();
	return result;
}

// FUNCTION: STARFLEETOP 0x005af1ce
template<> std::vector<fn_005bb6fc_element>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
void fn_005af1ce_use( std::vector<fn_005bb6fc_element> * elements )
{
	elements->~vector();
}

// HYPOTHESIS: the library's vector::push_back for two element types that are not identified
// (their insert( iterator, size_type, const T& ) is 0x005af5ae and 0x005af7d1).
// HYPOTHESIS: 0x20 bytes, as the stride of the insert at 0x005af5ae shows.
struct fn_005af201_element
{
	int field_00[8];
};

// Defined at its address below; the push_back calls it.
template<> void std::vector<fn_005af201_element>::insert( iterator _P, size_type _M, const fn_005af201_element& _X );

struct fn_005af306_element
{
	int field_00;
};

// Defined at its address below; the push_back calls it.
template<> void std::vector<fn_005af306_element>::insert( iterator _P, size_type _M, const fn_005af306_element& _X );

// MATCH-ONLY: a derived class stands for each instance, so that the library's push_back has
// source lines here without a use that only makes it emit.
class fn_005af201_vector : public std::vector< fn_005af201_element >
{
public:
	void push_back( const fn_005af201_element& _X );
};

class fn_005af306_vector : public std::vector< fn_005af306_element >
{
public:
	void push_back( const fn_005af306_element& _X );
};

// FUNCTION: STARFLEETOP 0x005af201
void fn_005af201_vector::push_back( const fn_005af201_element& _X )
{
	insert( end(), 1, _X );
}

// The library's vector::erase( iterator ) for the element of 0x005af1ce.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af212
template<> fn_005bb6fc_element* std::vector<fn_005bb6fc_element>::erase( fn_005bb6fc_element* _P )
{
	copy( _P + 1, end(), _P );
	_Destroy( _Last - 1, _Last );
	--_Last;
	return (_P);
}

// MATCH-ONLY: never called; makes VC6 emit the erase above out of line.
void fn_005af212_use( std::vector<fn_005bb6fc_element> * elements )
{
	elements->erase( elements->begin() );
}

// FUNCTION: STARFLEETOP 0x005af266
template<> std::vector<fn_005af139_object>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
void fn_005af266_use( std::vector<fn_005af139_object> * objects )
{
	objects->~vector();
}

// The range erase of the same class, defined at its address below; the resize calls it.
template<> fn_005af139_object* std::vector<fn_005af139_object>::erase( fn_005af139_object* _F, fn_005af139_object* _L );
// The insert too is defined below and called by the resize.
template<> void std::vector<fn_005af139_object>::insert( iterator _P, size_type _M, const fn_005af139_object& _X );

// The library's vector::resize for the same class.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af299
template<> void std::vector<fn_005af139_object>::resize( size_type _N, const fn_005af139_object& _X )
{
	if (size() < _N)
		insert( end(), _N - size(), _X );
	else if (_N < size())
		erase( begin() + _N, end() );
}

// MATCH-ONLY: never called; makes VC6 emit the resize above out of line.
void fn_005af299_use( std::vector<fn_005af139_object> * objects, const fn_005af139_object& value )
{
	objects->resize( 0, value );
}

// FUNCTION: STARFLEETOP 0x005af306
void fn_005af306_vector::push_back( const fn_005af306_element& _X )
{
	insert( end(), 1, _X );
}

// The library's helpers for the same class, defined at their addresses below; the insert and the
// erase call them.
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
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af317
template<> void std::vector<fn_005af139_object>::insert( iterator _P, size_type _M, const fn_005af139_object& _X )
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

// The library's vector::erase( iterator, iterator ) for the class of 0x005af139.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af56a
template<> fn_005af139_object* std::vector<fn_005af139_object>::erase( fn_005af139_object* _F, fn_005af139_object* _L )
{
	fn_005af139_object* _S = copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return (_F);
}

#include "unsorted/fn_005aeb4d_element.h"





namespace std
{
template<> void _Construct( fn_005aeb4d_element* _P, const fn_005aeb4d_element& _V );
}

// MATCH-ONLY: the library's inline helpers of the insert below. The original's insert constructs,
// assigns and destroys these elements through the bodies of other element types (0x005afa4e,
// 0x005afa7b, 0x005bb6fc), which the casts name.
inline void fn_005af5ae_construct( fn_005af201_element* _P, const fn_005af201_element& _V )
{
	std::_Construct( (fn_005aeb4d_element*)_P, *(const fn_005aeb4d_element*)&_V );
}

inline void fn_005af5ae_assign( fn_005af201_element* _P, const fn_005af201_element& _V )
{
	*(fn_005bb6fc_element*)_P = *(const fn_005bb6fc_element*)&_V;
}

inline void fn_005af5ae_destroy( fn_005af201_element* _F, fn_005af201_element* _L )
{
	for (; _F != _L; ++_F)
		((fn_005bb6fc_element*)_F)->~fn_005bb6fc_element();
}

inline fn_005af201_element* fn_005af5ae_ucopy( const fn_005af201_element* _F, const fn_005af201_element* _L, fn_005af201_element* _P )
{
	for (; _F != _L; ++_P, ++_F)
		fn_005af5ae_construct(_P, *_F);
	return (_P);
}

inline void fn_005af5ae_ufill( fn_005af201_element* _F, unsigned int _N, const fn_005af201_element& _X )
{
	for (; 0 < _N; --_N, ++_F)
		fn_005af5ae_construct(_F, _X);
}

inline void fn_005af5ae_fill( fn_005af201_element* _F, fn_005af201_element* _L, const fn_005af201_element& _X )
{
	for (; _F != _L; ++_F)
		fn_005af5ae_assign(_F, _X);
}

inline void fn_005af5ae_copy_backward( fn_005af201_element* _F, fn_005af201_element* _L, fn_005af201_element* _X )
{
	while (_F != _L)
		fn_005af5ae_assign(--_X, *--_L);
}

// The library's vector::insert( iterator, size_type, const T& ) for the element of the push_back
// at 0x005af201.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af5ae
template<> void std::vector<fn_005af201_element>::insert( iterator _P, size_type _M, const fn_005af201_element& _X )
{
	if (_End - _Last < _M)
	{
		size_type _N = size() + (_M < size() ? size() : _M);
		iterator _S = allocator.allocate(_N, (void *)0);
		iterator _Q = fn_005af5ae_ucopy(_First, _P, _S);
		fn_005af5ae_ufill(_Q, _M, _X);
		fn_005af5ae_ucopy(_P, _Last, _Q + _M);
		fn_005af5ae_destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if (_Last - _P < _M)
	{
		fn_005af5ae_ucopy(_P, _Last, _P + _M);
		fn_005af5ae_ufill(_Last, _M - (_Last - _P), _X);
		fn_005af5ae_fill(_P, _Last, _X);
		_Last += _M;
	}
	else if (0 < _M)
	{
		fn_005af5ae_ucopy(_Last - _M, _Last, _Last);
		fn_005af5ae_copy_backward(_P, _Last - _M, _Last);
		fn_005af5ae_fill(_P, _P + _M, _X);
		_Last += _M;
	}
}

// The library's vector::insert( iterator, size_type, const T& ) for the element of the push_back
// at 0x005af306.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005af7d1
template<> void std::vector<fn_005af306_element>::insert( iterator _P, size_type _M, const fn_005af306_element& _X )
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
		fill(_P, _Last, _X);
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

// The library's copy_backward (<xutility>) for the class of 0x005af139.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005af9a1
template<> fn_005af139_object* copy_backward( fn_005af139_object* _F, fn_005af139_object* _L, fn_005af139_object* _X )
{
	while (_F != _L)
		*--_X = *--_L;
	return (_X);
}

// The library's copy (<xutility>) for the same class.
// FUNCTION: STARFLEETOP 0x005af9d9
template<> fn_005af139_object* copy( fn_005af139_object* _F, fn_005af139_object* _L, fn_005af139_object* _X )
{
	for (; _F != _L; ++_X, ++_F)
		*_X = *_F;
	return (_X);
}

// The library's _Construct (<xmemory>) for the same class.
// FUNCTION: STARFLEETOP 0x005afa10
template<> void _Construct( fn_005af139_object* _P, const fn_005af139_object& _V )
{
	new ((void*)_P) fn_005af139_object(_V);
}
};

// The game's out-of-line copy of the library's inline _Construct (<xmemory>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005afa4e
template<> void _Construct( fn_005aeb4d_element* _P, const fn_005aeb4d_element& _V )
{
	new ((void*)_P) fn_005aeb4d_element(_V);
}
};

// FUNCTION: STARFLEETOP 0x005afa7b
fn_005bb6fc_element &fn_005bb6fc_element::operator=( const fn_005bb6fc_element &other )
{
	field_00 = other.field_00;
	field_04 = other.field_04;
	field_18[0] = other.field_18[0];
	field_18[1] = other.field_18[1];
	return *this;
}

// FUNCTION: STARFLEETOP 0x005afaa6
fn_005afaa6_object &fn_005afaa6_object::operator=( const fn_005afaa6_object &other )
{
	field_00 = other.field_00;
	field_04.fn_0053e0e7( other.field_04 );
	return *this;
}

// HYPOTHESIS: the library's sort with a predicate (<algorithm>) over points; the element is the
// class whose copy constructor is 0x005b6973, the predicate's type is taken to be a function
// pointer, and the three helpers are 0x005afedf, 0x005afc2d and 0x005afd17.
typedef bool (*fn_005afac3_predicate)( const tHexPoint&, const tHexPoint& );

namespace std
{
template<> void _Insertion_sort_1( tHexPoint* _F, tHexPoint* _L, fn_005afac3_predicate _P, tHexPoint* );
template<> void _Sort( tHexPoint* _F, tHexPoint* _L, fn_005afac3_predicate _P, tHexPoint* );
template<> void _Unguarded_insert( tHexPoint* _L, tHexPoint _V, fn_005afac3_predicate _P );

// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005afac3
template<> void _Sort_0( tHexPoint* _F, tHexPoint* _L, fn_005afac3_predicate _P, tHexPoint* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L, _P);
	else
	{
		_Sort(_F, _L, _P, (tHexPoint*)0);
		_Insertion_sort(_F, _F + _SORT_MAX, _P);
		for (tHexPoint* _M = _F + _SORT_MAX; _M != _L; ++_M)
			_Unguarded_insert(_M, tHexPoint(*_M), _P);
	}
}
};

// The library's random_shuffle helper (<algorithm>) over the 0x20-byte elements.
// HYPOTHESIS: the element is the one of 0x005af1ce; its swap (0x005b00af) is not identified.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
template<> void _Iter_swap( fn_005bb6fc_element* _X, fn_005bb6fc_element* _Y, fn_005bb6fc_element* );

// FUNCTION: STARFLEETOP 0x005afb2f
template<> void _Random_shuffle( fn_005bb6fc_element* _F, fn_005bb6fc_element* _L, int* )
{
	const int _RBITS = 15;
	const int _RMAX = (1U << _RBITS) - 1;
	fn_005bb6fc_element* _Next = _F;
	for (unsigned long _X = 2; ++_Next != _L; ++_X)
	{
		unsigned long _Rm = _RMAX;
		unsigned long _Rn = rand() & _RMAX;
		for (; _Rm < _X && _Rm != ~0UL; _Rm = _Rm << _RBITS | _RMAX)
			_Rn = _Rn << _RBITS | _RMAX;
		iter_swap(_Next, _F + int(_Rn % _X));
	}
}
};

// HYPOTHESIS: the library's sort with a predicate (<algorithm>) over characters; the predicate's
// type is taken to be a function pointer, and the three helpers are 0x005b00fa, 0x005afd6f and
// 0x005afe7e.
typedef bool (*fn_005afb95_predicate)( const tServCharacter&, const tServCharacter& );

namespace std
{
template<> void _Insertion_sort_1( tServCharacter* _F, tServCharacter* _L, fn_005afb95_predicate _P, tServCharacter* );
template<> void _Sort( tServCharacter* _F, tServCharacter* _L, fn_005afb95_predicate _P, tServCharacter* );
template<> void _Unguarded_insert( tServCharacter* _L, tServCharacter _V, fn_005afb95_predicate _P );

// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005afb95
template<> void _Sort_0( tServCharacter* _F, tServCharacter* _L, fn_005afb95_predicate _P, tServCharacter* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L, _P);
	else
	{
		_Sort(_F, _L, _P, (tServCharacter*)0);
		_Insertion_sort(_F, _F + _SORT_MAX, _P);
		for (tServCharacter* _M = _F + _SORT_MAX; _M != _L; ++_M)
			_Unguarded_insert(_M, tServCharacter(*_M), _P);
	}
}
};
