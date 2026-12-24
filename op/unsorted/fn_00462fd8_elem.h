//	fn_00462fd8_elem.h: the element of the vector copied at 0x00462fd8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00462fd8_elem_h
#define fn_00462fd8_elem_h 1

#include <xmemory>

// HYPOTHESIS: an element of 0x28 bytes with an out-of-line copy constructor (the _Construct at
// 0x00463354); its class and its owner are not recovered.
class fn_00462fd8_elem
{
public:
	fn_00462fd8_elem( const fn_00462fd8_elem& other );

	char	pad00[0x28];
};

// Defined in unsorted/fn_00463000.cpp (0x00463354).
namespace std
{
template<> void _Construct( fn_00462fd8_elem* _P, const fn_00462fd8_elem& _V );
}

#endif
