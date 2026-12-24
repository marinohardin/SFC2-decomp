#include "unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h"
// The class is in unsorted/nStoredProcedureArguments__tRequestPostMissionTeamUpdate.h; empty lines keep the line numbers.



























// HYPOTHESIS: the original copies tCompressedPosition inline with only tStreamable's vftable
// between; tCompressedPosition.h's tHexPoint base makes this call tHexPoint's copy constructor.
// FUNCTION: STARFLEETOP 0x0059f653
nStoredProcedureArguments::tRequestPostMissionTeamUpdate::tRequestPostMissionTeamUpdate( const tRequestPostMissionTeamUpdate& copy )
	: nSwitch::tRequestWithResponse( copy ), field_18( copy.field_18 ), field_28( copy.field_28 ), field_2c( copy.field_2c ), field_3c( copy.field_3c ), field_50( copy.field_50 )
{
}

// MATCH-ONLY: the original's smart pointer assignment is inline (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.fObject );
	return *this;
}

// HYPOTHESIS: tRequestWithResponse's assignment; the members and their sizes are that class's.
// FUNCTION: STARFLEETOP 0x0059f6eb
nSwitch::tRequestWithResponse& nSwitch::tRequestWithResponse::operator=( const tRequestWithResponse& copy )
{
	tStreamable::operator=( copy );
	field_0c = copy.field_0c;
	field_10 = copy.field_10;
	field_14 = copy.field_14;
	return *this;
}
