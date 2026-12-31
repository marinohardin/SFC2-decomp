//	fn_0058c9d1_elem.h: shared by unsorted/fn_0058B394.cpp and unsorted/fn_0058C000.cpp.
#ifndef fn_0058c9d1_elem_h
#define fn_0058c9d1_elem_h 1

// HYPOTHESIS: an element of 0x304 bytes with a virtual destructor and an out-of-line copy
// constructor (under the _Construct at 0x0058d097); its class and its owner are not recovered.
class fn_0058c9d1_elem
{
public:
	fn_0058c9d1_elem( const fn_0058c9d1_elem& other );
	virtual ~fn_0058c9d1_elem();

	char	pad04[0x300];
};

#endif	// fn_0058c9d1_elem_h
