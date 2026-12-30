#include "unsorted/tMetaClientPanel.h"
#include "unsorted/fn_0060a54d_class.h"

// MATCH-ONLY: inline in the SDK, as in unsorted/fn_0060583C.cpp; the original sets no unwind
// state before the guard's release, so the compiler knew Leave cannot throw.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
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

// FUNCTION: STARFLEETOP 0x0060757e
// HYPOTHESIS: the object fn_00607d61 returns is the panel manager.
tMetaClientPanel::tMetaClientPanel() :
	field_d0( reinterpret_cast<tPanelMgr*>( fn_00607d61() ) ),
	field_d4( false ),
	field_d5( true )
{
}

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x006075c6
tMetaClientPanel* tMetaClientPanel::scalar_deleting_destructor( unsigned char flags )
{
	this->tMetaClientPanel::~tMetaClientPanel();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x006075e2
tMetaClientPanel::~tMetaClientPanel()
{
	field_b8.Enter();
	field_b8.Leave();
}

// FUNCTION: STARFLEETOP 0x0060762b
void tMetaClientPanel::dc_EnterPanel()
{
	tOptex::tGuard guard( &field_b8 );
	field_d4 = true;
	fn_slot18();
}

// FUNCTION: STARFLEETOP 0x00607676
void tMetaClientPanel::dc_LeavePanel()
{
	tOptex::tGuard guard( &field_b8 );
	field_d4 = false;
	fn_slot19();
}

// FUNCTION: STARFLEETOP 0x006076c1
bool tMetaClientPanel::dc_IsEntered()
{
	return field_d4;
}

// FUNCTION: STARFLEETOP 0x006076c8
bool tMetaClientPanel::dc_IsButtonEnabled()	// passed to dc_EnablePanelButton
{
	return field_d5;
}

// FUNCTION: STARFLEETOP 0x006076cf
void tMetaClientPanel::fn_slot20( bool arg )
{
	field_d5 = arg;
	fn_00607d61()->dc_EnablePanelButton( this, arg );
}

// FUNCTION: STARFLEETOP 0x006076ea
long tMetaClientPanel::fn_slot16( void )
{
	return 600;
}
