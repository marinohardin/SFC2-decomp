//	fn_0067bfc0_vector.h: the class of the range copy at 0x0067bfc0.
//	Moved from unsorted/fn_0067BFC0.cpp so unsorted/fn_00677000.cpp can read it.

#ifndef fn_0067bfc0_vector_h
#define fn_0067bfc0_vector_h 1

#include "unsorted/ProjectivePoint.h"

struct fn_0067bfc0_vector
{
	CryptoPP::ProjectivePoint* fn_0067bfc0( CryptoPP::ProjectivePoint* first, CryptoPP::ProjectivePoint* last,
		CryptoPP::ProjectivePoint* dest );
};

#endif	// fn_0067bfc0_vector_h
