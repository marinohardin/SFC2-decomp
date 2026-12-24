// Unit:      unsorted/fn_00531000.cpp
// Functions: 0x00531003 to 0x005318a8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"
#include <new>
#include <string>
#include "unsorted/fn_0090be9c_type.h"

extern char g_00c2f2e4;

// HYPOTHESIS: an owner with a string at +8; the class is unknown.
class fn_0053106a_owner
{
public:
	void fn_0053106a(const tString &s);

	char	pad00[0x8];
	tString	m_8;
};

#include "unsorted/fn_00531079_owner.h"
// The declarations that stood here are in that header; the blank lines keep the line numbers.







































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

// HYPOTHESIS: a random number from a1 to a2, from the count and total of the object at
// 0x0090be9c; no caller shows whether it is a member that ignores this.
// FUNCTION: STARFLEETOP 0x00531022
int __stdcall fn_00531022(int a1, int a2)
{
	fn_0090be9c_type* p = g_0090be9c;
	return (int)((double)p->vfunction7() * (a2 - a1 + 1) / p->field_20) + a1;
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

#include "unsorted/fn_00529e49_owner.h"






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

// The library's basic_string::find_last_of.
// FUNCTION: STARFLEETOP 0x005315ce
std::string::size_type std::string::find_last_of(const char* _S, size_type _P, size_type _N) const
{
	if (0 < _N && 0 < _Len)
		for (const char* _U = _Ptr + (_P < _Len ? _P : _Len - 1); ; --_U)
			if (std::char_traits<char>::find(_S, _N, *_U) != 0)
				return (_U - _Ptr);
			else if (_U == _Ptr)
				break;
	return (npos);
}

// MATCH-ONLY: never called; the original's callers of 0x005315ce are not written yet, and this
// makes VC6 emit it out of line here.
#pragma inline_depth(0)
void fn_005315ce_use(const std::string& s)
{
	s.find_last_of("", 0, 0);
}
#pragma inline_depth()

// HYPOTHESIS: the library's _Construct; the element's members are those of its copy
// constructor (0x005318a8), their types guessed from the widths.
struct fn_005318a8_elem
{
	fn_005318a8_elem(const fn_005318a8_elem&);

	int		m_0;
	int		m_4;
	int		m_8;
	int		m_c;
	int		m_10;
	std::string	m_14;
	int		m_24;
	int		m_28;
	bool		m_2c;
	bool		m_2d;
};

// FUNCTION: STARFLEETOP 0x0053187b
void fn_0053187b(fn_005318a8_elem* _P, const fn_005318a8_elem& _V)
{
	new ((void*)_P) fn_005318a8_elem(_V);
}

// FUNCTION: STARFLEETOP 0x005318a8
fn_005318a8_elem::fn_005318a8_elem(const fn_005318a8_elem& o)
	: m_0(o.m_0), m_4(o.m_4), m_8(o.m_8), m_c(o.m_c), m_10(o.m_10), m_14(o.m_14),
	  m_24(o.m_24), m_28(o.m_28), m_2c(o.m_2c), m_2d(o.m_2d)
{
}
