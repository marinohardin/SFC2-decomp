// Unit:      unsorted/fn_00591000.cpp
// Functions: 0x0059156b to 0x0059165b, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915e2_owner
{
public:
	int fn_005915e2();

	char	pad00[0x4c];
	int	m_4c;
};

// FUNCTION: STARFLEETOP 0x005915e2
int fn_005915e2_owner::fn_005915e2()
{
	return m_4c;
}

// HYPOTHESIS: the owner is unknown; only the float at +0x54 is read.
class fn_005915e6_owner
{
public:
	float fn_005915e6();

	char	pad00[0x54];
	float	m_54;
};

// FUNCTION: STARFLEETOP 0x005915e6
float fn_005915e6_owner::fn_005915e6()
{
	return m_54;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915ea_owner
{
public:
	int body_005915ea();

	char	pad00[0x68];
	int	m_68;
};

inline int fn_005915ea_owner::body_005915ea()
{
	return m_68;
}

#include "unsorted/tObject_005915ea.h"

// FUNCTION: STARFLEETOP 0x005915ea
tAIData *tObject_005915ea::fn_005915ea()
{
	return (tAIData *)((fn_005915ea_owner *)this)->body_005915ea();
}

// FUNCTION: STARFLEETOP 0x005915ee
unsigned int tListBox_Base::vfunction45()
{
	return field_6C;
}

// FUNCTION: STARFLEETOP 0x005915f2
unsigned int tListBox_Base::vfunction46()
{
	return field_70;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915f6_owner
{
public:
	int fn_005915f6();

	char	pad00[0x74];
	int	m_74;
};

// FUNCTION: STARFLEETOP 0x005915f6
int fn_005915f6_owner::fn_005915f6()
{
	return m_74;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915fa_owner
{
public:
	int fn_005915fa();

	char	pad00[0x78];
	int	m_78;
};

// FUNCTION: STARFLEETOP 0x005915fa
int fn_005915fa_owner::fn_005915fa()
{
	return m_78;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915fe_owner
{
public:
	int * fn_005915fe();

	char	pad00[0x88];
	int	m_88;
};

// FUNCTION: STARFLEETOP 0x005915fe
int * fn_005915fe_owner::fn_005915fe()
{
	return &m_88;
}
