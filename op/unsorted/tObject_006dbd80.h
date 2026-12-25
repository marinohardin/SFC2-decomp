#pragma once

#include <list>

#include "unsorted/tElement_006dbc40.h"

// HYPOTHESIS: as tObject_006dbd20, with the list at +0x18.
class tObject_006dbd80
{
public:
	~tObject_006dbd80();

	char field_0[0x18];
	std::list<tElement_006dbc40> mList;
};
