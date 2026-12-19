// Unit:      Common/Object.cpp
// Functions: 0x006ffb40 to 0x006ffb90, 4 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "Common/Object.h"

// FUNCTION: STARFLEETOP 0x006ffb40
bool tObject::Integrity() const
{
	if( !StartIntegrityCheck() )
	{
		return true;
	}

	bool result = CheckIntegrity();

	EndIntegrityCheck();

	return result;
}

// FUNCTION: STARFLEETOP 0x006ffb70
bool tObject::StartIntegrityCheck() const
{
	if( fCheckingIntegrity )
	{
		return false;
	}

	fCheckingIntegrity = true;

	return true;
}

// FUNCTION: STARFLEETOP 0x006ffb80
void tObject::EndIntegrityCheck() const
{
	fCheckingIntegrity = false;
}

// FUNCTION: STARFLEETOP 0x006ffb90
tIntegrityCheck::tIntegrityCheck( const tObject* object ) :
	fObject( object )
{
	fObject->Integrity();
}
