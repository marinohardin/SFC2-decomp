#ifndef fn_00524986_RangeList_h
#define fn_00524986_RangeList_h 1

struct fn_005248f5_Range;

// HYPOTHESIS: a list of ranges: pointer array at +0, byte count at +4
struct fn_00524986_RangeList {
	fn_005248f5_Range** m_ranges;
	unsigned char m_count;
	int fn_00524986(unsigned int value);
};

#endif	// fn_00524986_RangeList_h
