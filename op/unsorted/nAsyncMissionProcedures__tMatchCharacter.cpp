// Unit:      unsorted/nAsyncMissionProcedures__tMatchCharacter.cpp
// Functions: 0x0057c22a to 0x0057c246, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncMissionProcedures__tMatchCharacter.h"

// MATCH-ONLY: the original's smart pointer member access is inline (SmartPtr.h only declares it).
template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator->() const
{
	return fObject;
}

// FUNCTION: STARFLEETOP 0x0057c22a
// FUNCTION: STARFLEETOP 0x0057c246
nAsyncMissionProcedures::tMatchCharacter::~tMatchCharacter()
{
	if( field_1c4 != -1 && field_1c0 && field_1c0->fn_00717a90() )
		field_1c0->fn_00717d90( field_1c4 );

	if( field_1bc )
	{
		delete field_1bc;
		field_1bc = NULL;
	}
}
