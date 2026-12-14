// Unit:      unsorted/fn_00598AED.cpp
// Functions: 0x00598aed to 0x00598b10, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICharacterParameters.h"

// The getters belong to tAICharacterParameters: they read its strength at +0x2c (copied
// through tStrength's copy constructor 0x00529b9e), its longs at +0x50 and +0x54 and its byte
// at +0x59, the offsets its copy constructor 0x00552861 gives.
// The class is in unsorted/tAICharacterParameters.h; empty lines keep the line numbers.

























// FUNCTION: STARFLEETOP 0x00598aed
tStrength tAICharacterParameters::fn_00598aed()
{
	return field_0x2c;
}

// FUNCTION: STARFLEETOP 0x00598b08
long tAICharacterParameters::fn_00598b08()
{
	return field_0x50;
}

// FUNCTION: STARFLEETOP 0x00598b0c
long tAICharacterParameters::fn_00598b0c()
{
	return field_0x54;
}

// FUNCTION: STARFLEETOP 0x00598b10
char tAICharacterParameters::fn_00598b10()
{
	return field_0x59;
}
