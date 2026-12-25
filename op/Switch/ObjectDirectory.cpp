// Unit:      Switch/ObjectDirectory.cpp
// Functions: 0x00728120 to 0x0072a2f0, 22 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "Switch/ObjectDirectory.h"
#include "Common/Exceptions/Validate.h"

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// MATCH-ONLY: the smart pointer assignment from a plain pointer, which the original inlines;
// SmartPtr.h only declares it.
template<>
inline nSwitch::tAddress* tSmartPtr<nSwitch::tAddress>::operator=( nSwitch::tAddress* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
			fObject->Release();
		if( pPtr )
		{
			fObject = pPtr;
			fObject->AddRef();
		}
		else
			fObject = NULL;
	}
	return fObject;
}

namespace nSwitch
{
// FUNCTION: STARFLEETOP 0x007284f0
void tObjectDirectory::fn_slot13( void )
{
	f_e0 = (tAddress*)NULL;
	fn_slot11( -1 );
}

// FUNCTION: STARFLEETOP 0x007296a0
void tObjectDirectory::fn_slot20( void )
{
	fn_slot31();
	f_144 = false;
	fn_slot31();
}

// FUNCTION: STARFLEETOP 0x0072a2c0
tSmartPtr<nSwitch::tAddress> tObjectDirectory::fn_slot24( void )
{
	return f_e0;
}

// MATCH-ONLY: validate( false ) written out with the original's path and line, as other units do.
// FUNCTION: STARFLEETOP 0x0072a2f0
void tObjectDirectory::fn_slot5( int32u arg1, int32u arg2 )
{
	nException::tValidationFailed failed( "false", "F:\\Projects\\Taldren\\Projects\\Switch\\ObjectDirectory.cpp", 635 );
	failed.ReportException();
}
}
