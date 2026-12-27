// Unit:      unsorted/tControlMgr__tEntityControlCreator.cpp
// Functions: 0x0040fde0 to 0x0040fe13, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tControlMgr__tEntityControlCreator.h"

// FUNCTION: STARFLEETOP 0x0040fde0
tControlMgr::tEntityControlCreator::tEntityControlCreator()
{
	m04 = g_008e07d0;
	g_008e07d0 = this;
}

// The head of the list moves past this object when the object is on the list.
// FUNCTION: STARFLEETOP 0x0040fdf7
// FUNCTION: STARFLEETOP 0x0040fe13
tControlMgr::tEntityControlCreator::~tEntityControlCreator()
{
	for (tEntityControlCreator *p = g_008e07d0; p; p = p->m04)
	{
		if (p == this)
		{
			g_008e07d0 = m04;
			break;
		}
	}
}
