//	tSkirmConnector.cpp: tSkirmConnector, a connector (RTTI: base tConnector).
// Unit:      unsorted/tSkirmConnector.cpp
// Functions: 0x00482a34 to 0x00482b17, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "unsorted/tShipSystemMask.h"
#include "Tiger/tstring.h"

// The constructor and the destructor give the five arrays, their element classes and counts, and
// the two members the constructor clears. RTTI names the class; its vftable is 0x0079fa6c.
// HYPOTHESIS: what lies between the arrays is not known, so it is padding here.
class tSkirmConnector : public tConnector
{
public:
	tSkirmConnector();
	virtual ~tSkirmConnector();

	tValueI<tString> field_28[3];
	tValueI<tString> field_e8[3];
	char field_1a8[0x1c0 - 0x1a8];
	tString field_1c0[18];
	char field_490[0x534 - 0x490];
	tShipSystemMask field_534[18];
	tString field_1614[18];
	char field_18e4[0x1940 - 0x18e4];
	// HYPOTHESIS: a dword; its type is not known.
	long field_1940;
	// HYPOTHESIS: a byte; its type is not known.
	bool field_1944;
};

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
