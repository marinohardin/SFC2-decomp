//	fn_0054c6bb_vector.h: the vector of tClientHex: its insert (0x0054c6bb) and its resize (0x0054c64f).
// Evidence:  library (STL)

#ifndef fn_0054c6bb_vector_h
#define fn_0054c6bb_vector_h 1

#include <vector>

#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"

// The library's _Construct(_P, _V) at 0x0054ca35 is claimed on the element's stand-in of
// unsorted/fn_0054CACB.cpp; here the same elements are tClientHex.
class fn_0054cacb_elem;
namespace std { void _Construct(fn_0054cacb_elem* _P, const fn_0054cacb_elem& _V); }

typedef nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex fn_0054c6bb_elem;

// HYPOTHESIS: an STL vector of 44-byte elements (an allocator byte, then first, last and end).
struct fn_0054c6bb_vector
{
	char m00;
	fn_0054c6bb_elem *_First;
	fn_0054c6bb_elem *_Last;
	fn_0054c6bb_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_0054c6bb_elem(); }
	fn_0054c6bb_elem *_Ucopy(const fn_0054c6bb_elem *_F, const fn_0054c6bb_elem *_L,
		fn_0054c6bb_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct((fn_0054cacb_elem*)_P, *(const fn_0054cacb_elem*)_F);
		return (_P); }
	void _Ufill(fn_0054c6bb_elem *_F, unsigned int _N, const fn_0054c6bb_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			std::_Construct((fn_0054cacb_elem*)_F, *(const fn_0054cacb_elem*)&_X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_0054c6bb_elem *_Allocate(int _N, fn_0054c6bb_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_0054c6bb_elem *)operator new((unsigned int)_N * sizeof (fn_0054c6bb_elem))); }
	void _Fill(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L, const fn_0054c6bb_elem &_X)
		{for (; _F != _L; ++_F)
			_F->operator=(_X); }
	fn_0054c6bb_elem *_Copy_backward(fn_0054c6bb_elem *_F, fn_0054c6bb_elem *_L,
		fn_0054c6bb_elem *_X)
		{while (_F != _L)
			(--_X)->operator=(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_0054c6bb(fn_0054c6bb_elem *_P, unsigned int _M, const fn_0054c6bb_elem &_X);
};

// The vector's erase is only declared, so that resize calls it.
template<> std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::iterator std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::erase( iterator _F, iterator _L );

// HYPOTHESIS: the library's vector resize for this element.
// MATCH-ONLY: written as a specialization inline and shared, so that every unit's copy is this one.
// FUNCTION: STARFLEETOP 0x0054c64f
template<> inline void std::vector< nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex >::resize( size_type _N, const nStoredProcedureArguments::tMetaMapDataRequest::tResponse::tClientHex& _X )
{
	if (size() < _N)
		// MATCH-ONLY: insert, called as the claim of its body declares it.
		((fn_0054c6bb_vector*)this)->fn_0054c6bb(end(), _N - size(), _X);
	else if (_N < size())
		erase(begin() + _N, end());
}

#endif // fn_0054c6bb_vector_h
