//	fn_005ccf51_value.h: a tree value whose destructor is 0x005ccf51.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ccf51_value_h
#define fn_005ccf51_value_h 1

// HYPOTHESIS: a 20-byte value whose destructor is 0x005ccf51, keyed by a 4-byte integer; its members
// are not recovered.
struct fn_005ccf51_value
{
	long first;
	char m04[0x10];
	~fn_005ccf51_value();
};

#endif
