// Unit:      unsorted/fn_0052C000.cpp
// Functions: 0x0052c03b to 0x0052cf9c, 35 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tObject_0096ed60.h"

// HYPOTHESIS: tObject_0096ed60.h places none of the object's members, so these accessors read
// them by offset: a count at +0x324, entries of 0x28 bytes from +0x194, and the ints at +0x188,
// +0x18c and +0x190.

// HYPOTHESIS: per team, two flag bytes from +0xbd and +0xd1 and the race as an int from +0xe8.
// FUNCTION: STARFLEETOP 0x0052c64e
void tObject_0096ed60::fn_0052c64e(int32 aTeam, int32 aRace)
{
	*((char *)this + aTeam + 0xbd) = 1;
	*((char *)this + aTeam + 0xd1) = 0;
	*(int32 *)((char *)this + 0xe8 + aTeam * 4) = aRace;
}

// HYPOTHESIS: a dword at 0x0090b670 compared with 2; a guard on the object at +0x48, and the
// record pointer is at +0x54.
extern int32 gValue_0090b670;

// FUNCTION: STARFLEETOP 0x0052ccf9
C_0052ccf9 *tObject_0096ed60::fn_0052ccf9()
{
	if (gValue_0090b670 != 2 && *(int32 *)((char *)this + 0x48))
	{
		return *(C_0052ccf9 **)((char *)this + 0x54);
	}
	return 0;
}

// HYPOTHESIS: the object at +0x48; the symbol table gives no class for its members 0x005310b7
// and 0x00531306. fn_0052D000.cpp holds a stand-in for the same object (fn_00531322_elem); both
// belong in one shared declaration in tObject_0096ed60.h.
class fn_0052cd0f_elem
{
public:
	int fn_005310b7(int);
	bool fn_00531306(int);
};

// HYPOTHESIS: the owner reads the same guards as 0x0052ccf9; the symbol table gives these two
// no class.
class fn_0052cd0f_owner
{
public:
	int fn_0052cd0f(int a1);
	bool fn_0052ce47(int a1);

	char	pad00[0x48];
	fn_0052cd0f_elem *	m_48;
};

// FUNCTION: STARFLEETOP 0x0052cd0f
int fn_0052cd0f_owner::fn_0052cd0f(int a1)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_005310b7(a1);
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0052ce1a
int tObject_0096ed60::fn_0052ce1a()
{
	return *(int *)((char *)this + 0x324);
}

// FUNCTION: STARFLEETOP 0x0052ce21
int tObject_0096ed60::fn_0052ce21(int index)
{
	return (int)((char *)this + 0x194 + index * 0x28);
}

// FUNCTION: STARFLEETOP 0x0052ce32
int tObject_0096ed60::fn_0052ce32()
{
	return *(int *)((char *)this + 0x188);
}

// FUNCTION: STARFLEETOP 0x0052ce39
int tObject_0096ed60::fn_0052ce39()
{
	return *(int *)((char *)this + 0x18c);
}

// FUNCTION: STARFLEETOP 0x0052ce40
int tObject_0096ed60::fn_0052ce40()
{
	return *(int *)((char *)this + 0x190);
}

// FUNCTION: STARFLEETOP 0x0052ce47
bool fn_0052cd0f_owner::fn_0052ce47(int a1)
{
	if (gValue_0090b670 != 2 && m_48) {
		return m_48->fn_00531306(a1);
	}
	return false;
}
