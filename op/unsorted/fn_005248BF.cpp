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
