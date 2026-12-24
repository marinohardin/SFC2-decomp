//	fn_00452b6f_elem.h: a 0x20-byte vector element.
// Evidence:  its vector functions (original class unknown)

#ifndef fn_00452b6f_elem_h
#define fn_00452b6f_elem_h 1

#include <vector>

// HYPOTHESIS: the out-of-line element copy construction 0x00452d93.
struct fn_00487fc1_elem;
void fn_00452d93( fn_00487fc1_elem* dst, const fn_00487fc1_elem& src );

// HYPOTHESIS: the element of the vector of unsorted/fn_0045275F.cpp: 0x20 bytes with a virtual
// destructor first in its vtable, as its insert strides and destroys; its real type is not known.
struct fn_00452b6f_elem
{
	virtual ~fn_00452b6f_elem();
	// HYPOTHESIS: the element's assignment operator.
	fn_00452b6f_elem& fn_00452de1( const fn_00452b6f_elem& other );
	fn_00452b6f_elem& operator=( const fn_00452b6f_elem& other )
	{
		return fn_00452de1( other );
	}

	char	pad04[0x1c];
};

namespace std
{
// MATCH-ONLY: names the out-of-line copy 0x00452d93 as this element's _Construct.
template<> inline void _Construct( fn_00452b6f_elem* _P, const fn_00452b6f_elem& _V )
{
	fn_00452d93( (fn_00487fc1_elem*)_P, *(const fn_00487fc1_elem*)&_V );
}
};

// Defined in unsorted/fn_0055A000.cpp (0x0055a39f).
template<>
std::vector< fn_00452b6f_elem >& std::vector< fn_00452b6f_elem >::operator=( const std::vector< fn_00452b6f_elem >& _X );

#endif
