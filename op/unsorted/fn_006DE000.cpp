// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006dbcb0_Value.h"
#include "unsorted/fn_006de330_type.h"
#include "unsorted/fn_006de350_type.h"

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006de910_owner.h"
















// HYPOTHESIS: the tree's value as a pair of a key and a counted pointer.
struct fn_006de0c0_ref
{
	fn_006de0c0_ref(const fn_006de0c0_ref& other)
	{
		mPtr = other.mPtr ? other.mPtr->fn_addref() : 0;
	}

	fn_006deaf0_object* mPtr;
};

struct fn_006de0c0_pair
{
	unsigned long first;
	fn_006de0c0_ref second;
};

// HYPOTHESIS: the library's _Construct(pointer, value).
// FUNCTION: STARFLEETOP 0x006de0c0
void fn_006de0c0(fn_006d3290_tree::value_type *_P, const fn_006d3290_tree::value_type& _V)
{
	new ((void*)_P) fn_006de0c0_pair((const fn_006de0c0_pair&)_V);
}

// HYPOTHESIS: a deleting destructor written out, as its callers name it.
// FUNCTION: STARFLEETOP 0x006de330
void* fn_006de330_type::fn_006de330(unsigned int flags)
{
	((fn_006dbcb0_Value*)this)->fn_006dbcb0();
	if (flags & 1)
		operator delete(this);
	return this;
}

// HYPOTHESIS: a deleting destructor written out, as its callers name it.
// FUNCTION: STARFLEETOP 0x006de350
void* fn_006de350_type::fn_006de350(unsigned int flags)
{
	((fn_006d6200_Value*)this)->fn_006d6200();
	if (flags & 1)
		operator delete(this);
	return this;
}

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}

// HYPOTHESIS: same class as 0x006de910, which writes these two members. In these three the
// original jumps to 0x006e0920 for its second call; this build calls it and returns.
// FUNCTION: STARFLEETOP 0x006de940
unsigned int fn_006de910_owner::fn_006de940()
{
	unsigned int limit = m_90;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de970
unsigned int fn_006de910_owner::fn_006de970()
{
	unsigned int limit = m_94;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// HYPOTHESIS: same class as 0x006de910, which writes the member read here
// FUNCTION: STARFLEETOP 0x006de9a0
unsigned int fn_006de910_owner::fn_006de9a0()
{
	unsigned int limit = m_98;
	if (m_2c != 1 && ((fn_006e0520_owner*)this)->fn_006e0920() < limit)
		return ((fn_006e0520_owner*)this)->fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de9d0
void fn_006de910_owner::fn_006de9d0(fn_006de910_owner* other)
{
	fn_006de910(other->m_90, other->m_94, other->m_98);
}

// FUNCTION: STARFLEETOP 0x006dea00
void fn_006de910_owner::fn_006dea00()
{
	m_8c = 4;
	m_88 = 0;
	m_90 = 20000;
	m_94 = 20000;
	m_98 = 20000;
	m_cc = 0x186a4;
	m_c8 = false;
}

// FUNCTION: STARFLEETOP 0x006deaf0
void fn_006de910_owner::fn_006deaf0(fn_006deaf0_object* object)
{
	m_d0 = object;
}

// HYPOTHESIS: not exact in one place only: the original pushes a1 before it copies this to edi;
// VC6 here copies first. A cast, a local pointer to the base and an inline wrapper give the same.
// FUNCTION: STARFLEETOP 0x006deb50
void fn_006de910_owner::fn_006deb50(int a1)
{
	((fn_006e0520_owner*)this)->fn_006e0530(a1);
	if (m_88 == 1)
		m_84->fn_006d5300(m_b4, m_ac.mPtr);
	m_ac = 0;
}

// The class is in this header; empty lines keep the line numbers.
#include "unsorted/fn_006deec0_owner.h"
















// FUNCTION: STARFLEETOP 0x006deec0
void fn_006deec0_owner::fn_006deec0(int a1, int a2)
{
	fn_006d0110_owner* target = m_80;
	target->fn_006d0110(fn_006e13f0(a1, 1), a2);
}
