//	unsorted/fn_0057e338_elem.h
//
//	The assignment of a vector of these (0x0057e338) is in unsorted/fn_0057E000.cpp.
//
#if !defined( fn_0057e338_elem_h )
#define fn_0057e338_elem_h

#include "unsorted/fn_005505f1_Record.h"

// HYPOTHESIS: the element of the vector 0x0057e338 assigns: 0x20 bytes with a virtual destructor
// first in its vtable, as the assignment strides and destroys; its real type is not known. It is
// likely fn_00550092_elem, whose copy construction it shares.
struct fn_0057e338_elem
{
	virtual ~fn_0057e338_elem();
	// MATCH-ONLY: the original assigns the element through 0x005505f1, which the casts name.
	fn_0057e338_elem& operator=( const fn_0057e338_elem& other )
	{
		((fn_005505f1_Record*)this)->fn_005505f1( (const fn_005505f1_Record*)&other );
		return *this;
	}

	char	pad04[0x1c];
};

#endif
