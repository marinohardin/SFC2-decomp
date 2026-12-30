#define INTERLOCKED_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x0071d170 calls the <bool> assignment (0x005d8e25)
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: the stream's members are called, never emitted here
#include "Switch/DataHandler.h"
#include "Switch/Switch.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Log/LogStream.h"
// HYPOTHESIS: 0x00716040 writes an address to a stream, like an operator<<; not recovered.
std::ostream& __cdecl fn_00716040( std::ostream& stream, int32u* address );

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

// MATCH-ONLY: the SDK's smart pointer assignments, defined here because SmartPtr.h only
// declares them; the original inlines them.
template< typename tnPtr >
inline tnPtr* tConstSmartPtr<tnPtr>::operator=( const tnPtr* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject != NULL )
		{
			fObject->Release();
		}

		if( pPtr )
		{
			fObject = const_cast<tnPtr*>( pPtr );
			fObject->AddRef();
		}
		else
		{
			fObject = NULL;
		}
	}

	return fObject;
}

template< typename tnPtr >
inline tnPtr* tSmartPtr<tnPtr>::operator=( tnPtr* pPtr )
{
	return tConstSmartPtr<tnPtr>::operator=( pPtr );
}

// The destructor of f_04 is inlined into ~tDataHandler.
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

// FUNCTION: STARFLEETOP 0x0071c8a0
// FUNCTION: STARFLEETOP 0x0071c8c0
nSwitch::tDataHandler::~tDataHandler()
{
	if( f_58 )
	{
		tSwitch::fn_00713b20()->fn_00713fb0( this );
	}
	delete f_78;
	if( f_b0 != NULL )
	{
		*f_b0 = true;
	}
}

// The object at +0x7c is declared in a header shared with fn_00725000.cpp, whose vector
// insert 0x007255c0 calls the same member.
#include "unsorted/fn_00715500_Object.h"
#include "unsorted/fn_00713f90_owner.h"




// FUNCTION: STARFLEETOP 0x0071d010
void nSwitch::tDataHandler::fn_slot6( int32u arg )
{
	if( fn_slot1() )
	{
		// HYPOTHESIS: the argument is a reference-counted object passed on as a long.
		((tRefCount*)arg)->AddRef();
		tThreadPool::Instance()->QueueWorkItem( f_78, (int32)arg );
	}
	else
	{
		// HYPOTHESIS: the stream and the helper that prints the address are not recovered.
		fn_00716040( nLog::info, (int32u*)&f_7c ) << " received packet " << *(int32*)( arg + 0x50 ) << " while waiting to be deleted" << nLog::report;
	}
}

// FUNCTION: STARFLEETOP 0x0071d090
void nSwitch::tDataHandler::fn_0071d090( int32u arg )
{
	((fn_00715500_Object*)&f_7c)->fn_00715500( arg );
}

// MATCH-ONLY: the <bool> assignment of Thread.h under a name of its own, which 0x0071d0a0 expands.
class fn_0071d0a0_flag : public tInterlockedScalar<bool>
{
public:
	bool fn_set( bool value )
	{
		tResourceGuard::tGuard guard( fResourceGuard );

		return( SetVal( value ) );
	}
};

// HYPOTHESIS: sets the interlocked flag at +0x58, then replaces the smart pointer at +0xac.
// FUNCTION: STARFLEETOP 0x0071d0a0
void nSwitch::tDataHandler::fn_0071d0a0( tConstSmartPtr<tAddress> address )
{
	( (fn_0071d0a0_flag&)f_58 ).fn_set( true );
	fMyAddress = const_cast<tAddress*>( address.Get() );
}

// FUNCTION: STARFLEETOP 0x0071d170
void nSwitch::tDataHandler::fn_0071d170( void )
{
	f_58 = false;
	// The original inlines the smart pointer's assignment: release if set, then clear.
	fMyAddress = NULL;
}

// FUNCTION: STARFLEETOP 0x0071d1a0
tSmartPtr<nSwitch::tAddress> nSwitch::tDataHandler::fn_slot7( void )
{
	// HYPOTHESIS: 0x00713f90 is a member of the switch that takes the name and the handler.
	( (fn_00713f90_owner*)nSwitch::tSwitch::fn_00713b20() )->fn_00713f90( (int)&f_7c, (int)this );
	return fMyAddress;
}

// FUNCTION: STARFLEETOP 0x0071d1f0
tSmartPtr<nSwitch::tAddress> nSwitch::tDataHandler::fn_slot9( void )
{
	return fMyAddress;
}
