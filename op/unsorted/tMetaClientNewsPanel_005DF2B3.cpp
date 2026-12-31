// Unit:      unsorted/tMetaClientNewsPanel_005DF2B3.cpp
// Functions: 0x005df2b3 to 0x005df557, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "Common/Thread/Optex.h"

// MATCH-ONLY: the SDK defines the guard's destructor inline; this unit needs its body to inline it.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. Its out-of-line copy (0x004297fa) is
// claimed in unsorted/tClientCharacter.cpp. The original sets no unwind state before the guard's
// release below, so the compiler knew Leave cannot throw; here that takes the throw().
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

#include "Source/MetaClient/MetaClientNews/MetaClientNewsPanel.h"
#include "Source/MetaClient/MetaClientNews/AsyncClientNewsProcedures/nAsyncClientNewsProcedure__tGetNewsResponse.h"
#include "Source/MetaClient/MetaClientNews/AsyncClientNewsProcedures/nAsyncClientNewsProcedure__tNewsFlash.h"
#include "unsorted/nAsyncClientNewsProcedures__tInitialize.h"

#include "unsorted/tMetaClientNewsCtlrC.h"

// FUNCTION: STARFLEETOP 0x005df2b3
void tMetaClientNewsPanel::fn_005df2b3( const tNewsStory& story )
{
	field_d8->fn_005dd3e8( story );
	field_d8->fn_005dd4bb();
}

#include "unsorted/fn_004D3143.h"

// The panel's name, defined in unsorted/fn_005DE000.cpp.
#include "unsorted/g_00c38af0_Owner.h"

// FUNCTION: STARFLEETOP 0x005df2d0
void tMetaClientNewsPanel::fn_slot18( void )
{
	tOptex::tGuard guard( &field_b8 );
	fn_004d31ed( g_00c38af0_Owner::g_s00c38af0.c_str(), 1, 0, fn_slot17(), fn_slot16() );
	field_d8->fn_005dd61e();
	if( !field_d8->fn_005dd4bb() )
		field_d8->fn_005dd538();
	guard.Leave();
}

void fn_004d3306( long arg1 );

// FUNCTION: STARFLEETOP 0x005df35f
void tMetaClientNewsPanel::fn_slot19( void )
{
	tOptex::tGuard guard( &field_b8 );
	field_d8->fn_005dd92c();
	fn_004d3306( (long) g_00c38af0_Owner::g_s00c38af0.c_str() );
	guard.Leave();
}

// HYPOTHESIS: the IDs are the panel's buttons; the other seven arguments are not read.
// FUNCTION: STARFLEETOP 0x005df3bc
void tMetaClientNewsPanel::fn_slot14( long id, long, long, long, long, long, long, long )
{
	tOptex::tGuard guard( &field_b8 );
	switch( id )
	{
	case 0x10019:
		field_d8->fn_005ddd7e( &id );
		break;
	case 0x10018:
		field_d8->fn_005ddd1d( &id );
		break;
	case 0x10017:
		field_d8->fn_005ddcbb( &id );
		break;
	case 0x10015:
		field_d8->fn_005ddda0( &id );
		break;
	case 0x10014:
		field_d8->fn_005ddd3f( &id );
		break;
	case 0x10013:
		field_d8->fn_005ddcde( &id );
		break;
	}
}

// HYPOTHESIS: the casts name the constructor (0x005dca29) as it is claimed, on placeholder
// classes for the relay (this panel) and for the news controller at +0xd8.
// FUNCTION: STARFLEETOP 0x005df484
void tMetaClientNewsPanel::fn_005df484( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientNewsProcedures::tInitialize( reinterpret_cast< fn_005dcb27_class* >( this ), reinterpret_cast< fn_005dd5a9_class* >( field_d8 ) );
}

// FUNCTION: STARFLEETOP 0x005df4ee
void tMetaClientNewsPanel::fn_005df4ee( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientNewsProcedure::tGetNewsResponse( field_d8 );
}

// FUNCTION: STARFLEETOP 0x005df557
void tMetaClientNewsPanel::fn_005df557( nSwitch::tAsyncProcedure** result )
{
	tOptex::tGuard guard( &field_b8 );
	*result = new nAsyncClientNewsProcedure::tNewsFlash();
}
