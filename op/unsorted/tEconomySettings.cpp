// Unit:      unsorted/tEconomySettings.cpp
// Functions: 0x005a8291 to 0x005a8331, 3 in op/UNITS.tsv

#include "unsorted/tEconomySettings.h"

tThreadState *fn_005d4c97();

// FUNCTION: STARFLEETOP 0x005a8291
tEconomySettings::tEconomySettings()
	: m04( fn_005d4c97()->DefaultThreadObjectUse() ),
	  field_18( 1 ),
	  field_1c( 20 ),
	  field_20( 0 ),
	  field_24( 4 ),
	  field_28( 1 ),
	  field_2c( 3 ),
	  field_30( 10 ),
	  field_34( 0.1f ),
	  field_38( 0.1f ),
	  field_3c( 0.1f ),
	  field_40( 0.1f ),
	  field_44( 0.1f ),
	  field_48( 0.1f ),
	  field_4c( 0.1f ),
	  field_50( 0.1f ),
	  field_54( 0.1f ),
	  field_58( 0.1f ),
	  field_5c( 0.1f ),
	  field_60( 0.1f ),
	  field_64( 0.1f ),
	  field_68( 0.1f )
{
}

// FUNCTION: STARFLEETOP 0x005a8315
// FUNCTION: STARFLEETOP 0x005a8331
tEconomySettings::~tEconomySettings()
{
	// Waits for a thread still holding the lock before it is destroyed.
	m04.Enter();
	m04.Leave();
}
