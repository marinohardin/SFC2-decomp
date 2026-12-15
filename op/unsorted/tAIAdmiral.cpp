#include "unsorted/tAIAdmiral.h"

// FUNCTION: STARFLEETOP 0x0051bf1a
int tAIAdmiral::vfunction18()
{
	return 0x12;
}

// MATCH-ONLY: the original body only runs the member destructors (m_listb8, m_vector98, m_list8c)
// and the tEntity destructor; it is exact (100%) with an empty written body.
// FUNCTION: STARFLEETOP 0x0051bf1e
// MATCH-ONLY: same empty written body; exact (100%).
// FUNCTION: STARFLEETOP 0x0051bf3a
tAIAdmiral::~tAIAdmiral()
{
	// MATCH-ONLY: empty written body; the member destructors are the original's whole body.
}

// FUNCTION: STARFLEETOP 0x0051c5b6
void tAIAdmiral::vfunction3()
{
	if (m_p114 != 0) {
		m_p114->fn_005257b2();
	}
	fn_0051c2a0();
}
