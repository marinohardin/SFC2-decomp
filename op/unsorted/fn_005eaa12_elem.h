#ifndef FN_005EAA12_ELEM_H
#define FN_005EAA12_ELEM_H

// HYPOTHESIS: an element whose copy constructor (0x005e4cd5) is out of line; its type is not
// identified. The vector copy at 0x005e9013 steps by 0x64 bytes, which gives its size.
class fn_005eaa12_elem {
public:
	fn_005eaa12_elem( const fn_005eaa12_elem& other );

	char m_00[0x64];
};

#endif
