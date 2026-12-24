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

#include "unsorted/C_0052a2b5.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_0052cd0f_owner.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tObject_0096ed60.h"

C_0060e11e *fn_0060e11e();

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_0052C000.cpp does.
template<> inline tAccessPointer<fn_0042a480_object, tSingleAccessWrapper<fn_0042a480_object> >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>(this)->Done();
}

// HYPOTHESIS: the briefing: a text of the player's team record, chosen by a number the player's
// object gives. In a text that starts with '>', a1 picks the part before the '<', otherwise the one
// after it. The code tests only the low byte of a1, so it is likely a bool; its caller 0x0052cd0f
// passes an int. The record's strings at +0x64 are known only from this use.
// MATCH-ONLY: the casts name the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x005310b7
int fn_0052cd0f_elem::fn_005310b7(int a1)
{
	tString text("There is no briefing.");
	C_0060e11e *script = fn_0060e11e();

	if (script)
	{
		C_0052a2b5 *record;
		int team;
		switch (script->m_44)
		{
		case 0:
		case 1:
			team = ((fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2()).FUN_0042ada1();
			record = script->fn_0052a2b5(team);
			text = ((std::string *)record->m_64)[
				((fn_0042a480_object &)*(tAccessPointer<int, int> &)gObject_0092deb4->fn_004d16b2()).FUN_0042aa2b()];
			break;
		default:
			record = script->fn_0052a2b5(0);
			text = ((std::string *)record->m_64)[gObject_0092deb4->vfunction39()];
			break;
		}
		if (text.mStrLen() > 1 && text[0] == '>')
		{
			int end = text.find("<", 0);
			if (end > 1)
			{
				tString part;
				if ((char)a1)
				{
					part = text.substr(1, end - 1);
				}
				else
				{
					end++;
					part = text.substr(end, text.mStrLen() - end);
				}
				text = part;
			}
		}
	}
	return (int)m_198->fn_0052ce67(&text);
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
