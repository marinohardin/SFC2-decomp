// Unit:      unsorted/fn_005B07E7.cpp
// Functions: 0x005b07e7 to 0x005b0833, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>

#include "Common/MemberCallback.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the original's smart pointer default constructors and the assignment from another
// smart pointer are inline (SmartPtr.h only declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>& tSmartPtr<tnPtr>::operator=( const tSmartPtr<tnPtr>& copy )
{
	operator=( copy.Get() );
	return *this;
}

// The SDK's template body,which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005b07d1
void fn_005b07d1()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global std::string at 0x00c38828; its name is not known.
// FUNCTION: STARFLEETOP 0x005b0826
// FUNCTION: STARFLEETOP 0x005b081a
// FUNCTION: STARFLEETOP 0x005b07e7
std::string g_00c38828 = "MissionRelayNameC";

// FUNCTION: STARFLEETOP 0x005b0833
nAsyncMapProcedures::tProcessBattle::tProcessBattle( void* relay, void* ctlr ) :
	field_90( false ),
	field_1c0( ctlr ),
	field_1c4( relay ),
	field_1c8( -1 ),
	field_1cc( -1 ),
	field_1d0( -1 ),
	field_1d4( 0 )
{
	fn_00718f10( 23, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b0b1e ) );
	fn_00718f10( 24, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b0c35 ) );
	fn_00718f10( 25, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b0d32 ) );
	fn_00718f10( 26, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, OnGetPoliticalTensionMatrixUpdated ) );
	fn_00718f10( 27, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, OnGetHexUpdated ) );
	fn_00718f10( 28, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b211a ) );
	fn_00718f10( 29, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b22f6 ) );
	fn_00718f10( 30, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b2451 ) );
	fn_00718f10( 31, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b113c ) );
	fn_00718f10( 32, new tMemberCallback<tProcessBattle,const nDataStore::tBuffer*>( this, fn_005b1368 ) );
	field_1d8 = tAddressMgr::Instance()->GetMapRelayAddress();
	fn_00719050();
}
