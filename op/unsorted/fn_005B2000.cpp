// Unit:      unsorted/fn_005B2000.cpp
// Functions: 0x005b2029 to 0x005b26e4, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/MemberCallback.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_005b69e9_element.h"
#include "unsorted/nAsyncMapProcedures__tProcessBattle.h"
#include "unsorted/nAsyncMapProcedures__tProcessMap.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tNotifierAgent.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// HYPOTHESIS: the owner is unknown; it holds a tMetaMapHex at +0x90 and the value set below at +0x1d0.
class fn_005b2029_owner
{
public:
	void fn_005b2029( int param_1, int param_2 );

	char pad00[0x90];
	tMetaMapHex m_90;
	char pad160[0x70];
	int m_1d0;
};

// FUNCTION: STARFLEETOP 0x005b2029
void fn_005b2029_owner::fn_005b2029( int param_1, int param_2 )
{
	m_90.fn_0053a4ae( param_1, param_2 );
	if( m_90.fn_0053a33c() > 0 || m_90.fn_0053a35c() > 0 )
		m_1d0 = param_2;
}

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// MATCH-ONLY: in the functions below tAsyncProcedure::fn_00719490 is folded with
// tThreadPool::GetThreadCount (0x00719490), the name the SDK library gives the address, and the
// response's getter (0x0058c2e1) with tMetaClientMapQueue's; the casts reach the bodies under
// those names.
// FUNCTION: STARFLEETOP 0x005b2066
void nAsyncMapProcedures::tProcessBattle::fn_005b2066()
{
	if( field_1d0 != -1 )
	{
		fn_00719050();

		nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 28 ), false );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
	}
	else
	{
		fn_005b24fc();
	}
}

// HYPOTHESIS: the callback for the characters' answer: asks again, for an update, for those that
// have the flag 0x005433f4 tests and stand on this procedure's hex.
// FUNCTION: STARFLEETOP 0x005b211a
void nAsyncMapProcedures::tProcessBattle::fn_005b211a( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 29 ), false );
		tHexPoint location( field_90.fn_00539f04(), field_90.fn_00539f50() );

		for( std::vector<tServCharacter>::iterator it = ( (std::vector<tServCharacter>*)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() )->begin();
			it != ( (std::vector<tServCharacter>*)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() )->end(); ++it )
		{
			if( it->fn_005433f4() && ( (fn_005b69e9_element&)( (fn_005430ad_owner*)it )->fn_005434b1() ).fn_005b69e9( (int)&location ) )
				( (std::vector<nDatabase::tID>&)request.fn_0055e877() ).push_back( it->GetID() );
		}

		if( request.fn_0055e877().size() != 0 )
		{
			fn_00719050();
			field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x17, &request );
		}
		else
		{
			fn_005b24fc();
		}
	}
	else
	{
		vfunction3();
	}
}

// HYPOTHESIS: the callback for the characters to update: stores the value at +0x1d0 in each and
// writes them back.
// FUNCTION: STARFLEETOP 0x005b22f6
void nAsyncMapProcedures::tProcessBattle::fn_005b22f6( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		for( std::vector<tServCharacter>::iterator it = ( (std::vector<tServCharacter>*)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() )->begin();
			it != ( (std::vector<tServCharacter>*)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() )->end(); ++it )
		{
			( (fn_005430ad_owner*)it )->fn_00543702( field_1d0 );
			( (fn_005430ad_owner*)it )->fn_00543a02( field_1d0 );
		}

		nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 30 ) );
		fn_00719050();
		request.fn_00553ba5( *(std::vector<tServCharacter>*)&( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x18, &request );
	}
	else
	{
		vfunction3();
	}
}

// HYPOTHESIS: the callback for the update's answer: notifies the characters it names, then goes on
// to the empire's status.
// FUNCTION: STARFLEETOP 0x005b2451
void nAsyncMapProcedures::tProcessBattle::fn_005b2451( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
	{
		vfunction3();
	}
	else
	{
		tNotifierAgent agent;
		agent.fn_005cbe50( (const std::vector<nDatabase::tID>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() );
	}

	fn_005b24fc();
}

// HYPOTHESIS: asks the map relay for the status of the first of the two empires that is set; the
// values -1 and 0x17 stand for no empire.
// FUNCTION: STARFLEETOP 0x005b24fc
void nAsyncMapProcedures::tProcessBattle::fn_005b24fc()
{
	if( ( field_1c8 != -1 && field_1c8 != 0x17 ) || ( field_1cc != -1 && field_1cc != 0x17 ) )
	{
		int32 empire = field_1c8;
		if( empire == -1 )
			empire = field_1cc;

		if( empire != -1 )
		{
			nStoredProcedureArguments::tRequestEmpireStatus request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 31 ), empire );
			fn_00719360( 31 );
			nSwitch::tSwitch::fn_00713b20()->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0x1a, &request );
		}
		else
		{
			throw;
		}
	}
	else
	{
		vfunction3();
	}
}

// HYPOTHESIS: keeps the value and asks for the characters again, this time with the flag set.
// FUNCTION: STARFLEETOP 0x005b25de
void nAsyncMapProcedures::tProcessBattle::fn_005b25de( int32 param_1 )
{
	field_1d4 = param_1;

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 32 ), true );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
}

// FUNCTION: STARFLEETOP 0x005b26c0
void fn_005b26c0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005b26cc
void fn_005b26cc()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005b26d8
void fn_005b26d8()
{
	atexit(fn_004bd431);
}

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x005b26e4
nAsyncMapProcedures::tProcessMap::tProcessMap( void* relay ) :
	field_44( relay )
{
	fn_00718f10( 4, new tMemberCallback<tProcessMap,const nDataStore::tBuffer*>( this, fn_005b2773 ) );
	fn_00719050();
}
