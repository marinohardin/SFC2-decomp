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

#include "Source/entity/entity_physical.h"

// The models of the fleets' ships, which 0x0052e6a0 loads.
extern tObject_00413a8d_arg *g_00c2f32c;
extern tObject_00413a8d_arg *g_00c2f330;
extern tObject_00413a8d_arg *g_00c2f334;
extern tObject_00413a8d_arg *g_00c2f338;
extern tObject_00413a8d_arg *g_00c2f33c;
extern tObject_00413a8d_arg *g_00c2f340;
extern tObject_00413a8d_arg *g_00c2f344;
extern tObject_00413a8d_arg *g_00c2f348;
extern tObject_00413a8d_arg *g_00c2f34c;
extern tObject_00413a8d_arg *g_00c2f350;
extern tObject_00413a8d_arg *g_00c2f354;
extern tObject_00413a8d_arg *g_00c2f358;
extern tObject_00413a8d_arg *g_00c2f35c;
extern tObject_00413a8d_arg *g_00c2f360;
extern tObject_00413a8d_arg *g_00c2f364;
extern tObject_00413a8d_arg *g_00c2f368;
extern tObject_00413a8d_arg *g_00c2f36c;
extern tObject_00413a8d_arg *g_00c2f370;
extern tObject_00413a8d_arg *g_00c2f374;
extern tObject_00413a8d_arg *g_00c2f378;
extern tObject_00413a8d_arg *g_00c2f37c;
extern tObject_00413a8d_arg *g_00c2f380;
extern tObject_00413a8d_arg *g_00c2f384;
extern tObject_00413a8d_arg *g_00c2f388;
extern tObject_00413a8d_arg *g_00c2f38c;
extern tObject_00413a8d_arg *g_00c2f390;
extern tObject_00413a8d_arg *g_00c2f394;
extern tObject_00413a8d_arg *g_00c2f398;
extern tObject_00413a8d_arg *g_00c2f39c;
extern tObject_00413a8d_arg *g_00c2f3a0;
extern tObject_00413a8d_arg *g_00c2f3a4;

// FUNCTION: STARFLEETOP 0x00531350
void fn_00531350()
{
	if (g_00c2f32c)
		g_00c2f32c = g_00c2f32c->vfunction1();
	if (g_00c2f330)
		g_00c2f330 = g_00c2f330->vfunction1();
	if (g_00c2f334)
		g_00c2f334 = g_00c2f334->vfunction1();
	if (g_00c2f338)
		g_00c2f338 = g_00c2f338->vfunction1();
	if (g_00c2f33c)
		g_00c2f33c = g_00c2f33c->vfunction1();
	if (g_00c2f340)
		g_00c2f340 = g_00c2f340->vfunction1();
	if (g_00c2f344)
		g_00c2f344 = g_00c2f344->vfunction1();
	if (g_00c2f348)
		g_00c2f348 = g_00c2f348->vfunction1();
	if (g_00c2f34c)
		g_00c2f34c = g_00c2f34c->vfunction1();
	if (g_00c2f354)
		g_00c2f354 = g_00c2f354->vfunction1();
	if (g_00c2f350)
		g_00c2f350 = g_00c2f350->vfunction1();
	if (g_00c2f358)
		g_00c2f358 = g_00c2f358->vfunction1();
	if (g_00c2f35c)
		g_00c2f35c = g_00c2f35c->vfunction1();
	if (g_00c2f360)
		g_00c2f360 = g_00c2f360->vfunction1();
	if (g_00c2f364)
		g_00c2f364 = g_00c2f364->vfunction1();
	if (g_00c2f368)
		g_00c2f368 = g_00c2f368->vfunction1();
	if (g_00c2f36c)
		g_00c2f36c = g_00c2f36c->vfunction1();
	if (g_00c2f370)
		g_00c2f370 = g_00c2f370->vfunction1();
	if (g_00c2f374)
		g_00c2f374 = g_00c2f374->vfunction1();
	if (g_00c2f378)
		g_00c2f378 = g_00c2f378->vfunction1();
	if (g_00c2f37c)
		g_00c2f37c = g_00c2f37c->vfunction1();
	if (g_00c2f380)
		g_00c2f380 = g_00c2f380->vfunction1();
	if (g_00c2f384)
		g_00c2f384 = g_00c2f384->vfunction1();
	if (g_00c2f388)
		g_00c2f388 = g_00c2f388->vfunction1();
	if (g_00c2f38c)
		g_00c2f38c = g_00c2f38c->vfunction1();
	if (g_00c2f390)
		g_00c2f390 = g_00c2f390->vfunction1();
	if (g_00c2f394)
		g_00c2f394 = g_00c2f394->vfunction1();
	if (g_00c2f398)
		g_00c2f398 = g_00c2f398->vfunction1();
	if (g_00c2f39c)
		g_00c2f39c = g_00c2f39c->vfunction1();
	if (g_00c2f3a0)
		g_00c2f3a0 = g_00c2f3a0->vfunction1();
	if (g_00c2f3a4)
		g_00c2f3a4 = g_00c2f3a4->vfunction1();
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

#include <vector>
#include "unsorted/fn_0052db22_owner.h"

// HYPOTHESIS: the library's _Construct; the element's members are those of its copy
// constructor (0x005318a8), their types guessed from the widths.
struct fn_005318a8_elem
{
	fn_005318a8_elem(const fn_005318a8_elem&);
	// MATCH-ONLY: the assignment is the out-of-line 0x0052e176, named as fn_0052D000.cpp names it.
	fn_005318a8_elem& operator=(const fn_005318a8_elem& o)
	{
		((fn_0052db22_elem*)this)->fn_0052e176((const fn_0052db22_elem&)o);
		return *this;
	}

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

void fn_0053187b(fn_005318a8_elem* _P, const fn_005318a8_elem& _V);

// MATCH-ONLY: the library's _Construct and _Destroy for this element, sent to the names the tree
// gives their out-of-line copies (0x0053187b and the destructor 0x0052e1cd).
namespace std
{
template<> inline void _Construct( fn_005318a8_elem* _P, const fn_005318a8_elem& _V )
{
	fn_0053187b( _P, _V );
}

template<> inline void _Destroy( fn_005318a8_elem* _P )
{
	((fn_0052db22_elem*)_P)->fn_0052e1cd();
}
};

// The library's vector::insert( iterator, size_type, const T& ) for the 0x30-byte element; the
// push_back at 0x005315bd calls it.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00531622
template<> void std::vector< fn_005318a8_elem >::insert( iterator _P, size_type _M, const fn_005318a8_elem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_00531622_use( std::vector< fn_005318a8_elem >* v, const fn_005318a8_elem& value )
{
	void (std::vector< fn_005318a8_elem >::*insert)( fn_005318a8_elem*, unsigned int, const fn_005318a8_elem& ) = &std::vector< fn_005318a8_elem >::insert;
	(v->*insert)( v->begin(), 1, value );
}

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
