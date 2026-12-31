//	fn_00612bb0_vector.h: the vector helper 0x00612bb0, which 0x00610250 calls.

#ifndef fn_00612bb0_vector_h
#define fn_00612bb0_vector_h

#include "unsorted/fn_0060f640_str.h"

// HYPOTHESIS: the library vector's _Destroy for the string class at 0x0060f640; the element type
// is read from its size and its virtual destructor.
struct fn_00612bb0_vector
{
	void fn_00612bb0( fn_0060f640_str* first, fn_0060f640_str* last );
};

#endif // fn_00612bb0_vector_h
