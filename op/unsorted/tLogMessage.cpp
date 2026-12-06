// Unit:      unsorted/tLogMessage.cpp
// Functions: 0x0060cd2b to 0x0060cd90, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tstring.h"

// HYPOTHESIS: member names are not known; +0x4 and +0x8 behave as the links of a doubly linked
// list (the destructor takes the message out of it).
class tLogMessage
{
public:
	tLogMessage();
	virtual ~tLogMessage();

	tLogMessage *field_04;
	tLogMessage *field_08;
	int field_0C;
	int field_10;
	tString field_14;
};

// The symbol table lists this address as a destructor; the code constructs the object (it sets the
// vftable, constructs field_14 and returns this).
// FUNCTION: STARFLEETOP 0x0060cd2b
tLogMessage::tLogMessage()
{
	field_04 = field_08 = 0;
	field_14 = "";
}

// FUNCTION: STARFLEETOP 0x0060cd74
// FUNCTION: STARFLEETOP 0x0060cd90
tLogMessage::~tLogMessage()
{
	if (field_08)
		field_08->field_04 = field_04;
	if (field_04)
		field_04->field_08 = field_08;
}
