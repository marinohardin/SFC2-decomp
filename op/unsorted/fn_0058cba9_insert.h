//	fn_0058cba9_insert.h: the vector inserts 0x0058cba9 and 0x0058ce20.
// Evidence:  calls (original name and file unknown); claimed in unsorted/fn_0058C000.cpp

#ifndef fn_0058cba9_insert_h
#define fn_0058cba9_insert_h 1

#include <vector>
#include "unsorted/tFighterSpecEntry.h"
#include "unsorted/tSpecEntry.h"

class fn_0058caac_elem;
class fn_0058cb98_elem;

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

// MATCH-ONLY: a unit that only calls the inserts defines this first; written as the unit that claims
// them writes them, so that the copies it compiles equal the original's rather than the library's.
#ifdef FN_0058CBA9_INLINE_INSERTS
template<> inline void std::vector< fn_0058caac_elem * >::insert( iterator _P, size_type _M, fn_0058caac_elem * const& _X )
{
	fn_0058cba9_vector<tSpecEntry>* v = (fn_0058cba9_vector<tSpecEntry>*)this;
	tSpecEntry* pos = (tSpecEntry*)_P;
	const tSpecEntry& x = *(const tSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}

template<> inline void std::vector< fn_0058cb98_elem * >::insert( iterator _P, size_type _M, fn_0058cb98_elem * const& _X )
{
	fn_0058cba9_vector<tFighterSpecEntry>* v = (fn_0058cba9_vector<tFighterSpecEntry>*)this;
	tFighterSpecEntry* pos = (tFighterSpecEntry*)_P;
	const tFighterSpecEntry& x = *(const tFighterSpecEntry*)&_X;
	FN_00571E33_INSERT_BODY( tFighterSpecEntry, v->first, v->last, v->limit, fn_0058cba9_size( v ), pos, _M, x )
}
#endif

#endif	// fn_0058cba9_insert_h
