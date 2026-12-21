// Unit:      Switch/RequestWithResponse.cpp
// Functions: 0x007168f0 to 0x007168f0, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Common/Exceptions/Validate.h"

// The original reports this file under its full source path; a #line directive cannot carry it
// (the compiler's listing step fails on a file it cannot open), so the macro names it itself.
#undef validate
#define validate( expr )											\
	if( !(expr) )													\
	{																\
		nException::tValidationFailed failed( #expr, "F:\\Projects\\Taldren\\Projects\\Switch\\RequestWithResponse.cpp", __LINE__ );	\
		failed.ReportException();											\
	}

// MATCH-ONLY: the SDK's smart pointer members, defined here because SmartPtr.h only declares
// them; the original inlines them.
template< typename tnPtr >
inline bool tConstSmartPtr<tnPtr>::IsValid() const
{
	return fObject != NULL;
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// FUNCTION: STARFLEETOP 0x007168f0
tSmartPtr<nSwitch::tAddress> nSwitch::tRequestWithResponse::vfunction8()
{
	tSmartPtr<nSwitch::tAddress> &fReturnID = field_10;
#line 217
	validate( fReturnID.IsValid() );
	return fReturnID;
}
