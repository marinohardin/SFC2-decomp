//	unsorted/fn_005bc2cd_elem.h
//
//	The element of the vectors of 0x005bc2a0 and 0x005bc2cd.

#if !defined( fn_005bc2cd_elem_h )
#define fn_005bc2cd_elem_h

// HYPOTHESIS: a 44-byte element with a virtual destructor in vtable slot 0;
// 0x005b676a is its assignment operator.
struct fn_005bc2cd_elem
{
	virtual ~fn_005bc2cd_elem();
	fn_005bc2cd_elem &FUN_005b676a(const fn_005bc2cd_elem &_X);

	char m04[0x28];
};

#endif
