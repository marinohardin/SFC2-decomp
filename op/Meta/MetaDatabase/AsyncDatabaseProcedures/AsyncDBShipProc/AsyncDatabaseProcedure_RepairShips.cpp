#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_RepairShips.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005686b8_owner.h"













// FUNCTION: STARFLEETOP 0x005686b8
int fn_005686b8_owner::fn_005686b8( int base, int value )
{
	switch( fKind )
	{
	case 0:
		return fn_0056872c( (int8*)( fOffset + base + 0x25 ), *(int8*)( fOffset + base + 0xc ), value );
	case 1:
		return fn_0056882f( base, 10, 0x18, value );
	case 2:
		return fn_0056882f( base, 0, 9, value );
	}
#line 83
	validate( false );
	return value;
}

#line 38
// FUNCTION: STARFLEETOP 0x0056872c
int fn_005686b8_owner::fn_0056872c( int8* curState, int8 kind, unsigned int value )
{
	if( *curState >= 0 && kind >= 0 && *curState <= kind )
	{
		int8 repair;
		switch( m_04 )
		{
		case 0:
			repair = (char)( ( m_08 * 0.01f ) * kind + 0.5f - *curState );
			break;
		case 1:
			if( m_08 < kind )
				repair = m_08 - *curState;
			else
				repair = kind - *curState;
			break;
		default:
#line 133
			validate( false );
			return value;
		}
		if( repair > 0 )
		{
			if( (unsigned int)repair > value )
				repair = (char)value;
			*curState += repair;
			value -= repair;
			if( *curState > kind )
				*curState = kind;
		}
	}
	else
	{
		nLog::error << "Problem repairing ship, CurState = " << *curState << " MaxState = " << kind << nLog::report;
	}
	return value;
}

#line 77
// FUNCTION: STARFLEETOP 0x0056882f
int fn_005686b8_owner::fn_0056882f( int base, char a, char b, int value )
{
	int i = a;
	while( i < b && (unsigned int)value > 0 )
	{
		value = fn_0056872c( (int8*)( i + 0x57 + base ), *(int8*)( i + 0x3e + base ), value );
		i++;
	}
	return value;
}

// HYPOTHESIS: the repair records, one per system of a ship or per group of systems, in the order
// the points are spent (0x00568f29 walks them).
// MATCH-ONLY: the values are a macro because the manifest tool reads a global's definition only
// when its line holds no parenthesis.
#define g_00c38500_VALUE { \
	fn_005686b8_owner( 14, 0, 100 ), \
	fn_005686b8_owner( 0, 1, 6 ), \
	fn_005686b8_owner( 1, 1, 6 ), \
	fn_005686b8_owner( 2, 1, 6 ), \
	fn_005686b8_owner( true, 0, 55 ), \
	fn_005686b8_owner( false, 0, 25 ), \
	fn_005686b8_owner( 6, 0, 100 ), \
	fn_005686b8_owner( 7, 0, 100 ), \
	fn_005686b8_owner( 8, 0, 100 ), \
	fn_005686b8_owner( 0, 1, 10 ), \
	fn_005686b8_owner( 1, 1, 10 ), \
	fn_005686b8_owner( 2, 1, 10 ), \
	fn_005686b8_owner( true, 0, 100 ), \
	fn_005686b8_owner( false, 0, 50 ), \
	fn_005686b8_owner( 21, 0, 100 ), \
	fn_005686b8_owner( 3, 0, 100 ), \
	fn_005686b8_owner( 9, 0, 100 ), \
	fn_005686b8_owner( 4, 0, 100 ), \
	fn_005686b8_owner( 13, 0, 100 ), \
	fn_005686b8_owner( 15, 0, 100 ), \
	fn_005686b8_owner( 16, 0, 100 ), \
	fn_005686b8_owner( 0, 0, 100 ), \
	fn_005686b8_owner( 1, 0, 100 ), \
	fn_005686b8_owner( 2, 0, 100 ), \
	fn_005686b8_owner( false, 0, 100 ), \
	fn_005686b8_owner( 5, 0, 100 ), \
	fn_005686b8_owner( 10, 0, 100 ), \
	fn_005686b8_owner( 11, 0, 100 ), \
	fn_005686b8_owner( 12, 0, 100 ), \
	fn_005686b8_owner( 17, 0, 100 ), \
	fn_005686b8_owner( 18, 0, 100 ), \
	fn_005686b8_owner( 19, 0, 100 ), \
	fn_005686b8_owner( 20, 0, 100 ), \
	fn_005686b8_owner( 23, 0, 100 ), \
	fn_005686b8_owner( 24, 0, 100 ) }
