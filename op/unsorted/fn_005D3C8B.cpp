#include "unsorted/tServerManager.h"
// The class is in the header above.
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d3c7f
void fn_005d3c7f()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d3c8b
tServerManager::tServerInitInfo::tServerInitInfo(const std::string& name, unsigned char done, unsigned char all)
    : field_00(name), field_10(done), field_11(all)
{
}

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/MemberCallback.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "unsorted/fn_00571a58_owner.h"
#include "unsorted/fn_0045e63a_record.h"
#include "unsorted/fn_0090e008_class.h"
#include "unsorted/tServerManager.h"
#include "unsorted/tCharacterWatchdog.h"
#include "unsorted/tChatWatchdog.h"
#include "unsorted/tClockWatchdog.h"
#include "unsorted/tDatabaseWatchdog.h"
#include "unsorted/tDataWatchdog.h"
#include "unsorted/tEconomyWatchdog.h"
#include "unsorted/tInfoWatchdog.h"
#include "unsorted/tMapWatchdog.h"
#include "unsorted/tMessengerWatchdog.h"
#include "unsorted/tMissionMatcherWatchdog.h"
#include "unsorted/tNewsWatchdog.h"
#include "unsorted/tNotifyWatchdog.h"
#include "unsorted/tSecurityWatchdog.h"
#include "unsorted/tShipWatchdog.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Inline functions the SDK's headers declare.
inline void nDataStore::tInput::SetDefaultFlags( iInputFlags newDefaultFlags )
{
	fDefaultInputFlags = newDefaultFlags;
}

inline void nDataStore::tOutput::SetDefaultFlags( iOutputFlags newDefaultFlags )
{
	fDefaultOutputFlags = newDefaultFlags;
}

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

template <class tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{}

template <class tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{}

// MATCH-ONLY: the library's push_back; the linker folded its instances into the one claimed as
// fn_00571a58_owner's (0x00571a69).
template<> inline void std::vector<tServerWatchdog*>::push_back( tServerWatchdog* const& _X )
{
	( (fn_00571a58_owner*)this )->fn_00571a69( (int)&_X );
}

// HYPOTHESIS: the meaning of `record`: the campaign to run, copied, or 0.
// FUNCTION: STARFLEETOP 0x005d3cc3
tServerManager::tServerManager( const fn_0045e63a_record* record )
	: field_14( NULL ), field_18( 0 ), field_1c( false ), field_1d( false )
{
	nDataStore::tInput::SetDefaultFlags( nDataStore::tInput::kDefaultVersion );
	nDataStore::tOutput::SetDefaultFlags( nDataStore::tOutput::kNone );

	// MATCH-ONLY: 0x005d4778 is claimed on fn_0090e008_class, another view of this class.
	field_30 = new tMemberCallback<tServerManager,long>( this,
		reinterpret_cast<void (tServerManager::*)( long )>( &fn_0090e008_class::fn_005d4778 ) );

	long singleThreaded = 0;
	fn_005d481f()->GetValue( "ServerSetup/Settings/SingleThreaded", &singleThreaded );
	if( singleThreaded )
	{
		float delayMultiple = 0.0f;
		long blockSize = 0;
		long packetQueLimit = 0;
		fn_005d481f()->GetValue( "ServerSetup/Settings/DelayMultiple", &delayMultiple );
		fn_005d481f()->GetValue( "ServerSetup/Settings/BlockSize", &blockSize );
		fn_005d481f()->GetValue( "ServerSetup/Settings/PacketQueLimit", &packetQueLimit );
		tThreadPool::Instance()->SetMaxThreads( 1 );
		tThreadPool::Instance()->SetDelayMultiple( delayMultiple );
		tThreadPool::Instance()->SetTimeBlockSize( blockSize );
		tThreadPool::Instance()->SetPacketQueLimit( packetQueLimit );
	}
	else
	{
		tThreadPool::Instance()->SetMaxThreads( tThreadPool::kUnlimitedThreads );
	}

	if( record )
		field_14 = (fn_005d426f_object*)new fn_0045e63a_record( *record );

	std::vector<tServerWatchdog*>& watchdogs = (std::vector<tServerWatchdog*>&)field_04;
	watchdogs.push_back( new tDatabaseWatchdog );
	watchdogs.push_back( new tClockWatchdog );
	watchdogs.push_back( new tDataWatchdog );
	watchdogs.push_back( new tShipWatchdog );
	watchdogs.push_back( new tEconomyWatchdog );
	watchdogs.push_back( new tMapWatchdog );
	watchdogs.push_back( new tNewsWatchdog );
	watchdogs.push_back( new tMissionMatcherWatchdog );
	watchdogs.push_back( new tCharacterWatchdog );
	watchdogs.push_back( new tChatWatchdog );
	watchdogs.push_back( new tNotifyWatchdog );
	watchdogs.push_back( new tMessengerWatchdog );
	watchdogs.push_back( new tSecurityWatchdog );
	watchdogs.push_back( new tInfoWatchdog );
}
