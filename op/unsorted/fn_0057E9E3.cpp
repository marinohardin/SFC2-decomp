// Unit:      unsorted/fn_0057E9E3.cpp
// Functions: 0x0057e9e3 to 0x0057e9e3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: an indexed accessor over 16-byte elements that start at the pointer at +0x04.
struct fn_0057e9e3_elem
{
	char	m00[0x10];
};

class fn_0057e9e3_owner
{
public:
	fn_0057e9e3_elem *fn_0057e9e3( unsigned int index );

	char	pad00[4];
	fn_0057e9e3_elem	*m_04;
};

// FUNCTION: STARFLEETOP 0x0057e9e3
fn_0057e9e3_elem *fn_0057e9e3_owner::fn_0057e9e3( unsigned int index )
{
	return m_04 + index;
}
