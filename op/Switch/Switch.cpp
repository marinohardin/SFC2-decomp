// Unit:      Switch/Switch.cpp

#define SWITCH_CREATE_MEMBERS 1
#include "Common/AutoPtr.h"	// before any header that brings in the compiler's own <memory>
#include "Common/Exceptions/Validate.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/g_00c7fd88_Owner.h"

// MATCH-ONLY: the original inlines the smart pointer's copy constructor (SmartPtr.h only declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// FUNCTION: STARFLEETOP 0x00713b20
nSwitch::tSwitch* nSwitch::tSwitch::fn_00713b20()
{
	if( !g_00c7fd88_Owner::fSwitch.get() )
	{
		nException::tValidationFailed failed( "fSwitch.get()", "F:\\Projects\\Taldren\\Projects\\Switch\\Switch.cpp", 112 );
		failed.ReportException();
	}
	return g_00c7fd88_Owner::fSwitch.get();
}

// Makes the one switch as the central one.
// FUNCTION: STARFLEETOP 0x00713b60
void nSwitch::tSwitch::fn_00713b60()
{
	if( !( g_00c7fd88_Owner::fSwitch.get() == NULL ) )
	{
		nException::tValidationFailed failed( "fSwitch.get() == NULL", "F:\\Projects\\Taldren\\Projects\\Switch\\Switch.cpp", 121 );
		failed.ReportException();
	}

	if( g_00c7fd88_Owner::fSwitch.get() == NULL )
	{
		g_00c7fd88_Owner::fSwitch = std::auto_ptr<tSwitch>( new tSwitch );
	}
}

// Makes the one switch as one connected to the central switch.
// HYPOTHESIS: the end of the assertion's text, IsValid(), is spelled as in InterSwitchServer.cpp; the code shows only the test.
// FUNCTION: STARFLEETOP 0x00713c60
void nSwitch::tSwitch::fn_00713c60( tSmartPtr<tInterSwitchConnection> centralSwitchConnection )
{
	if( !( g_00c7fd88_Owner::fSwitch.get() == NULL && centralSwitchConnection.Get() ) )
	{
		nException::tValidationFailed failed( "fSwitch.get() == NULL && centralSwitchConnection.IsValid()", "F:\\Projects\\Taldren\\Projects\\Switch\\Switch.cpp", 148 );
		failed.ReportException();
	}

	if( g_00c7fd88_Owner::fSwitch.get() == NULL )
	{
		g_00c7fd88_Owner::fSwitch = std::auto_ptr<tSwitch>( new tSwitch( centralSwitchConnection ) );
	}
}
