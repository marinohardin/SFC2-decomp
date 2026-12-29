//	unsorted/fn_0057e338_elem.h
//
//	The assignment of a vector of these (0x0057e338) is in unsorted/fn_0057E000.cpp.
//
#if !defined( fn_0057e338_elem_h )
#define fn_0057e338_elem_h

#include <vector>

#include "unsorted/fn_005505f1_Record.h"

// HYPOTHESIS: the out-of-line element copy construction 0x005501ee (the library's _Construct); the
// element type its other caller uses is declared in unsorted/fn_00550000.cpp.
struct fn_00550092_elem;
void fn_005501ee( fn_00550092_elem* dst, const fn_00550092_elem& src );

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

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x005501ee as this element's _Construct. It is here so that
// every unit that emits the vector's assignment emits the claimed copy.
template<> inline void _Construct( fn_0057e338_elem* _P, const fn_0057e338_elem& _V )
{
	fn_005501ee( (fn_00550092_elem*)_P, *(const fn_00550092_elem*)&_V );
}
};

#endif
