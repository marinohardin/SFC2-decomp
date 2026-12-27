//	fn_0072c5a0_elem.h: the element of the vector whose _Destroy is 0x0072d340.
// Evidence:  its own function (original class unknown)

#ifndef fn_0072c5a0_elem_h
#define fn_0072c5a0_elem_h 1

#include <vector>

// HYPOTHESIS: its type is not known; 0x0072d340 destroys through slot 0 and steps by 0x30 bytes.
class fn_0072c5a0_elem
{
public:
	virtual ~fn_0072c5a0_elem();

	char pad4[0x2c];
};

// Defined in unsorted/fn_0072D000.cpp.
template<> void std::vector< fn_0072c5a0_elem >::_Destroy( fn_0072c5a0_elem* _F, fn_0072c5a0_elem* _L );

#endif	// fn_0072c5a0_elem_h
