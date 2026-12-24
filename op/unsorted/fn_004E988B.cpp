// Unit:      unsorted/fn_004E988B.cpp
// Functions: 0x004e988b to 0x004e98c0, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tWeaponMgr__tWeaponCreator.h"

// HYPOTHESIS: as fn_004e727d: globals 8 bytes apart whose addresses are added up, as if only to
// keep the linker from dropping them. The one at 0x0092f0f0 is a tPlasmaR_Creator.
extern char g_0092f0c0[];
extern char g_0092f0c8[];
extern char g_0092f0d0[];
extern char g_0092f0d8[];
extern char g_0092f0e0[];
extern char g_0092f0e8[];
extern tPlasmaR_Creator g_0092f0f0;

// FUNCTION: STARFLEETOP 0x004e988b
int fn_004e988b()
{
	return (int)g_0092f0c0 + (int)g_0092f0c8 + (int)g_0092f0d0 + (int)g_0092f0d8
		+ (int)g_0092f0e0 + (int)g_0092f0e8 + (int)&g_0092f0f0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004e98af_owner
{
public:
	int fn_004e98af(int a1);
	int fn_004e98c0(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x004e98af
int fn_004e98af_owner::fn_004e98af(int a1)
{
	return fn_004e98c0(m_8, 1, a1);
}
