// Unit:      unsorted/fn_006D4000.cpp
// Functions: 0x006d4050 to 0x006d4ee0, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the _Min of a tree, as 0x00672510: a node starts with its left pointer and has its
// nil flag at +0x15; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x006d4050
char **fn_006d4050(char **node)
{
	while (!(*node)[0x15])
		node = (char **)*node;
	return node;
}
