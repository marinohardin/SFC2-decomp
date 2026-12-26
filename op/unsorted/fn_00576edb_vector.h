//	fn_00576edb_vector.h: the vector of tDatabaseInfo whose insert is 0x00576edb.
// Evidence:  calls (original file unknown)

#ifndef fn_00576edb_vector_h
#define fn_00576edb_vector_h 1

#include <vector>
#include "Common/Database/FileDatabaseMgr.h"

typedef nDatabase::tFileDatabaseMgr::tDatabaseInfo fn_00576edb_elem;

// The library's construct() instantiation for tDatabaseInfo (unsorted/fn_00577000.cpp).
void fn_00577111(fn_00576edb_elem* _P, const fn_00576edb_elem& _V);

// HYPOTHESIS: 0x00576a95 is the element's assignment.
#include "unsorted/fn_00576a95_owner.h"

// HYPOTHESIS: an STL vector of 44-byte elements (an allocator byte, then first, last and end).
struct fn_00576edb_vector
{
	char m00;
	fn_00576edb_elem *_First;
	fn_00576edb_elem *_Last;
	fn_00576edb_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_00576edb_elem *_F, fn_00576edb_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_00576edb_elem(); }
	fn_00576edb_elem *_Ucopy(const fn_00576edb_elem *_F, const fn_00576edb_elem *_L,
		fn_00576edb_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_00577111(_P, *_F);
		return (_P); }
	void _Ufill(fn_00576edb_elem *_F, unsigned int _N, const fn_00576edb_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_00577111(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_00576edb_elem *_Allocate(int _N, fn_00576edb_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_00576edb_elem *)operator new((unsigned int)_N * sizeof (fn_00576edb_elem))); }
	void _Fill(fn_00576edb_elem *_F, fn_00576edb_elem *_L, const fn_00576edb_elem &_X)
		{for (; _F != _L; ++_F)
			((fn_00576a95_owner*)_F)->fn_00576a95(_X); }
	fn_00576edb_elem *_Copy_backward(fn_00576edb_elem *_F, fn_00576edb_elem *_L,
		fn_00576edb_elem *_X)
		{while (_F != _L)
			((fn_00576a95_owner*)(--_X))->fn_00576a95(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_00576edb(fn_00576edb_elem *_P, unsigned int _M, const fn_00576edb_elem &_X);
};

// MATCH-ONLY: the library's insert of a count of values, an inline specialization that calls it by the
// name it is claimed under, so that every unit's copy of vector::push_back is the exe's (0x00576eca,
// claimed in unsorted/fn_00576E12.cpp).
template<> inline void std::vector< fn_00576edb_elem >::insert( iterator _P, size_type _M, const fn_00576edb_elem& _X )
{
	((fn_00576edb_vector*)this)->fn_00576edb( _P, _M, _X );
}

#endif	// fn_00576edb_vector_h
