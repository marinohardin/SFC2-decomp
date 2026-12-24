//	fn_005248f5_Range.h: a range of angles, tested by 0x005248f5.
// Evidence:  0x005248f5 and 0x0051c81f (original name and file unknown)

#ifndef fn_005248f5_Range_h
#define fn_005248f5_Range_h 1

// HYPOTHESIS: a wrapping range of shorts [m_low, m_high]
struct fn_005248f5_Range {
	short m_low;
	short m_high;
	bool fn_005248f5(short value);
};

#endif	// fn_005248f5_Range_h
