//	tSkirmConnector.cpp: tSkirmConnector, a connector (RTTI: base tConnector).
// Unit:      unsorted/tSkirmConnector.cpp
// Functions: 0x00482a34 to 0x00482b17, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "unsorted/tShipSystemMask.h"
#include "Tiger/tstring.h"

// The class is in unsorted/tSkirmConnector.h; empty lines keep the line numbers.
#include "unsorted/tSkirmConnector.h"





















// FUNCTION: STARFLEETOP 0x00482a34
tSkirmConnector::tSkirmConnector()
	: field_1940( 0 ), field_1944( false )
{
}

// The body is empty in source: the compiler destroys the five arrays and calls ~tConnector
// (0x00671710) from it.
// FUNCTION: STARFLEETOP 0x00482afb
// FUNCTION: STARFLEETOP 0x00482b17
tSkirmConnector::~tSkirmConnector()
{
}
