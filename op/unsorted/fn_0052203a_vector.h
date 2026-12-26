//	fn_0052203a_vector.h: the library's vector::erase( iterator ) for an 8-byte element (0x0052203a).
//	The body is in unsorted/fn_00522000.cpp.

#ifndef fn_0052203a_vector_h
#define fn_0052203a_vector_h 1

#include <vector>
#include "unsorted/fn_00522441_vector.h"

template<> std::vector< fn_00522441_elem >::iterator std::vector< fn_00522441_elem >::erase( iterator _P );

#endif // fn_0052203a_vector_h
