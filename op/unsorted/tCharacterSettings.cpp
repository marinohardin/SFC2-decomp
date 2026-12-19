// Unit: unsorted/tCharacterSettings.cpp

#include "unsorted/tCharacterSettings.h"
tThreadState *fn_005d4c97();

// FUNCTION: STARFLEETOP 0x0059b570
tCharacterSettings::tCharacterSettings()
	: field_04(fn_005d4c97()->DefaultThreadObjectUse()),
	  field_18(1),
	  field_148(0x46),
	  field_14c(0x50),
	  field_150(0),
	  field_174(0),
	  field_178(-100)
{
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// FUNCTION: STARFLEETOP 0x0059b747
// FUNCTION: STARFLEETOP 0x0059b763
tCharacterSettings::~tCharacterSettings()
{
	field_04.Enter();
	field_04.Leave();
}
