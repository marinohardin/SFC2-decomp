// Unit:      unsorted/tInfoCtlrS_005D16FE.cpp
// Functions: 0x005d16fe to 0x005d16fe, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_005d1c63_owner.h"
#include "unsorted/fn_005d1c89_owner.h"
#include "unsorted/tInfoCtlrS.h"

// Inline in the SDK; Optex.h declares it only.
inline tOptex::~tOptex()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}

		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}

		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// The callback constructor is inlined in the constructor below.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>(
	tnMemberClass* pMemberClass, iMemberFunction pMemberFunction )
	: fpMemberClass( pMemberClass ), fpMemberFunction( pMemberFunction )
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d16f2
void fn_005d16f2()
{
	atexit( fn_004bd431 );
}

// MATCH-ONLY: the casts: the first two callbacks are claimed on placeholder classes.
// FUNCTION: STARFLEETOP 0x005d16fe
tInfoCtlrS::tInfoCtlrS() :
	m1ac( new tHeartbeatTimer ),
	m1b4( new tHeartbeatTimer ),
	m1bc( new tHeartbeatTimer )
{
	fn_005d1a5e();

	m1b0 = new tMemberCallback<tInfoCtlrS,int32u>( this,
		reinterpret_cast<void (tInfoCtlrS::*)( int32u )>( &fn_005d1c63_owner::fn_005d1c63 ) );
	m1b8 = new tMemberCallback<tInfoCtlrS,int32u>( this,
		reinterpret_cast<void (tInfoCtlrS::*)( int32u )>( &fn_005d1c89_owner::fn_005d1c89 ) );
	m1c0 = new tMemberCallback<tInfoCtlrS,int32u>( this, fn_005d1c91 );
}
