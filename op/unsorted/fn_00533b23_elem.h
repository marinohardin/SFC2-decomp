// HYPOTHESIS: a 0xc-byte element of three words; its copy constructor is at 0x00533b23.

#ifndef fn_00533b23_elem_h
#define fn_00533b23_elem_h 1

struct fn_00533b23_elem
{
	fn_00533b23_elem(const fn_00533b23_elem&);

	int field_0;
	int field_4;
	int field_8;
};

#endif
