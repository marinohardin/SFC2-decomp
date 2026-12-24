// Unit:      unsorted/fn_0046995A.cpp
// Functions: 0x0046995a to 0x00469c84, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tTigerQ3Glue.h"
#include "unsorted/fn_0090db88_owner.h"
#include "unsorted/tObject_0092deb4.h"
// The class is in unsorted/tTigerQ3Glue.h; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x0046995e
void fn_0090db88_owner::fn_0046995e()
{
	if (!gObject_0092deb4->vfunction57())
		m_1c = 1;
}

// FUNCTION: STARFLEETOP 0x00469a78
// FUNCTION: STARFLEETOP 0x00469a6e
tTigerQ3Glue g_0090db70;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469aae is not defined in a unit yet.
void fn_00469aae();

// FUNCTION: STARFLEETOP 0x00469aa2
void fn_00469aa2()
{
	atexit(fn_00469aae);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469bef is not defined in a unit yet.
void fn_00469bef();

// FUNCTION: STARFLEETOP 0x00469be3
void fn_00469be3()
{
	atexit(fn_00469bef);
}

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
