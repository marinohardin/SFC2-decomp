// Unit:      unsorted/fn_00561735.cpp
// Functions: 0x00561735 to 0x005618de, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the library's single-element vector insert for a 16-byte element; the classes and
// the element are not known. 0x0042b50c is the counted insert.
struct fn_005618de_elem
{
	char	f_00[0x10];
};

class fn_005618de_vector
{
public:
	fn_005618de_elem *fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue );
	void fn_0042b50c( fn_005618de_elem *aWhere, unsigned int aCount, const fn_005618de_elem &aValue );
	fn_005618de_elem *begin() { return f_04; }

	char				f_00[4];
	fn_005618de_elem	*f_04;
};

// FUNCTION: STARFLEETOP 0x005618de
fn_005618de_elem *fn_005618de_vector::fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue )
{
	unsigned int offset = aWhere - begin();
	fn_0042b50c( aWhere, 1, aValue );
	return begin() + offset;
}
