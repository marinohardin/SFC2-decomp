// Unit:      unsorted/fn_0046995A.cpp
// Functions: 0x0046995a to 0x00469c84, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTigerQ3Glue.h"
#include <list>
#include "unsorted/fn_0090db88_owner.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/fn_0045849e_Object.h"
#include "unsorted/fn_0045d3ad_Object.h"
#include "unsorted/fn_0090bed8_type.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tNetControl.h"
#include "Tiger/tstring.h"
#include <string.h>
#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/fn_00469c0a_owner.h"
#include "unsorted/g_0090db38_Owner.h"

// HYPOTHESIS: a global tMatrix at 0x0090dfc0; its name is not known.
// FUNCTION: STARFLEETOP 0x00469937
// FUNCTION: STARFLEETOP 0x00469948
tMatrix g_0090dfc0;

// HYPOTHESIS: the low byte of the count of nested pauses; the callers test it as a flag.
// FUNCTION: STARFLEETOP 0x0046995a
bool fn_0090db88_owner::fn_0046995a()
{
	return *(bool *)&m_20;
}

// FUNCTION: STARFLEETOP 0x0046995e
void fn_0090db88_owner::fn_0046995e()
{
	if (!gObject_0092deb4->vfunction57())
		m_1c = 1;
}

void fn_006728c0();
void fn_006728d0();

// HYPOTHESIS: the original tests the argument as a byte; its claimed callers pass an int.
// FUNCTION: STARFLEETOP 0x00469979
void fn_0090db88_owner::fn_00469979(int param_1)
{
	if ((char)param_1)
	{
		if (m_20 == 0)
		{
			if (g_0090b670.m00 == 2)
				((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d3ad();
			else
			{
				g_00c7c120.mPause(1);
				fn_006728c0();
				gNetControl.fn_00434289();
			}
		}
		m_20++;
	}
	else
	{
		m_20--;
		if (m_20 == 0)
		{
			if (g_0090b670.m00 == 2)
				((fn_0045d3ad_Object *)&g_0090bed8)->fn_0045d3d9();
			else
			{
				fn_006728d0();
				g_00c7c120.mPause(0);
				gNetControl.fn_004342ad();
			}
		}
		else if (m_20 < 0)
			m_20 = 0;
	}
}

#include "unsorted/fn_00469c0a_owner.h"

// HYPOTHESIS: the message queue at 0x0090dbb0; its constructor follows.
// FUNCTION: STARFLEETOP 0x00469a09
fn_00469c0a_owner g_fn_00469c0a_owner;

// HYPOTHESIS: the constructor of the message queue; only its 32 messages are constructed, by
// their inline constructor.
// FUNCTION: STARFLEETOP 0x00469a13
fn_00469c0a_owner::fn_00469c0a_owner()
	: m_queue()
{
}

// HYPOTHESIS: the object at 0x0090db88; its constructor follows.
// FUNCTION: STARFLEETOP 0x00469a3a
fn_0090db88_owner g_0090db88;

// FUNCTION: STARFLEETOP 0x00469a44
fn_0090db88_owner::fn_0090db88_owner()
{
	m_00 = 0;
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
	m_14 = 0;
	m_18 = -1;
	m_1c = 0;
	m_20 = 0;
}

// FUNCTION: STARFLEETOP 0x00469a84
// FUNCTION: STARFLEETOP 0x00469a78
// FUNCTION: STARFLEETOP 0x00469a6e
tTigerQ3Glue g_0090db70;

// HYPOTHESIS: a global string at 0x0090db48; its name is not known.
// FUNCTION: STARFLEETOP 0x00469aae
// FUNCTION: STARFLEETOP 0x00469aa2
// FUNCTION: STARFLEETOP 0x00469a98
tString g_0090db48;

// Reads the command line's network options.
// FUNCTION: STARFLEETOP 0x00469ab8
bool fn_00469ab8(tString *a)
{
	if (a->mStrLen() == 0)
		return false;

	tString line(*a);
	tString unused;

	if (line.find("-Host", 0) >= 0)
		gNetControl.fn_0043452d();
	else
	{
		long at = line.find("-Client", 0);
		if (at >= 0)
		{
			at += strlen("-Client");
			tString address = line.substr(at + 1, at + strlen("-Client") + 1);
			gNetControl.fn_0043454b(address);
		}
	}
	if (line.find("-DontTerminate", 0) < 0)
		gNetControl.fn_0043453c();
	return false;
}

// HYPOTHESIS: a global list at 0x0090db38; its name is not known. Its guarded destructor shows a
// static member.
// FUNCTION: STARFLEETOP 0x00469bef
// FUNCTION: STARFLEETOP 0x00469be3
// FUNCTION: STARFLEETOP 0x00469bbd
std::list<int> g_0090db38_Owner::g_0090db38;

#include "unsorted/fn_00469c0a_owner.h"
#include "unsorted/tObject_0040ce21.h"

// FUNCTION: STARFLEETOP 0x00469c0a
bool fn_00469c0a_owner::fn_00469c0a(int *ev)
{
	// MATCH-ONLY: a static that is never built; the original tests bit 1 of the guard byte for
	// the one below, so an earlier static was declared here.
	if (0)
	{
		static tObject_0040ce21 unused("");
	}
	static tObject_0040ce21 report("State of the onion address.");
	if (m_408 < 31)
	{
		m_408++;
		m_queue[m_404] = *(c_0046aa10_message *)ev;
		if (++m_404 >= 32)
			m_404 = 0;
		return true;
	}
	return false;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00469c83 _$E32

// FUNCTION: STARFLEETOP 0x00469c84
bool fn_00469c0a_owner::fn_00469c84(c_0046aa10_message *msg)
{
	if (m_408 != 0)
	{
		m_408--;
		*msg = m_queue[m_400];
		if (++m_400 >= 32)
			m_400 = 0;
		return true;
	}
	msg->id = 0;
	return false;
}
