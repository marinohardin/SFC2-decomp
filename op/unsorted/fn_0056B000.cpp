// Unit:      unsorted/fn_0056B000.cpp
// Functions: 0x0056b097 to 0x0056bda8, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include <string>
#include <vector>

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Settings.h"
#include "Common/Thread/AccessPointer.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/nStoredProcedureArguments__tCloseBidsRequest.h"
#include "Switch/Switch.h"
#include "Tiger/tstring.h"
#include "unsorted/c_00546278.h"
#include "unsorted/fn_0048350d_Elem.h"
#include "unsorted/fn_00483376_owner.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_0054340c_owner.h"
#include "unsorted/fn_0055139d_owner.h"
#include "unsorted/fn_00556552_owner.h"
#include "unsorted/fn_00556583_owner.h"
#include "unsorted/fn_00556587_owner.h"
#include "unsorted/fn_0056ad13_owner.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/nAsyncDatabaseProcedure__tMakeBid.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAuctionItem.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/tClientCharacter.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tShip.h"
#include "unsorted/tSpecEntry.h"

// MATCH-ONLY: never called; makes VC6 emit the item's implicit assignment (0x005560f7) before
// this unit defines std::string::npos, whose value a later copy would fold.
void fn_005560f7_use( tAuctionItem* to, const tAuctionItem* from )
{
	*to = *from;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0056babd_owner
{
public:
	int fn_0056babd(int a1);
	int fn_0056bb31(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// The library's members this unit calls; they are defined in other units, the item's below.
template<> std::vector<nDatabase::tID>::vector( const std::vector<nDatabase::tID>& x );
template<> std::vector<nDatabase::tID>::~vector();
template<> std::vector<tShip>::~vector();
template<> std::vector<tServCharacter>::~vector();
template<> void std::vector<tServCharacter>::push_back( const tServCharacter& _X );
template<> std::vector<fn_0048350d_Elem>::iterator std::vector<fn_0048350d_Elem>::erase( iterator first, iterator last );
template<> std::vector<tAuctionItem>::iterator std::vector<tAuctionItem>::erase( iterator first, iterator last );

// MATCH-ONLY: the vector's destructor (0x0056ad13) is claimed under a placeholder class; the cast
// calls it by that name. The allocator gives this function's vectors a name of their own, so that
// the unit does not define the destructor of std::vector<tAuctionItem> too.
struct fn_0056b097_Allocator : public std::allocator<tAuctionItem>
{
};
typedef std::vector<tAuctionItem, fn_0056b097_Allocator> fn_0056b097_Vector;
template<> inline fn_0056b097_Vector::~vector()
{
	( (fn_0056ad13_owner*)this )->fn_0056ad13();
}

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the bid request: reads the bidder and the ship, opens an auction
// for the ship when it has none, places the bid, pays the outbid character back, writes what
// changed and answers with the result. The results are 0 for a bid that was placed, 2 for no such
// ship, 3 for no such character, 4 for too little prestige and 5 for too many ships.
// MATCH-ONLY: the character's, the ship's and the request's members are claimed under placeholder
// classes; the casts reach them there. The request's vfunction9 (+0x14, 0x00716950) is folded
// with tString::mStrLen, and the procedure's address (0x00719490) with GetThreadCount.
// FUNCTION: STARFLEETOP 0x0056b097
void tMakeBid::fn_0056b097( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tBidRequest request;
	input >> request;

	fn_00719050();
	int32 result = 1;
	std::vector<nDatabase::tID> characterIDs;
	std::vector<tServCharacter> characters;
	std::vector<tServCharacter> lockedCharacters;
	std::vector<nDatabase::tID> shipIDs;
	std::vector<tShip> ships;
	std::vector<tShip> lockedShips;
	fn_0056b097_Vector items;
	fn_0056b097_Vector lockedItems;
	tAuctionItem* item = NULL;
	tCampaignInfo campaignInfo;
	int32 bidResult = 0;

	long turnsUntilClose;
	fn_005d481f()->GetValue( "Economy/Auction/Ship/TurnsUntilClose", &turnsUntilClose );
	long maximumOwnedShips;
	fn_005d481f()->GetValue( "Economy/Auction/Ship/MaximumOwnedShips", &maximumOwnedShips );

	fpAsyncDatabase->vfunction2( &campaignInfo );
	int32u turn = campaignInfo.m_108.fn_0055f269();
	int32u turnToClose = turn + turnsUntilClose;

	characterIDs.push_back( ( (fn_00556552_owner&)request ).fn_00556552() );
	fpAsyncDatabase->vfunction3( characterIDs, &characters, 0 );
	if( characters.size() == 1 )
	{
		tServCharacter* character = characters.begin();
		lockedCharacters.push_back( *character );
		int shipCount = ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)character )->fn_005434f7() ).size();
		if( (int)( ( (fn_005430ad_owner*)character )->fn_005430f3()->size() + shipCount ) >= maximumOwnedShips
			&& !( (fn_005430ad_owner*)character )->fn_005430fa( ( (fn_0055139d_owner&)request ).fn_0055139d() ) )
		{
			result = 5;
		}
		else
		{
			shipIDs.push_back( ( (fn_0055139d_owner&)request ).fn_0055139d() );
			fpAsyncDatabase->vfunction9( shipIDs, &ships, 0 );
			if( ships.size() == 1 )
			{
				tShip* ship = ships.begin();
				( (fn_00483376_owner*)&lockedShips )->fn_00483376( (int)ship );
				fpAsyncDatabase->vfunction11( shipIDs, (std::vector<tAuctionItem>*)&items, 0 );
				if( items.size() > 0 )
				{
					item = items.begin();
				}
				else
				{
					const std::vector<float>& rates = (const std::vector<float>&)( (tShip&)request ).fn_0055658b();
					int classType = ship->fn_00546292();
					float rate = 1.0f;
					if( classType > -1 && classType < rates.size() )
						rate = rates[classType];
					tAuctionItem newItem( ( (fn_00556587_owner&)request ).fn_00556587() * rate, ship );
					newItem.dc_SetTurnOpened( turn );
					newItem.dc_SetTurnToClose( turnToClose );
					fpAsyncDatabase->vfunction30( &newItem );
					fpAsyncDatabase->vfunction11( shipIDs, (std::vector<tAuctionItem>*)&items, 0 );
					item = items.begin();
				}

				if( item )
				{
					( (fn_0056babd_owner*)&lockedItems )->fn_0056babd( (int)item );
					result = 0;
					int32u cost = item->dc_GetCostOfBid( ( (fn_00556583_owner&)request ).fn_00556583(), character->GetID() );
					int32u bid = item->dc_GetBidForOption( ( (fn_00556583_owner&)request ).fn_00556583(), character->GetID() );
					if( ( (tObject_00543551*)character )->fn_0054a8c8() >= cost )
					{
						nDatabase::tID ownerID;
						int32u ownerBid;
						bidResult = item->dc_PlaceBid( character->GetID(), turn, bid, ownerID, &ownerBid );
						switch( bidResult )
						{
						case 2:
						{
							if( ownerID.IsValid() )
							{
								if( ownerID != character->GetID() )
								{
									std::vector<nDatabase::tID> ownerIDs;
									std::vector<tServCharacter> owners;
									( (fn_005430ad_owner*)character )->fn_0054330e( ship->GetID() );
									ownerIDs.push_back( ownerID );
									fpAsyncDatabase->vfunction3( ownerIDs, &owners, 0 );
									if( owners.size() == 1 )
									{
										tServCharacter* owner = owners.begin();
										( (fn_005430ad_owner*)owner )->fn_005439e4( ( (tObject_00543551*)owner )->fn_0054a8c8() + ownerBid );
										( (fn_005430ad_owner*)owner )->fn_00543357( ship->GetID() );
										fpAsyncDatabase->vfunction42( *owner );
										tNotifierAgent notifier;
										notifier.fn_005cbc97( owner->GetID() );
										notifier.fn_005cbc48( owner->GetID() );
									}
								}
							}
							else
							{
								( (fn_005430ad_owner*)character )->fn_0054330e( ship->GetID() );
								( (c_00546278*)ship )->fn_0054627c( 1 );
								fpAsyncDatabase->vfunction44( *ship );
								std::vector<fn_0048350d_Elem>& locked = (std::vector<fn_0048350d_Elem>&)lockedShips;
								locked.erase( locked.begin(), locked.end() );
							}
							( (fn_005430ad_owner*)character )->fn_005439e4( ( (tObject_00543551*)character )->fn_0054a8c8() - cost );
							fpAsyncDatabase->vfunction40( *item );
							( (std::vector<tAuctionItem>&)lockedItems ).erase( lockedItems.begin(), lockedItems.end() );
							if( turnsUntilClose == 0 )
							{
								m_50.push_back( item->dc_GetItemID() );
								bidResult = 3;
							}
							fpAsyncDatabase->vfunction42( *character );
							tNotifierAgent notifier;
							notifier.fn_005cbc48( character->GetID() );
							std::vector<fn_0054340c_owner>& locked = (std::vector<fn_0054340c_owner>&)lockedCharacters;
							locked.erase( locked.begin(), locked.end() );
							break;
						}
						case 1:
							fpAsyncDatabase->vfunction40( *item );
							( (std::vector<tAuctionItem>&)lockedItems ).erase( lockedItems.begin(), lockedItems.end() );
							break;
						}
					}
					else
					{
						result = 4;
					}
				}
				for( fn_0056b097_Vector::iterator lockedItem = lockedItems.begin(); lockedItem != lockedItems.end(); ++lockedItem )
					fpAsyncDatabase->vfunction57( lockedItem );
			}
			else
			{
				result = 2;
			}
			for( std::vector<tShip>::iterator lockedShip = lockedShips.begin(); lockedShip != lockedShips.end(); ++lockedShip )
				fpAsyncDatabase->vfunction59( lockedShip );
		}
		for( std::vector<tServCharacter>::iterator lockedCharacter = lockedCharacters.begin(); lockedCharacter != lockedCharacters.end(); ++lockedCharacter )
			fpAsyncDatabase->vfunction58( lockedCharacter );
	}
	else
	{
		result = 3;
	}

	nStoredProcedureArguments::tBidRequest::tBidResponse response( (int32)&request, item, ( (fn_00556552_owner&)request ).fn_00556552(), ( (tSpecEntry&)request ).fn_0055657f(), bidResult );
	response.fn_00716310( result );
	field_1c->fn_00714020( request.vfunction8().Get(), ( (tString&)request ).mStrLen(), &response );

	if( m_50.size() != 0 )
	{
		nStoredProcedureArguments::tCloseBidsRequest closeRequest( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x39 ) );
		field_1c->fn_00714020( m_4c.Get(), 0x39, &closeRequest );
	}
	else
	{
		vfunction3();
	}
}

}

