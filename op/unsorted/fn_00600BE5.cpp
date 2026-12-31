// Unit:      unsorted/fn_00600BE5.cpp
// Functions: 0x00600be5 to 0x00600e47, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00600be5_holder.h"
// The holder's class is in the header above.
#include "unsorted/fn_00600208_string.h"
#include "Tiger/tvectormath.h"
#include "unsorted/g_00c39f40_Owner.h"
#include "unsorted/g_00c39f28_Owner.h"
#include "unsorted/g_00c39f18_Owner.h"
#include "unsorted/g_00c39f08_Owner.h"
#include "unsorted/g_00c39ef8_Owner.h"


// FUNCTION: STARFLEETOP 0x00600be5
fn_00600be5_holder& fn_00600be5_holder::fn_00600be5(fn_00600be5_holder& other) throw()
{
	if (m_ptr != other.m_ptr)
	{
		if (m_owns && m_ptr)
			delete m_ptr;
		m_owns = other.m_owns;
		other.m_owns = false;
		m_ptr = other.m_ptr;
	}
	else if (other.m_owns)
	{
		m_owns = true;
		other.m_owns = false;
	}
	return *this;
}

// FUNCTION: STARFLEETOP 0x00600c26
fn_00600be5_holder::~fn_00600be5_holder()
{
	if (m_owns && m_ptr)
		delete m_ptr;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00600c4f
void fn_00600c4f()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x00600c60
tMatrix g_00c39f50;

// HYPOTHESIS: the global's name is not known.
// FUNCTION: STARFLEETOP 0x00600cbb
// FUNCTION: STARFLEETOP 0x00600caf
// FUNCTION: STARFLEETOP 0x00600c7c
fn_00600208_string g_00c39f40_Owner::g_00c39f40 = "MetaMedals";

// HYPOTHESIS: the global's name is not known.
// FUNCTION: STARFLEETOP 0x00600d21
// FUNCTION: STARFLEETOP 0x00600d15
// FUNCTION: STARFLEETOP 0x00600ce2
fn_00600208_string g_00c39f28_Owner::g_00c39f28 = "Medals";

// HYPOTHESIS: the global's name is not known.
// FUNCTION: STARFLEETOP 0x00600d87
// FUNCTION: STARFLEETOP 0x00600d7b
// FUNCTION: STARFLEETOP 0x00600d48
fn_00600208_string g_00c39f18_Owner::g_00c39f18 = "cRankMedals_";

// HYPOTHESIS: the global's name is not known.
// FUNCTION: STARFLEETOP 0x00600ded
// FUNCTION: STARFLEETOP 0x00600de1
// FUNCTION: STARFLEETOP 0x00600dae
fn_00600208_string g_00c39f08_Owner::g_00c39f08 = "cMissionMedals_";

// HYPOTHESIS: the global's name is not known.
// FUNCTION: STARFLEETOP 0x00600e53
// FUNCTION: STARFLEETOP 0x00600e47
// FUNCTION: STARFLEETOP 0x00600e14
fn_00600208_string g_00c39ef8_Owner::g_00c39ef8 = "cSpecialMedals_";
