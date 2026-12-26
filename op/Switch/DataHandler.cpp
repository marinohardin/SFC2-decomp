// Unit:      Switch/DataHandler.cpp

#include "Switch/DataHandler.h"
#include "Switch/Switch.h"
#include "Common/Exceptions/Validate.h"

// The unit expands the optex's Leave and the scoped lock's destructor inline.
inline void tOptex::Leave()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else
		{
			--fpSharedInfo->fRecurseCount;
			if( fpSharedInfo->fRecurseCount > 0 )
			{
				::InterlockedDecrement( &fpSharedInfo->fLockCount );
			}
			else
			{
				fpSharedInfo->fThreadId = 0;
				if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
				{
					::SetEvent( fEvent );
				}
			}
		}
	}
}

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Asks the handler to delete itself: at once when no packet is being worked on, otherwise after
// the last one. The flag the argument points to is set by the destructor.
// FUNCTION: STARFLEETOP 0x0071ca10
void nSwitch::tDataHandler::fn_slot0( int32u arg )
{
	tOptex::tGuard guard( &f_04 );
	f_b0 = (bool*)arg;
	if( f_b0 != NULL )
	{
		*f_b0 = false;
	}
	f_38 = true;
	// MATCH-ONLY: validate( fWorkingOnPacketCount >= 0 ), written out for the original's path and
	// line; the text names the member at +0x18, which the header still calls f_18.
	if( !( f_18 >= 0 ) )
	{
		nException::tValidationFailed failed( "fWorkingOnPacketCount >= 0", "F:\\Projects\\Taldren\\Projects\\Switch\\DataHandler.cpp", 72 );
		failed.ReportException();
	}
	if( f_18 == 0 )
	{
		guard.Leave();
		delete this;
	}
	else
	{
		tSwitch::fn_00713b20()->fn_00713fb0( this );
	}
}

// Counts a packet in, unless the handler is waiting to be deleted.
// FUNCTION: STARFLEETOP 0x0071cc20
bool nSwitch::tDataHandler::fn_slot1( void )
{
	tOptex::tGuard guard( &f_04 );
	if( f_38 )
	{
		return false;
	}
	++f_18;
	return true;
}

// Counts a packet out; the last one deletes a handler that is waiting to be deleted.
// FUNCTION: STARFLEETOP 0x0071cdf0
void nSwitch::tDataHandler::fn_slot2( void )
{
	tOptex::tGuard guard( &f_04 );
	f_18--;
	// MATCH-ONLY: validate( fWorkingOnPacketCount >= 0 ), written out as in slot 0.
	if( !( f_18 >= 0 ) )
	{
		nException::tValidationFailed failed( "fWorkingOnPacketCount >= 0", "F:\\Projects\\Taldren\\Projects\\Switch\\DataHandler.cpp", 113 );
		failed.ReportException();
	}
	if( f_18 == 0 && f_38 )
	{
		guard.Leave();
		delete this;
	}
}
