// Unit:      Switch/InterSwitchServer.cpp

#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_0071e990_class.h"
#include "unsorted/sfcstreams.h"

// MATCH-ONLY: the original inlines the smart pointer's copy constructor (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// Hands the connection to the switch directory, which gives it a switch ID, and takes it off the list.
// HYPOTHESIS: field_08 is the smart pointer to the switch directory; the assertion's text calls it fSwitchDir.
// FUNCTION: STARFLEETOP 0x0071e8a0
void fn_0071e990_class::fn_0071e8a0( tSmartPtr< tRefCount > object )
{
	if( !field_08 )
	{
		nException::tValidationFailed failed( "fSwitchDir.IsValid()", "F:\\Projects\\Taldren\\Projects\\Switch\\InterSwitchServer.cpp", 44 );
		failed.ReportException();
	}

	// MATCH-ONLY: the smart pointer's access is folded with tSFCStream::mGetVersionNumber
	// (0x006d2800), the name the linked program's call has.
	nLog::report( nLog::info << "Connection assigned to switch ID: "
		<< ( (nSwitch::tSwitchDirectory*)( (tSFCStream*)&field_08 )->mGetVersionNumber() )->fn_0071f640( (const tSmartPtr< nSwitch::tInterSwitchConnection >&)object ) );
	fn_0071ea00( object );
}
