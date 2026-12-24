// Unit:      unsorted/fn_00531000.cpp
// Functions: 0x00531003 to 0x005318a8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include <new>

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
	virtual void v5(int, int, int, int);
	virtual void v6(int);
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12(int, int);
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18(int);
	virtual void v19(int);
};

// HYPOTHESIS: an owner whose first member points at that interface; the class is unknown.
class fn_00531079_owner
{
public:
	void fn_00531079();
	void fn_00531088();
	void fn_0053108f(int a1, int a2, int a3, int a4);
	void fn_005310a9(int a1);
	void fn_00531322(int a1, int a2);
	void fn_00531334(int a1);
	void fn_00531342(int a1);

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

// FUNCTION: STARFLEETOP 0x0053108f
void fn_00531079_owner::fn_0053108f(int a1, int a2, int a3, int a4)
{
	m_0->v5(a1, a2, a3, a4);
}

// FUNCTION: STARFLEETOP 0x005310a9
void fn_00531079_owner::fn_005310a9(int a1)
{
	m_0->v6(a1);
}

// HYPOTHESIS: the callee's class is unknown; only its one pointer argument is seen.
class fn_00529e49_owner
{
public:
	void fn_00529e49(void *p);
};

// HYPOTHESIS: a flag at +0x58 guards the member at +0x5c; the class is unknown.
class fn_00531306_owner
{
public:
	bool fn_00531306(fn_00529e49_owner *a1);

	char	pad00[0x58];
	bool	m_58;
	char	pad59[0x3];
	char	m_5c[1];
};

// FUNCTION: STARFLEETOP 0x00531306
bool fn_00531306_owner::fn_00531306(fn_00529e49_owner *a1)
{
	if (!m_58)
		return false;
	a1->fn_00529e49(m_5c);
	return true;
}

// FUNCTION: STARFLEETOP 0x00531322
void fn_00531079_owner::fn_00531322(int a1, int a2)
{
	m_0->v12(a1, a2);
}

// FUNCTION: STARFLEETOP 0x00531334
void fn_00531079_owner::fn_00531334(int a1)
{
	m_0->v18(a1);
}

// FUNCTION: STARFLEETOP 0x00531342
void fn_00531079_owner::fn_00531342(int a1)
{
	m_0->v19(a1);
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

// HYPOTHESIS: the library's _Construct; only the element's copy constructor is known.
struct fn_005318a8_elem
{
	fn_005318a8_elem(const fn_005318a8_elem&);
};

// FUNCTION: STARFLEETOP 0x0053187b
void fn_0053187b(fn_005318a8_elem* _P, const fn_005318a8_elem& _V)
{
	new ((void*)_P) fn_005318a8_elem(_V);
}
