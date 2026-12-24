//	fn_0051cb7d_element.h: the element of the vectors whose range assign is 0x0051cb7d.
// Evidence:  size (original name and file unknown)

#ifndef fn_0051cb7d_element_h
#define fn_0051cb7d_element_h 1

// HYPOTHESIS: 0x1a0 bytes copied as plain dwords, from the vector's range erase (0x0051cf20); the
// members are not recovered. The last one is a float, which the sort at 0x0051d354 orders by,
// largest first.
struct fn_0051cb7d_element
{
	int field_00[0x67];
	float field_19c;

	bool operator<( const fn_0051cb7d_element& other ) const { return field_19c > other.field_19c; }
};

#endif	// fn_0051cb7d_element_h
