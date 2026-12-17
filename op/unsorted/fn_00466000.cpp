// Unit:      unsorted/fn_00466000.cpp
// Functions: 0x00466393 to 0x004663aa, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

namespace tState_Namespace_GameBrowser { class tState_GameBrowser; }

extern tState_Namespace_GameBrowser::tState_GameBrowser g_0090d600;

// HYPOTHESIS: the owner is unknown; the function answers the address of the tState_GameBrowser global.
// FUNCTION: STARFLEETOP 0x00466393
tState_Namespace_GameBrowser::tState_GameBrowser *fn_00466393()
{
	return &g_0090d600;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00466399_owner
{
public:
	int fn_00466399(int a1);
	int fn_004663aa(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00466399
int fn_00466399_owner::fn_00466399(int a1)
{
	return fn_004663aa(m_8, 1, a1);
}
