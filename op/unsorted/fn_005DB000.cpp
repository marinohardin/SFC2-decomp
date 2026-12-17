// Unit:      unsorted/fn_005DB000.cpp
// Functions: 0x005db0a9 to 0x005dbfc3, 23 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005dbd01_owner
{
public:
	int fn_005dbd01(int a1);
	int fn_005dbd12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005dbd01
int fn_005dbd01_owner::fn_005dbd01(int a1)
{
	return fn_005dbd12(m_8, 1, a1);
}
