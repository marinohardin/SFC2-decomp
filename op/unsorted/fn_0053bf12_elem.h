#ifndef fn_0053bf12_elem_h
#define fn_0053bf12_elem_h

#include "unsorted/fn_0045beac_object.h"

// HYPOTHESIS: the element of the vector above: 0x20 bytes with a virtual destructor first in its
// vtable, as the insert below strides and destroys; its real type is not known.
struct fn_0053bf12_elem
{
	virtual ~fn_0053bf12_elem();
	// MATCH-ONLY: the original assigns the element through 0x0045beac, which the casts name.
	fn_0053bf12_elem& operator=( const fn_0053bf12_elem& other )
	{
		*(fn_0045beac_object*)this = *(const fn_0045beac_object*)&other;
		return *this;
	}

	char	pad04[0x1c];
};

#endif
