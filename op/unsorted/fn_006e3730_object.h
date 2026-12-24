#pragma once

#include "unsorted/fn_006dbc40_Value.h"

// HYPOTHESIS: the deleting destructor, written as a member, of the value 0x006dbc40 destroys.
class fn_006e3730_object : public fn_006dbc40_Value
{
public:
	void* fn_006e3730(unsigned int flags);
};
