// Unit:      Switch/ObjectDirectory.cpp
// Functions: 0x00728120 to 0x0072a2f0, 22 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

namespace nSwitch
{
// FUNCTION: STARFLEETOP 0x0072a2c0
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot24( void )
{
	return f_e0;
}
}
