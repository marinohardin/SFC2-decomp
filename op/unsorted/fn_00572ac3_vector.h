//	fn_00572ac3_vector.h: the copy constructor of the political tension matrix's vector.
// Evidence:  0x00572ac3, the library's copy constructor for tPoliticalTensionVector.

#if !defined( fn_00572ac3_vector_h )
#define fn_00572ac3_vector_h

#include <vector>
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the out-of-line element copy construction 0x0053c357 (the library's _Construct),
// claimed with a placeholder for its 0x20-byte element.
struct fn_00572ac3_elem;
void fn_0053c357( fn_00572ac3_elem* dst, const fn_00572ac3_elem& src );

// MATCH-ONLY: the library's copy constructor of the matrix's vector at +0x48, which the matrix's copy
// constructor above calls, as an inline specialization so that
// every unit that emits it compiles the same copy (declared only, VC6 still emits the library's).
// FUNCTION: STARFLEETOP 0x00572ac3
template<>
inline std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >::vector( const std::vector< tPoliticalTensionMatrix::tPoliticalTensionVector >& x )
	: allocator( x.allocator )
{
	_First = allocator.allocate( x.size(), (void*)0 );
	tPoliticalTensionMatrix::tPoliticalTensionVector* last = x._Last;
	tPoliticalTensionMatrix::tPoliticalTensionVector* src = x._First;
	tPoliticalTensionMatrix::tPoliticalTensionVector* dst = _First;
	for( ; src != last; ++dst, ++src )
		fn_0053c357( (fn_00572ac3_elem*)dst, *(const fn_00572ac3_elem*)src );
	_Last = dst;
	_End = dst;
}

#endif
