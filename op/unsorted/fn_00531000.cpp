// Unit:      unsorted/fn_00531000.cpp
// Functions: 0x00531003 to 0x005318a8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"

extern char g_00c2f2e4;

// HYPOTHESIS: an owner with a string at +8; the class is unknown.
class fn_0053106a_owner
{
public:
	void fn_0053106a(const tString &s);

	char	pad00[0x8];
	tString	m_8;
};

// HYPOTHESIS: an interface known only by the two slots called here.
class fn_00531079_target
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
};

// HYPOTHESIS: an owner whose first member points at that interface; the class is unknown.
class fn_00531079_owner
{
public:
	void fn_00531079();
	void fn_00531088();

	fn_00531079_target*	m_0;
};

// FUNCTION: STARFLEETOP 0x00531003
int fn_00531003(int a1)
{
	switch (a1)
	{
		case 0:
			return 0;
		case 2:
			return 2;
		case 3:
			return 3;
		default:
			return 1;
	}
}

// FUNCTION: STARFLEETOP 0x0053106a
void fn_0053106a_owner::fn_0053106a(const tString &s)
{
	m_8 = s;
}

// FUNCTION: STARFLEETOP 0x00531079
void fn_00531079_owner::fn_00531079()
{
	m_0->v3();
	g_00c2f2e4 = 1;
}

// FUNCTION: STARFLEETOP 0x00531088
void fn_00531079_owner::fn_00531088()
{
	m_0->v4();
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005315bd_owner
{
public:
	int fn_005315bd(int a1);
	int fn_00531622(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005315bd
int fn_005315bd_owner::fn_005315bd(int a1)
{
	return fn_00531622(m_8, 1, a1);
}
