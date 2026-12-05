// Unit:      unsorted/tShipSettings.cpp
// HYPOTHESIS: original file unknown; the class name comes from RTTI.
#include "Common/Thread/Optex.h"

tThreadState *fn_005d4c97();

// Only the members the constructor and destructor show are declared.
class tShipSettings
{
public:
	tShipSettings();
	virtual ~tShipSettings();

	// HYPOTHESIS: a lock at +0x4, destroyed by the destructor; the member's name is not recovered.
	tOptex m04;
	// HYPOTHESIS: member names and types are not recovered.
	long m18;
	long m1c;
	float m20;
	long m24;
	long m28;
};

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
