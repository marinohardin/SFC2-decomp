//	fn_004345bf_elem.h: the 0xc-byte element of the vector whose range erase is 0x004345bf.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004345bf_elem_h
#define fn_004345bf_elem_h 1

#include <vector>
#include "unsorted/Integer.h"

// HYPOTHESIS: a 0xc-byte element with a virtual destructor, assigned through 0x0060f790; it may
// be c_004329af_entry of unsorted/tNetControl.h. Its real type is not known.
struct fn_004345bf_elem
{
	virtual ~fn_004345bf_elem();
	// MATCH-ONLY: the original assigns the element through 0x0060f790, which the casts name.
	fn_004345bf_elem& operator=( const fn_004345bf_elem& other )
	{
		*(CryptoPP::Integer*)this = *(const CryptoPP::Integer*)&other;
		return *this;
	}

	char	pad04[0x8];
};

// The specialization is defined in unsorted/tNetControl_00434289.cpp.
template<>
std::vector< fn_004345bf_elem >::iterator std::vector< fn_004345bf_elem >::erase( iterator first, iterator last );

#endif	// fn_004345bf_elem_h
