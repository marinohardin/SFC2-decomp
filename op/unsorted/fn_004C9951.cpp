// Unit:      unsorted/fn_004C9951.cpp
// Functions: 0x004c9951 to 0x004c9a43, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c9951_owner
{
public:
	int fn_004c9951(int a1);
	int fn_004c9962(int, const char *);
};

// FUNCTION: STARFLEETOP 0x004c9951
int fn_004c9951_owner::fn_004c9951(int a1)
{
	return fn_004c9962(a1, "A3_WEAPONARC");
}