// FUNCTION: STARFLEETOP 0x0056babd
int fn_0056babd_owner::fn_0056babd(int a1)
{
	return fn_0056bb31(m_8, 1, a1);
}

void fn_0056bda8(tAuctionItem* _P, const tAuctionItem& _V);

// MATCH-ONLY: the original's construct() for this element is fn_0056bda8; the library's _Construct
// forwards to it.
namespace std { template<> inline void _Construct( tAuctionItem* _P, const tAuctionItem& _V ) { fn_0056bda8( _P, _V ); } }

// HYPOTHESIS: the library's vector range erase for this element, as for 0x0053fd7e.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0056bace
template<>
std::vector< tAuctionItem >::iterator std::vector< tAuctionItem >::erase( iterator first, iterator last )
{
	tAuctionItem *s = std::copy( last, _Last, first );
	_Destroy( s, _Last );
	_Last = s;
	return first;
}

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void fn_0056bace_use( std::vector< tAuctionItem >& v )
{
	tAuctionItem* (std::vector< tAuctionItem >::*range_erase)( tAuctionItem*, tAuctionItem* ) = &std::vector< tAuctionItem >::erase;
	(v.*range_erase)( v.begin(), v.end() );
}

// The library's vector::insert( iterator, size_type, const T& ) for tAuctionItem.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0056bb31
template<> void std::vector< tAuctionItem >::insert( iterator _P, size_type _M, const tAuctionItem& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x0056bb31 is inline, and this makes VC6 emit it.
void fn_0056bb31_use( std::vector< tAuctionItem >* v, const tAuctionItem& value )
{
	void (std::vector< tAuctionItem >::*insert)( tAuctionItem*, unsigned int, const tAuctionItem& ) = &std::vector< tAuctionItem >::insert;
	(v->*insert)( v->end(), 1, value );
}

// HYPOTHESIS: the library allocator's construct() instantiation for tAuctionItem.
// FUNCTION: STARFLEETOP 0x0056bda8
void fn_0056bda8(tAuctionItem* _P, const tAuctionItem& _V)
{
	new ((void*)_P) tAuctionItem(_V);
}
