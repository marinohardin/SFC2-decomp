// Unit:      unsorted/fn_00514F8B.cpp
// Functions: 0x00514f8b to 0x00514fc8, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; the shape is the only evidence. 0x00514f8b copies a 0x24-byte
// record (eight words and a byte) from its argument and returns the destination.
class fn_00514f8b_owner
{
public:
	fn_00514f8b_owner *fn_00514f8b(const fn_00514f8b_owner *source);

	int m_0[8];
	char m_20;
};

// FUNCTION: STARFLEETOP 0x00514f8b
fn_00514f8b_owner *fn_00514f8b_owner::fn_00514f8b(const fn_00514f8b_owner *source)
{
	m_0[0] = source->m_0[0];
	m_0[1] = source->m_0[1];
	m_0[2] = source->m_0[2];
	m_0[3] = source->m_0[3];
	m_0[4] = source->m_0[4];
	m_0[5] = source->m_0[5];
	m_0[6] = source->m_0[6];
	m_0[7] = source->m_0[7];
	m_20 = source->m_20;
	return this;
}

// HYPOTHESIS: the owner is unknown; the shape is the only evidence. The word arrays at +0x48,
// +0x4c and +0x50 are indexed by the argument.
class fn_00514fc8_owner
{
public:
	float fn_00514fc8(int index);

	char pad00[0x48];
	int m_48[7];
};

// FUNCTION: STARFLEETOP 0x00514fc8
float fn_00514fc8_owner::fn_00514fc8(int index)
{
	float value = (float)m_48[index + 1];
	if (value > 0.0)
	{
		float below = (index ? (double)m_48[index] : (double)m_48[6]) * 0.25;
		float above = (index < 5 ? (double)m_48[index + 2] : (double)m_48[1]) * 0.25;
		float limit = value * 0.25;
		if (below > limit)
			below = limit;
		if (above > limit)
			above = limit;
		value = value + above + below;
	}
	return value;
}
