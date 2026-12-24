// Unit:      unsorted/fn_006DF000.cpp
// Functions: 0x006df122 to 0x006dff00, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a library vector of 0x14-byte elements; the element is not known.
class fn_006dfc10_elem
{
public:
	char	pad00[0x14];
};

class fn_006dfc10_vector
{
public:
	int fn_006dfc10();

	char				m_allocator;
	fn_006dfc10_elem*	m_first;
	fn_006dfc10_elem*	m_last;
	fn_006dfc10_elem*	m_end;
};

// HYPOTHESIS: the vector's capacity() (end - first) in the ternary form.
// FUNCTION: STARFLEETOP 0x006dfc10
int fn_006dfc10_vector::fn_006dfc10()
{
	return (m_first == 0 ? 0 : m_end - m_first);
}
