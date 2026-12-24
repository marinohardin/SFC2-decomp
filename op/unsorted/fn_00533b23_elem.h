// HYPOTHESIS: a 0xc-byte element of three words; its copy constructor is at 0x00533b23.

#ifndef fn_00533b23_elem_h
#define fn_00533b23_elem_h 1

struct fn_00533b23_elem
{
	fn_00533b23_elem(const fn_00533b23_elem&);
	// HYPOTHESIS: the assignment 0x0052ab05 copies with; it takes the source by value.
	void fn_00533b3c(fn_00533b23_elem other);

	int field_0;
	int field_4;
	int field_8;
};

#endif
