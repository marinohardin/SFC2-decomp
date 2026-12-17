#include "unsorted/nSwitch__tRequestWithResponse.h"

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
