// Unit:      unsorted/fn_005C6000.cpp
// Functions: 0x005c60e8 to 0x005c64b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/fn_005c6e0f_entry.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/ThreadPool.h"
#include "Common/Timer/HeartbeatTimer.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005c5e5a_owner.h"
#include "unsorted/fn_005c72c4_tree.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncTimeProcedures__tTurnBreak.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tTurnRequest__tTurnResponse.h"
#include "unsorted/tClockRelayS.h"
#include "unsorted/tObject_005d27f1.h"

#include <functional>
#include <memory>
#include <time.h>
#include <sys/timeb.h>

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: inline in the SDK's header; the original expands them here.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() : fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) : tConstSmartPtr<tnPtr>( copy )
{
}

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// The string inserter (unsorted/fn_00404000.cpp) and the clock's accessors (unsorted/fn_005C7EAC.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
std::string __fastcall fn_005c7eb6( tCurrentTime* param_1 );
long __fastcall fn_005c7f5d( tCurrentTime* param_1 );
long __fastcall fn_005c7fb3( char* param_1 );
void __fastcall fn_005c7fc6( char* param_1, int, float param_2 );

// HYPOTHESIS: answers the campaign with its next turn. 0x0058c2e1 is the folded getter of a
// response's member at +0x10, here the campaign, and 0x00719490 is folded with
// tThreadPool::GetThreadCount, the name the SDK library gives the address.
// FUNCTION: STARFLEETOP 0x005c60e8
void nAsyncTimeProcedures::tTurnBreak::fn_005c60e8( const nDataStore::tBuffer* buffer )
{
	typedef nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse tGetter;
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	input >> response;

	fn_00719050();

	// MATCH-ONLY: the original calls 0x005c7fc6 as a member with one stack argument, as in
	// unsorted/fn_005E49E3.cpp.
	union
	{
		void (__fastcall* function)( char*, int, float );
		void (tCurrentTime::*member)( long );
	} setTurn;
	setTurn.function = ::fn_005c7fc6;
	tCurrentTime& time = ( (tCampaignInfo*)( (tGetter&)response ).fn_0058c2e1() )->m_108;
	( time.*setTurn.member )( time.fn_0055f269() + 1 );

	nStoredProcedureArguments::tTurnRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ),
		*(tCampaignInfo*)( (tGetter&)response ).fn_0058c2e1() );
	field_1c->fn_00714020( field_48.Get(), 4, &request );
}

// HYPOTHESIS: the casts: the relay's functions are claimed on fn_005c5e5a_target, and two getters
// are folded with those of other classes; 0x005434d6 gives the relay's text at +0x14c.
// FUNCTION: STARFLEETOP 0x005c61fe
void nAsyncTimeProcedures::tTurnBreak::fn_005c61fe( const nDataStore::tBuffer* buffer )
{
	typedef nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse tGetter;
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tTurnRequest::tTurnResponse response;
	input >> response;

	fn_00719050();

	tCurrentTime& time = ( (tCampaignInfo*)( (tGetter&)response ).fn_0058c2e1() )->m_108;
	( (fn_005c5e5a_target*)field_44 )->fn_005c6e71( time );
	( (fn_005c5e5a_target*)field_44 )->fn_005c6bde();

	// MATCH-ONLY: the original calls 0x005c7eb6 as a member, with the result's address on the
	// stack; its unit writes it as a __fastcall function.
	union
	{
		std::string (__fastcall* function)( tCurrentTime* );
		std::string (tCurrentTime::*member)();
	} getDate;
	getDate.function = ::fn_005c7eb6;

	fn_00404e8a( fn_00404e8a( nLog::info << "Turn " << time.fn_0055f269() << " Year " << fn_005c7f5d( &time ) << " Stardate ", ( time.*getDate.member )() )
		<< " (" << (long)( (fn_005e89fd_layout*)&time )->fn_005e8f25() << " Turns/Year" << " " << fn_005c7fb3( (char*)&time ) << " ms/Turn" << ") Server started: ",
		*(const std::string*)( (fn_005430ad_owner*)field_44 )->fn_005434d6() ) << nLog::report;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63d2
void fn_005c63d2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63de
void fn_005c63de()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63ea
void fn_005c63ea()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the default constructor, of an empty entry.
// FUNCTION: STARFLEETOP 0x005c63f6
fn_005c6e0f_entry::fn_005c6e0f_entry()
{
}

// FUNCTION: STARFLEETOP 0x005c6406
fn_005c6e0f_entry::fn_005c6e0f_entry( const nSwitch::tUniqueName& relay, int32u turns ) :
	name( relay ),
	field_34( turns )
{
	address = nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( name ).Get();
}

// FUNCTION: STARFLEETOP 0x005c6478
bool fn_005c6e0f_entry::fn_005c6478( int32u turn )
{
	return turn % field_34 ? false : true;
}

// FUNCTION: STARFLEETOP 0x005c648c
tSmartPtr<nSwitch::tAddress> fn_005c6e0f_entry::fn_005c648c()
{
	return address;
}

// MATCH-ONLY: the library map's constructor for 0x005c64b0: the allocator, the ordering, then the
// tree's _Init (0x005c7369) under the one symbol it has.
struct fn_005c64b0_map : public fn_005c72c4_tree
{
	fn_005c64b0_map( const std::less<int>& order = std::less<int>(), const std::allocator<int>& allocator = std::allocator<int>() )
	{
		*(std::allocator<int>*)&m00[0] = allocator;
		*(std::less<int>*)&m00[1] = order;
		_Multi = false;
		fn_005c7369();
	}
};

// HYPOTHESIS: the casts: the object 0x005d27f1 returns is tAddressMgr, and the callback
// (0x005c6f5c) is claimed on fn_005c5e5a_target.
// FUNCTION: STARFLEETOP 0x005c64b0
tClockRelayS::tClockRelayS() :
	field_d0( ( (tAddressMgr*)fn_005d27f1() )->fn_005d2d7e() ),
	field_d4( NULL ),
	field_d8( NULL ),
	field_130( new fn_005c64b0_map ),
	field_15c( 0 ),
	field_160( false ),
	field_161( false )
{
	field_dc.fn_005c7a0d();
	field_d4 = (tObject*)new tHeartbeatTimer;
	field_d8 = (tObject*)new tMemberCallback<tClockRelayS,unsigned long>( this,
		reinterpret_cast<void (tClockRelayS::*)( unsigned long )>( &fn_005c5e5a_target::fn_005c6f5c ) );

	struct _timeb now;
	_ftime( &now );
	field_14c = ctime( &now.time );
}
