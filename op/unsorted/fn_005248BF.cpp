// Unit:      unsorted/fn_005248BF.cpp
// Functions: 0x005248bf to 0x00524c17, 8 in op/UNITS.tsv

// HYPOTHESIS: a wrapping range of shorts [m_low, m_high]
struct fn_005248f5_Range {
	short m_low;
	short m_high;
	bool fn_005248f5(short value);
};

// FUNCTION: STARFLEETOP 0x005248f5
bool fn_005248f5_Range::fn_005248f5(short value)
{
	short low = m_low;
	short high = m_high;
	if (low < high) {
		if (low <= value && value <= high)
			return true;
	} else {
		if (low <= value && value <= 0x2000)
			return true;
		if (value >= 0 && value <= high)
			return true;
	}
	return false;
}

// HYPOTHESIS: a list of ranges: pointer array at +0, byte count at +4
struct fn_00524986_RangeList {
	fn_005248f5_Range** m_ranges;
	unsigned char m_count;
	int fn_00524986(unsigned int value);
};

// FUNCTION: STARFLEETOP 0x00524986
int fn_00524986_RangeList::fn_00524986(unsigned int value)
{
	value &= 0x1fff;
	int result = -1;
	for (int i = 0; i < m_count; i++) {
		if (m_ranges[i]->fn_005248f5(value)) {
			result = i;
			break;
		}
	}
	return result;
}

// HYPOTHESIS: owner of a range list at +0xa8 and a converter helper
struct fn_00528ed7_Helper {
	unsigned int fn_00528ed7(int a, int b);
};

// HYPOTHESIS: global helper object at 0x0096eca8
extern fn_00528ed7_Helper g_0096eca8;

struct fn_005249c5_List : fn_00524986_RangeList {
	int fn_005249c5(int a, int b);
};

// FUNCTION: STARFLEETOP 0x005249c5
int fn_005249c5_List::fn_005249c5(int a, int b)
{
	return fn_00524986(g_0096eca8.fn_00528ed7(a, b));
}
