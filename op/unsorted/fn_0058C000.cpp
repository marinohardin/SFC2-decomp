// Unit:      unsorted/fn_0058C000.cpp
// Functions: 0x0058c202 to 0x0058ce20, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tSpecEntry.h"

// HYPOTHESIS: an element of 0x304 bytes with a virtual destructor and an out-of-line copy
// constructor (under the _Construct at 0x0058d097); its class and its owner are not recovered.
class fn_0058c9d1_elem
{
public:
	fn_0058c9d1_elem( const fn_0058c9d1_elem& other );
	virtual ~fn_0058c9d1_elem();

	char	pad04[0x300];
};

// The library's vector::reserve for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058c9d1
template<> void std::vector< fn_0058c9d1_elem >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0058c9d1_use( std::vector< fn_0058c9d1_elem >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>); 0x0058cba9 is the insert of
// one value it calls. HYPOTHESIS: the element's class is not recovered, and the body does not depend
// on it; it is written as a pointer so that 0x0058edf6's unit can name the same instance.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
class fn_0058caac_elem;
template<> void std::vector< fn_0058caac_elem * >::insert( iterator _P, size_type _M, fn_0058caac_elem * const& _X );

// FUNCTION: STARFLEETOP 0x0058caac
template<> void std::vector< fn_0058caac_elem * >::push_back( fn_0058caac_elem * const& _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0058caac_use( std::vector< fn_0058caac_elem * >& v, fn_0058caac_elem * value )
{
	v.push_back( value );
}

// HYPOTHESIS: an element of 0x138 bytes with a virtual destructor and an out-of-line copy
// constructor (the _Construct at 0x0058d0c4); its class and its owner are not recovered.
class fn_0058cabd_elem
{
public:
	fn_0058cabd_elem( const fn_0058cabd_elem& other );
	virtual ~fn_0058cabd_elem();

	char	pad04[0x134];
};

// The game's out-of-line copy of the library's vector::reserve (<vector>) for that element.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0058cabd
template<> void std::vector< fn_0058cabd_elem >::reserve( size_type _N )
{
	if (capacity() < _N)
		{iterator _S = allocator.allocate(_N, (void *)0);
		_Ucopy(_First, _Last, _S);
		_Destroy(_First, _Last);
		allocator.deallocate(_First, _End - _First);
		_End = _S + _N;
		_Last = _S + size();
		_First = _S; }
}

// MATCH-ONLY: makes the unit emit the specialization above; the caller of the original is not recovered.
void fn_0058cabd_user( std::vector< fn_0058cabd_elem >& v, unsigned int n )
{
	v.reserve( n );
}

// The game's out-of-line copy of the library's vector::push_back (<vector>); 0x0058ce20 is the insert of
// one value it calls. HYPOTHESIS: the element's class is not recovered, and the body does not depend
// on it; it is written as a pointer so that 0x0058ee60's unit can name the same instance.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
class fn_0058cb98_elem;
template<> void std::vector< fn_0058cb98_elem * >::insert( iterator _P, size_type _M, fn_0058cb98_elem * const& _X );

// FUNCTION: STARFLEETOP 0x0058cb98
template<> void std::vector< fn_0058cb98_elem * >::push_back( fn_0058cb98_elem * const& _X )
{
	insert( end(), _X );
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above out of line.
void fn_0058cb98_use( std::vector< fn_0058cb98_elem * >& v, fn_0058cb98_elem * value )
{
	v.push_back( value );
}

// The two inserts are the library's vector::insert(iterator, size_type, const T&) over entries of
// 0x304 bytes (tSpecEntry) and of 0x138 bytes (tFighterSpecEntry), under the names that the
// push_backs above give them.
void fn_0058d097( tSpecEntry* _P, const tSpecEntry& _V );
void fn_0058d0c4( tFighterSpecEntry* _P, const tFighterSpecEntry& _V );

inline void fn_00571e33_construct( tSpecEntry* p, const tSpecEntry& v )
{
	fn_0058d097( p, v );
}

inline void fn_00571e33_assign( tSpecEntry* p, const tSpecEntry& v )
{
	p->fn_00590400( &v );
}

inline void fn_00571e33_construct( tFighterSpecEntry* p, const tFighterSpecEntry& v )
{
	fn_0058d0c4( p, v );
}

inline void fn_00571e33_assign( tFighterSpecEntry* p, const tFighterSpecEntry& v )
{
	p->fn_0058d0f1( &v );
}

#include "unsorted/fn_00571e33_insert.h"

// HYPOTHESIS: the layout of the vector, with the members typed by the element it really holds.
template<class T> struct fn_0058cba9_vector
{
	char	allocator[4];
	T*	first;
	T*	last;
	T*	limit;
};

// MATCH-ONLY: the library's size(), inlined by the original
template<class T> inline unsigned int fn_0058cba9_size( fn_0058cba9_vector<T>* v )
{
	return v->first == 0 ? 0 : v->last - v->first;
}

// FUNCTION: STARFLEETOP 0x0058cba9
template<> void std::vector< fn_0058caac_elem * >::insert( iterator _P, size_type _M, fn_0058caac_elem * const& _X )
{
	fn_0058cba9_vector<tSpecEntry>* v = (fn_0058cba9_vector<tSpecEntry>*)this;
	tSpecEntry* pos = (tSpecEntry*)_P;
	const tSpecEntry& x = *(const tSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}

// FUNCTION: STARFLEETOP 0x0058ce20
template<> void std::vector< fn_0058cb98_elem * >::insert( iterator _P, size_type _M, fn_0058cb98_elem * const& _X )
{
	fn_0058cba9_vector<tFighterSpecEntry>* v = (fn_0058cba9_vector<tFighterSpecEntry>*)this;
	tFighterSpecEntry* pos = (tFighterSpecEntry*)_P;
	const tFighterSpecEntry& x = *(const tFighterSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tFighterSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}