// FUNCTION: STARFLEETOP 0x0056887a
fn_005686b8_owner g_00c38500[35] = g_00c38500_VALUE;

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

using namespace nAsyncDatabaseProcedure;

// The analysis names this address as the destructor; the body is the constructor.
// FUNCTION: STARFLEETOP 0x00568a71
tRepairShips::tRepairShips( tAsyncDatabase* pDB ) : tAsyncDatabaseProcedure( pDB )
{
#line 235
	validate( pDB );
	fn_00718f10( 9, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00568b2e ) );
	fn_00719050();
}

#line 115
// FUNCTION: STARFLEETOP 0x00568b07
// FUNCTION: STARFLEETOP 0x00568b23
tRepairShips::~tRepairShips()
{
}

// The SDK's inline destructor of the reader, expanded into 0x00568b2e as in the original;
// Close itself is called out of line (0x0056027f).
// (DataStoreInput.h defines it.)




// The callback for the request: reads the character and its ships, pays for each repair from the
// character, writes ships and character back (or releases the character) and answers.
// HYPOTHESIS: the names. The rebuilt function is 0x3fb bytes, up to 0x00568f29; the function list
// cuts it at its catch funclet (0x00568df5) and has the rest as 0x00568dfb, so it scores as
// partial. Every byte before the cut agrees.
// FUNCTION: STARFLEETOP 0x00568b2e
void tRepairShips::fn_00568b2e( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tRepairShipsRequest request;
	input >> request;

	fn_00719050();
	tNotifierAgent notifier;
	bool repaired = false;
	std::vector<nDatabase::tID> characterIDs;
	std::vector<nDatabase::tID> shipIDs;
	characterIDs.push_back( request.GetCharacterID() );
	std::vector<tServCharacter> characters;
	std::vector<tShip> ships;
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
#line 279
	validate( characters.size() == 1 );
	// HYPOTHESIS: fn_005430ad_owner is the name unsorted/fn_00543000.cpp gives the character.
	fn_005430ad_owner& character = *(fn_005430ad_owner*)&characters[0];
	validate( character.GetID() == request.GetCharacterID() );

	for( std::vector<nDatabase::tID>::const_iterator id = request.fn_005596e9().begin(); id != request.fn_005596e9().end(); ++id )
	{
		if( character.fn_00543944( *id ) )
			shipIDs.push_back( *id );
	}
	if( shipIDs.size() == 0 )
	{
		vfunction3();
		return;
	}
	fpAsyncDatabase->vfunction9( shipIDs, &ships, 0 );

	try
	{
		for( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ++ship )
		{
			// HYPOTHESIS: tRepairRates, c_00546027 and tObject_00543551 are the names the
			// callees' units give the request, the ship and the character; 0x005596ed takes the
			// ship's ID.
			const nDatabase::tID* shipID = &ship->GetID();
			double rate = ( (tRepairRates*)&request )->GetRepairRate( (fRepairRateIter&)shipID );
			int cost = ( (c_00546027*)&*ship )->fn_0054603d( rate );
			if( cost != 0 )
			{
				int paid = cost;
				if( (unsigned int)( (tObject_00543551*)&character )->fn_0054a8c8() < cost )
					paid = ( (tObject_00543551*)&character )->fn_0054a8c8();
				int maxState;
				int curState;
				( (c_00546027*)&*ship )->fn_00546027( (int)&maxState, (int)&curState );
				fn_00568f29( ship, (int)( ( maxState - curState ) * ( (double)paid / cost ) ) );
				character.fn_005430d3( paid );
				character.fn_0054385d( (fn_0054385d_source*)&*ship );
				repaired = true;
				fpAsyncDatabase->vfunction44( *ship );
				notifier.fn_005cba1f( ship->GetID() );
			}
		}
	}
	catch( ... )
	{
	}

	if( repaired )
	{
		fpAsyncDatabase->vfunction42( (tServCharacter&)character );
		notifier.fn_005cbc48( character.GetID() );
	}
	else
		fpAsyncDatabase->vfunction58( (tServCharacter*)&character );
	nStoredProcedureArguments::tRepairShipsRequest::tRepairShipsResponse response;
	response.fn_00716310( 0 );
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
