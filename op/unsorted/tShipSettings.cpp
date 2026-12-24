// Unit:      unsorted/tShipSettings.cpp
// HYPOTHESIS: original file unknown; the class name comes from RTTI.
#include "Common/Thread/Optex.h"

tThreadState *fn_005d4c97();

#include "unsorted/tShipSettings.h"
// The class is in the header above; empty lines keep the line numbers.















// FUNCTION: STARFLEETOP 0x0058f8da
tShipSettings::tShipSettings()
	: m04( fn_005d4c97()->DefaultThreadObjectUse() ), m18( 1 ), m1c( -100 ), m20( 0.85f ), m24( 3 ), m28( 11 )
{
}

// FUNCTION: STARFLEETOP 0x0058f928
// FUNCTION: STARFLEETOP 0x0058f944
tShipSettings::~tShipSettings()
{
}
