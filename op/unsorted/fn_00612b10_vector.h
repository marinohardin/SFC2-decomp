//	fn_00612b10_vector.h: the vector helper at 0x00612b10.

#ifndef fn_00612b10_vector_h
#define fn_00612b10_vector_h 1

#include "unsorted/Integer.h"

// HYPOTHESIS: the library vector's _Ucopy(first, last, dest) for CryptoPP::Integer, as for
// 0x006791d0; written as a member of a placeholder class.
struct fn_00612b10_vector
{
	CryptoPP::Integer* fn_00612b10( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest );
};

#endif	// fn_00612b10_vector_h
