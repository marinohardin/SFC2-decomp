//	fn_007212e0_vector.h
//
//	The helpers of the vector of language tag pointers, which unsorted/fn_00721000.cpp defines by the
//	names the symbol table gives the elements' destructor and _Construct. A unit that uses the
//	whole-class model of unsorted/fn_00677940_vector.h does not include this header.
//
#if !defined( fn_007212e0_vector_h )
#define fn_007212e0_vector_h

#include <vector>

#include "Common/SmartPtr.h"

class tLanguageTag;

// MATCH-ONLY: declared as specializations so that no other unit emits the library's copies.
template<> void std::vector< tSmartPtr<tLanguageTag> >::_Destroy( iterator _F, iterator _L );
template<> std::vector< tSmartPtr<tLanguageTag> >::iterator std::vector< tSmartPtr<tLanguageTag> >::_Ucopy( const_iterator _F, const_iterator _L, iterator _P );
template<> void std::vector< tSmartPtr<tLanguageTag> >::_Ufill( iterator _F, size_type _N, const tSmartPtr<tLanguageTag>& _X );

#endif
