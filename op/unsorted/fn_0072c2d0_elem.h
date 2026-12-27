//	fn_0072c2d0_elem.h: the 4-byte element destroyed by 0x00722c10.
// Evidence:  calls (0x0072c420, 0x0072d170)

#ifndef fn_0072c2d0_elem_h
#define fn_0072c2d0_elem_h 1

// HYPOTHESIS: the element of the vector whose _Destroy is 0x0072c420: 4 bytes, of unknown type,
// with its destructor at 0x00722c10. The symbol table gives that _Destroy the name of 0x0072a7e0,
// whose elements have another destructor (0x00729470), so 0x0072c2d0 waits for its correction.
class fn_0072c2d0_elem
{
public:
	~fn_0072c2d0_elem();

	int f00;
};

#endif	// fn_0072c2d0_elem_h
