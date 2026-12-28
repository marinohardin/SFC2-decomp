// Unit:      unsorted/fn_00736000.cpp
// Functions: 0x00736071 to 0x007366f6, 27 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

void fn_0073c18b();

// HYPOTHESIS: 0x0073b800 asks for a range of handlers at a nesting depth.
// The table entries are five integers wide. Only offsets 4 and 8 are compared.
// FUNCTION: STARFLEETOP 0x007360e6
const int* fn_007360e6(const int* info, int depth, int state, unsigned int* first, unsigned int* last)
{
	int i = info[3];
	const int* map = (const int*)info[4];
	int previous = i;
	int limit = i;
	while (depth >= 0)
	{
		if (i == -1)
			fn_0073c18b();
		--i;
		if ((map[5 * i + 1] < state && state <= map[5 * i + 2]) || i == -1)
		{
			limit = previous;
			previous = i;
			--depth;
		}
	}
	*first = ++i;
	*last = limit;
	if ((unsigned int)limit > (unsigned int)info[3] || (unsigned int)i > (unsigned int)limit)
		fn_0073c18b();
	return map + 5 * i;
}
