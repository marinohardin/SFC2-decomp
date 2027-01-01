#include "Common/Exceptions/Validate.h"
#include "Common/Settings.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Database/Query.h"
#include "unsorted/tCurrentTime.h"
#include "unsorted/tServCharacter.h"
#include "unsorted/tShip.h"
#include "unsorted/tAuctionItem.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tMissionCompleteResults.h"
#include "unsorted/fn_00402fe2_sstream.h"
class tPoliticalTensionMatrix; class tNotify; tSettings* fn_005d481f();	// HYPOTHESIS: fn_005d481f returns the server settings; name not known. RTTI names tPoliticalTensionMatrix and tNotify through nDatabase::tQuery<tPoliticalTensionMatrix> and nDatabase::tQuery<tNotify>. Only the names are needed here.
#include "unsorted/tNewsStory.h"
#include "unsorted/tPreparedMissions.h"
#include "unsorted/tTurn.h"
// The class tTurn is in unsorted/tTurn.h; empty lines keep the line numbers.
#include "unsorted/tMetaMapDesc.h"

#include "unsorted/tCampaignInfo.h"
// 0x0056c414 reads tCampaignInfo's starting date index at +0xb8 (m_b8) and its clock at +0x108
// (m_108); 0x0056e124 builds an update from it and streams it from +8.
#include "unsorted/fn_0056ef05_owner.h"
bool __fastcall fn_005c7eac( char* param_1 );	// defined in unsorted/fn_005C7EAC.cpp
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/fn_004859f4_tree.h"	// the increment of the map vfunction62 walks
#include "unsorted/fn_00571a58_owner.h"	// for AddEval below, the definition of unsorted/fn_00570000.cpp (0x00570317)
//
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h"
// The class and the database it holds are in unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h; empty lines keep the line numbers.

namespace nDatabase { template<> bool tMemberEval<tPreparedMissions, tID, std::equal_to<tID> >::operator()( const tPreparedMissions* value ) const; template<> bool tQuery<tPreparedMissions>::operator()( const tPreparedMissions* value ) const; template<> inline void tQuery<tPreparedMissions>::AddEval( iEvaluator* eval ) { ((fn_00571a58_owner*)&fEvaluators)->fn_00571a69( (int)&eval ); } }	// defined in unsorted/fn_00570000.cpp
#include "unsorted/c_0054628e.h"
struct fn_0056ce15_owner : public c_0054628e, public std::unary_function<int, int> {};	// MATCH-ONLY: two bases give its member pointers the size of tShip's, so that vfunction10 can cast one
#include "unsorted/fn_00557334_map.h"
#include "unsorted/fn_005598e2_tree.h"
template<> void std::map<nDatabase::tID, tAuctionItem>::_Imp::clear();	// 0x005573b7, which the original calls out of line
typedef nDatabase::tMemberEval<tShip, int, std::equal_to<int> > fn_0056ce15_eval;	// HYPOTHESIS: the accessor 0x0054628e is claimed on a placeholder class, so its address is cast
// MATCH-ONLY: leaves no code. Its calls at the end of vfunction10 take shares of VC6's inline budget,
// so that the character query's destructor there stays a call, as in the original, while the ship
// query's is expanded; what used that budget is not recovered.
inline int fn_0056ce15_budget( const int* p ) { return p[0] + p[1] * p[2] + p[3] * p[4]; }


































// FUNCTION: STARFLEETOP 0x0056c414
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction2( tCampaignInfo* campaignInfo )
{
	nDatabase::tQuery<tTurn> query;
	std::vector<tTurn> turns;
	long turn = -1;
	long turnsPerYear;
	long milliSecondsPerTurn;
	long baseYear;
	long startingDate[4];
	reinterpret_cast<fn_0056ef05_owner*>( fDatabase )->fn_0056ef05( query, reinterpret_cast<fn_00571a58_owner*>( &turns ), true );
	int resultSize = turns.size();
#line 139	// A #line before a validate( ... ) gives its assert the line number the original carries; a #line after it restores this file's own numbering.
	validate( resultSize <= 1 );
	if( resultSize > 0 )
	{
		turn = turns[0].fField48;
		fDatabase->RemoveObjectFromDB( (nDatabase::tDatabaseObject*) &turns[0] );	// HYPOTHESIS: tTurn is a database object (0x48-byte base); its base is not declared yet.
	}
	std::vector<tCampaignInfo> campaignInfos;
	vfunction20( &campaignInfos, true );
	tCampaignInfo* DBcampaignInfo = campaignInfos.begin();
#line 154
	validate( DBcampaignInfo );
	if( turn > -1 || !fn_005c7eac( (char*) &DBcampaignInfo->m_108 ) )
	{
		campaignInfos.erase( campaignInfos.begin(), campaignInfos.end() );
		vfunction20( &campaignInfos, false );
		DBcampaignInfo = campaignInfos.begin();
#line 166
		validate( DBcampaignInfo );

		fn_005d481f()->GetValue( "Time/Clock/TurnsPerYear", &turnsPerYear );
		fn_005d481f()->GetValue( "Time/Clock/MilliSecondsPerTurn", &milliSecondsPerTurn );
		fn_005d481f()->GetValue( "Time/Clock/StartingDate/BaseYear", &baseYear );
		for( int i = 0; i < 4; i++ )
		{
			std::stringstream key;
			key << "Time/Clock/StartingDate/" << (long)i;
			fn_005d481f()->GetValue( key.str(), &startingDate[i] );
		}

		if( turn == -1 )
		{
			turn = startingDate[DBcampaignInfo->m_b8] * turnsPerYear;
		}
		DBcampaignInfo->m_108 = tCurrentTime( turn, turnsPerYear, milliSecondsPerTurn, baseYear,
			startingDate[0], startingDate[1], startingDate[2], startingDate[3] );
		vfunction48( DBcampaignInfo );
	}

	*campaignInfo = *DBcampaignInfo;
}
#line 131
// HYPOTHESIS: the parameters' meaning is read from the code: a query that matches any of the
// IDs, run with fn_0056f19b when the flag is set and with fn_0056f05f otherwise.
// FUNCTION: STARFLEETOP 0x0056c7c0
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction3( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock )
{
	std::vector<nDatabase::tEval<tServCharacter>*> evals;
	nDatabase::tQuery<tServCharacter> query( nDatabase::tQuery<tServCharacter>::kOr );
	for( std::vector<nDatabase::tID>::iterator id = ids.begin(); id != ids.end(); id++ )
	{
		nDatabase::tMemberEval<tServCharacter, const nDatabase::tID&, std::equal_to<nDatabase::tID> >* eval =
			new nDatabase::tMemberEval<tServCharacter, const nDatabase::tID&, std::equal_to<nDatabase::tID> >( &tServCharacter::GetID, *id );
		evals.push_back( eval );
		query.AddEval( eval );
	}

	if( lock )
	{
		fDatabase->fn_0056f19b( query, characters );
	}
	else
	{
		fDatabase->fn_0056f05f( query, characters, true );
	}

	for( std::vector<nDatabase::tEval<tServCharacter>*>::iterator i = evals.begin(); i != evals.end(); i++ )
	{
		delete *i;
	}
}

// FUNCTION: STARFLEETOP 0x0056c8d6
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction4( std::vector<tServCharacter>* characters )
{
	nDatabase::tQuery<tServCharacter> query;
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval( &tServCharacter::fn_00543445, true );
	query.AddEval( &eval );
	fDatabase->fn_0056f19b( query, characters );
}

// HYPOTHESIS: reads the characters with vfunction3, keeps those that pass both tests and hands
// the others to vfunction58 when the read did not lock them.
// FUNCTION: STARFLEETOP 0x0056c95c
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction5( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock )
{
	std::vector<tServCharacter> result;
	vfunction3( ids, characters, lock );
	for( std::vector<tServCharacter>::iterator i = characters->begin(); i != characters->end(); i++ )
	{
		if( i->fn_005433dd() && i->fn_0054340c() )
		{
			result.push_back( *i );
		}
		else if( !lock )
		{
			vfunction58( i );
		}
	}
	*characters = result;
}

// HYPOTHESIS: reads every character with vfunction3 and collects the IDs of those that hold a ship
// cache and pass both tests; with the flag set, also of those that fail fn_0054340c.
// MATCH-ONLY: the cast names the folded operator* (0x00604259) by its one symbol.
// FUNCTION: STARFLEETOP 0x0056ca1b
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction6( std::vector<nDatabase::tID>* ids, bool flag )
{
	std::vector<tServCharacter> characters;
	std::vector<nDatabase::tID> allIDs;
	vfunction3( allIDs, &characters, 1 );
	for( std::vector<tServCharacter>::iterator i = characters.begin(); i != characters.end(); i++ )
	{
		bool failed = !i->fn_0054340c();
		if( ( failed && flag ) || ( i->fn_005433dd() && !failed ) )
		{
			if( ( (const std::vector<fn_005419e4_entry>&)*(tAccessPointer<int, int>&)( (fn_005430ad_owner*)i )->fn_005434f7() ).size() > 0 )
			{
				ids->push_back( i->GetID() );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x0056cb3b
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction7( std::vector<tServCharacter>* characters )
{
	nDatabase::tQuery<tServCharacter> query;
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval1( &tServCharacter::fn_005433e8, true );
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval2( &tServCharacter::fn_005433f4, false );
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval3( &tServCharacter::fn_00543400, false );
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval4( &tServCharacter::fn_005433dd, true );
	query.AddEval( &eval1 );
	query.AddEval( &eval2 );
	query.AddEval( &eval3 );
	query.AddEval( &eval4 );
	fDatabase->fn_0056f05f( query, characters, false );
}



// FUNCTION: STARFLEETOP 0x0056cc37
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction8( std::vector<tServCharacter>* characters, int lock )
{
	nDatabase::tQuery<tServCharacter> query;
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval1( &tServCharacter::fn_0054340c, true );
	nDatabase::tMemberEval<tServCharacter, bool, std::equal_to<bool> > eval2( &tServCharacter::fn_005433dd, false );
	query.AddEval( &eval1 );
	query.AddEval( &eval2 );
	if( lock )
	{
		fDatabase->fn_0056f19b( query, characters );
	}
	else
	{
		fDatabase->fn_0056f05f( query, characters, true );
	}
}

// FUNCTION: STARFLEETOP 0x0056ccff
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction9( std::vector<nDatabase::tID> ids, std::vector<tShip>* ships, int lock )
{
	std::vector<nDatabase::tEval<tShip>*> evals;
	nDatabase::tQuery<tShip> query( nDatabase::tQuery<tShip>::kOr );
	for( std::vector<nDatabase::tID>::iterator id = ids.begin(); id != ids.end(); id++ )
	{
		nDatabase::tMemberEval<tShip, const nDatabase::tID&, std::equal_to<nDatabase::tID> >* eval =
			new nDatabase::tMemberEval<tShip, const nDatabase::tID&, std::equal_to<nDatabase::tID> >( &tShip::GetID, *id );
		evals.push_back( eval );
		query.AddEval( eval );
	}

	if( lock )
	{
		fDatabase->fn_0056f3e0( query, ships );
	}
	else
	{
		fDatabase->fn_0056f2a4( query, ships, true );
	}

	for( std::vector<nDatabase::tEval<tShip>*>::iterator i = evals.begin(); i != evals.end(); i++ )
	{
		delete *i;
	}
}

// HYPOTHESIS: the parameters' meaning is read from the code: the unowned ships of a character's
// race are put up for auction, each at its rate times the factor, and their items given back.
// MATCH-ONLY: the casts name the callees by the one symbol each is claimed with.
// FUNCTION: STARFLEETOP 0x0056ce15
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction10( nDatabase::tID characterID, float factor, std::vector<float>* rates, std::map<nDatabase::tID, tAuctionItem>* items )
{
	items->clear();

	std::vector<tServCharacter> characters;
	nDatabase::tQuery<tServCharacter> characterQuery;
	nDatabase::tMemberEval<tServCharacter, const nDatabase::tID&, std::equal_to<nDatabase::tID> > characterEval( &tServCharacter::GetID, characterID );
	characterQuery.AddEval( &characterEval );
	fDatabase->fn_0056f19b( characterQuery, &characters );
	if( characters.size() != 1 )
	{
		return;
	}

	int race = ( (fn_005430ad_owner*)&characters[0] )->fn_005434a3();
	std::vector<tShip> ships;
	nDatabase::tID noID;
	nDatabase::tQuery<tShip> shipQuery;
	fn_0056ce15_eval raceEval( (fn_0056ce15_eval::iAccessor)(int (fn_0056ce15_owner::*)())&c_0054628e::fn_0054628e, race );
	nDatabase::tMemberEval<tShip, const nDatabase::tID&, std::equal_to<nDatabase::tID> > ownerEval( &tShip::fn_0055658b, noID );
	shipQuery.AddEval( &raceEval );
	shipQuery.AddEval( &ownerEval );
	fDatabase->fn_0056f3e0( shipQuery, &ships );
	if( ships.size() == 0 )
	{
		return;
	}

	std::vector<nDatabase::tID> ids;
	std::vector<tAuctionItem> storedItems;
	for( std::vector<tShip>::iterator i = ships.begin(); i != ships.end(); i++ )
	{
		ids.push_back( i->GetID() );
	}
	vfunction11( ids, &storedItems, 1 );
	for( std::vector<tAuctionItem>::iterator item = storedItems.begin(); item != storedItems.end(); item++ )
	{
		( (fn_00557334_map*)items )->dc_GetOrInsertAuctionItem( item->dc_GetItemID() ) = *item;
	}

	for( std::vector<tShip>::iterator ship = ships.begin(); ship != ships.end(); ship++ )
	{
		fn_005598e2_tree::iterator found = ( (fn_005598e2_tree*)items )->fn_0055973a( ship->GetID() );
		if( found == ( (fn_005598e2_tree*)items )->end() )
		{
			int index = ship->fn_00546292();
			float rate = 1.0f;
			if( index > -1 && index < rates->size() )
			{
				rate = (*rates)[index];
			}
			( (fn_00557334_map*)items )->dc_GetOrInsertAuctionItem( ship->GetID() ) = tAuctionItem( rate * factor, ship );
		}
	}
	fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race );
	fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race ); fn_0056ce15_budget( &race );
}

// FUNCTION: STARFLEETOP 0x0056d1b7
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction11( std::vector<nDatabase::tID> ids, std::vector<tAuctionItem>* items, int lock )
{
	std::vector<nDatabase::tEval<tAuctionItem>*> evals;
	nDatabase::tQuery<tAuctionItem> query( nDatabase::tQuery<tAuctionItem>::kOr );
	for( std::vector<nDatabase::tID>::iterator id = ids.begin(); id != ids.end(); id++ )
	{
		nDatabase::tMemberEval<tAuctionItem, const nDatabase::tID&, std::equal_to<nDatabase::tID> >* eval =
			new nDatabase::tMemberEval<tAuctionItem, const nDatabase::tID&, std::equal_to<nDatabase::tID> >( &tAuctionItem::dc_GetItemID, *id );
		evals.push_back( eval );
		query.AddEval( eval );
	}

	if( lock )
	{
		fDatabase->fn_0056f61b( query, items );
	}
	else
	{
		fDatabase->fn_0056f4df( query, items, true );
	}

	for( std::vector<nDatabase::tEval<tAuctionItem>*>::iterator i = evals.begin(); i != evals.end(); i++ )
	{
		delete *i;
	}
}

// FUNCTION: STARFLEETOP 0x0056d2cd
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction12( std::vector<tAuctionItem>* items )
{
	nDatabase::tQuery<tAuctionItem> query;
	fDatabase->fn_0056f4df( query, items, true );
	tCampaignInfo campaignInfo;
	vfunction2( &campaignInfo );
	for( std::vector<tAuctionItem>::iterator i = items->begin(); i != items->end(); )
	{
		if( !i->fn_00545560( campaignInfo.m_108.fn_0055f269() ) )
		{
			vfunction57( i );
			i = items->erase( i );
		}
		else
		{
			i++;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0056d3a0
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction13( tHexPoint point, std::vector<tMetaMapHex>* hexes, int lock )
{
	nDatabase::tQuery<tMetaMapHex> query;
	nDatabase::tMemberEval<tMetaMapHex, long, std::equal_to<long> > eval1( &tMetaMapHex::fn_00539f04, point.fn_0055f269() );
	nDatabase::tMemberEval<tMetaMapHex, long, std::equal_to<long> > eval2( &tMetaMapHex::fn_00539f50, point.fn_005e8f21() );
	query.AddEval( &eval1 );
	query.AddEval( &eval2 );
	if( lock )
	{
		fDatabase->fn_0056f83f( query, hexes );
	}
	else
	{
		fDatabase->fn_0056f703( query, hexes, true );
	}
}

// FUNCTION: STARFLEETOP 0x0056d48d
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction14( nDatabase::tID id, tServCharacter* character, int lock )
{
#line 598
	validate( character );
	std::vector<nDatabase::tID> ids;
	std::vector<tServCharacter> characters;
	ids.push_back( id );
	vfunction3( ids, &characters, lock );
	if( characters.size() == 1 )
	{
		*character = characters[0];
	}
}
#line 419
// HYPOTHESIS: fn_0056f909 reads the hex with that ID; the third argument, unread, is taken to be
// the lock flag of the neighbouring slots.
// FUNCTION: STARFLEETOP 0x0056d573
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction15( nDatabase::tID id, tMetaMapHex* hex, int lock )
{
#line 615
	validate( hex );
	fDatabase->fn_0056f909( id, hex );
}
#line 430
// HYPOTHESIS: fn_0056f961 reads the ship with that ID; the assertion text names it "ship".

// FUNCTION: STARFLEETOP 0x0056d5e0
bool nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction16( nDatabase::tID id, tShip* ship )
{
#line 625
	validate( ship );
	fDatabase->fn_0056f961( id, ship );
	return true;
}
#line 441
// FUNCTION: STARFLEETOP 0x0056d64f
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction17( std::vector<tMetaMapHex>* hexes )
{
#line 636
	validate( hexes );
	nDatabase::tQuery<tMetaMapHex> query;
	fDatabase->fn_0056f83f( query, hexes );
}
#line 450
// FUNCTION: STARFLEETOP 0x0056d6dc
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction18( std::vector<tMetaMapDesc>* descs, int lock )
{
	nDatabase::tQuery<tMetaMapDesc> query;
	if( lock )
	{
		fDatabase->fn_0056fb13( query, descs );
	}
	else
	{
		fDatabase->fn_0056f9d7( query, descs, true );
	}
}

// FUNCTION: STARFLEETOP 0x0056d74e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction19( std::vector<tPoliticalTensionMatrix>* matrices )
{
	nDatabase::tQuery<tPoliticalTensionMatrix> query;
	fDatabase->fn_0056fbf5( query, matrices );
}

// FUNCTION: STARFLEETOP 0x0056d7a8
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction20( std::vector<tCampaignInfo>* campaignInfos, int lock )
{
	nDatabase::tQuery<tCampaignInfo> query;
	if( lock )
	{
		fDatabase->fn_0056fe13( query, campaignInfos );
	}
	else
	{
		fDatabase->fn_0056fcd7( query, campaignInfos, true );
	}
}

// FUNCTION: STARFLEETOP 0x0056d81a
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction21( std::vector<tNotify>* notifies )
{
	nDatabase::tQuery<tNotify> query;
	fDatabase->fn_0056fefb( query, notifies );
}

#include "unsorted/tNewsStory.h"

// FUNCTION: STARFLEETOP 0x0056d874
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction22( nDatabase::tID id, std::vector<tNewsStory>* stories )
{
	nDatabase::tQuery<tNewsStory> query;
	nDatabase::tMemberEval<tNewsStory, const nDatabase::tID&, std::equal_to<nDatabase::tID> > eval( &tNewsStory::fn_00572b2b, id );
	if( id.IsValid() )
	{
		query.AddEval( &eval );
	}
	fDatabase->fn_0056ffe3( query, stories );
}

// FUNCTION: STARFLEETOP 0x0056d91b
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction23( const tNewsStory::tDetailTime& time, std::vector<tNewsStory>* stories )
{
	nDatabase::tQuery<tNewsStory> query;
	nDatabase::tMemberEval<tNewsStory, tNewsStory::tDetailTime, std::less<tNewsStory::tDetailTime> > eval( &tNewsStory::fn_0054745f, time );
	fDatabase->fn_0057013d( query, stories, false );
}

// FUNCTION: STARFLEETOP 0x0056d9cb ??1?$tMemberEval@VtNewsStory@@VtDetailTime@1@U?$less@VtDetailTime@tNewsStory@@@std@@@nDatabase@@QAE@XZ

// FUNCTION: STARFLEETOP 0x0056d9d3
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction24( nDatabase::tID id, bool byCharacterID, std::vector<tPreparedMissions>* queryResult, int lock )
{
	nDatabase::tMemberEval<tPreparedMissions, nDatabase::tID, std::equal_to<nDatabase::tID> > characterEval( &tPreparedMissions::GetCharacterID, id );
	nDatabase::tMemberEval<tPreparedMissions, const nDatabase::tID&, std::equal_to<nDatabase::tID> > idEval( (const nDatabase::tID& (tPreparedMissions::*)() const)&tNewsStory::fn_00572b2b, id );	// MATCH-ONLY: the shared accessor, by the name of its claim
	nDatabase::tQuery<tPreparedMissions> query;
	if( byCharacterID )
	{
		query.AddEval( &characterEval );
	}
	else
	{
		query.AddEval( &idEval );
	}
	if( lock )
	{
		fDatabase->fn_005704ae( query, queryResult );
	}
	else
	{
		fDatabase->fn_00570372( query, queryResult, true );
	}
#line 766
	validate( byCharacterID || ( queryResult->size() <= 1 ) );
}

// FUNCTION: STARFLEETOP 0x0056db22 ??1?$tMemberEval@VtPreparedMissions@@VtID@nDatabase@@U?$equal_to@VtID@nDatabase@@@std@@@nDatabase@@QAE@XZ

#line 540
#include "unsorted/tSFCFileDatabaseMgr.h"

// HYPOTHESIS: reads the campaign record, copies it out and, once the first three calls are past,
// saves the current database every fField18 turns under the name in fField08.
// FUNCTION: STARFLEETOP 0x0056db2a
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction25( tCampaignInfo* campaignInfo )
{
	std::vector<tCampaignInfo> campaignInfos;
	vfunction20( &campaignInfos, false );
	tCampaignInfo* DBcampaignInfo = campaignInfos.begin();
#line 779
	validate( DBcampaignInfo );
	*campaignInfo = *DBcampaignInfo;
	static unsigned int count = 0;	// HYPOTHESIS: a function-local counter; it could be a global.
	if( count >= 3 )
	{
		if( DBcampaignInfo->m_108.fn_0055f269() % fField18 == 0 )
		{
			fn_00576475()->Save( fField08 );
		}
	}
	else
	{
		count++;
	}
}
#line 567
// FUNCTION: STARFLEETOP 0x0056dbe5
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction26( tServCharacter* character, tServCharacter* characterStore )
{
#line 807
	validate( character );
	validate( characterStore );
	fDatabase->fn_00570578( character, characterStore );
}
#line 576
// FUNCTION: STARFLEETOP 0x0056dc5e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction27( std::vector<tMetaMapHex>* hexes )
{
	nDatabase::tQuery<tMetaMapHex> query;
	fDatabase->fn_0056f703( query, hexes, true );
}

// FUNCTION: STARFLEETOP 0x0056dcba
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction28( std::vector<tPoliticalTensionMatrix>* matrices )
{
	nDatabase::tQuery<tPoliticalTensionMatrix> query;
	fDatabase->fn_00570618( query, matrices, true );
}

// HYPOTHESIS: the record type is a guess from the assertion text "info"; fn_00570754 stores it.
// FUNCTION: STARFLEETOP 0x0056dd16
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction35( tCampaignInfo* info )
{
#line 836
	validate( info );
	fDatabase->fn_00570754( info );
}
#line 599
// HYPOTHESIS: the record type is a guess from the assertion text "character"; fn_005708ca stores it.
// FUNCTION: STARFLEETOP 0x0056dd5e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction29( tServCharacter* character )
{
#line 845
	validate( character );
	fDatabase->fn_005708ca( character );
}
#line 608
// HYPOTHESIS: the record type is a guess from the assertion text "item"; fn_00570a40 stores it.
// FUNCTION: STARFLEETOP 0x0056dda6
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction30( tAuctionItem* item )
{
#line 855
	validate( item );
	fDatabase->fn_00570a40( item );
}
#line 618
// HYPOTHESIS: the record type is a guess from the assertion text "matrix"; fn_00570bb6 stores it.
// FUNCTION: STARFLEETOP 0x0056ddee
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction31( tPoliticalTensionMatrix* matrix )
{
#line 865
	validate( matrix );
	fDatabase->fn_00570bb6( matrix );
}
#line 626
// FUNCTION: STARFLEETOP 0x0056de36
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction32( tMetaMapHex* hex )
{
#line 875
	validate( hex );
	fDatabase->fn_00570d2c( hex );
}
#line 634
// HYPOTHESIS: the record type is a guess from the assertion text "description"; fn_00570ea2 stores it.
// FUNCTION: STARFLEETOP 0x0056de7e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction33( tMetaMapDesc* description )
{
#line 885
	validate( description );
	fDatabase->fn_00570ea2( description );
}
#line 644
// HYPOTHESIS: the record type is a guess from the assertion text "ship"; fn_00571018 stores it.
// FUNCTION: STARFLEETOP 0x0056dec6
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction34( tShip* ship )
{
#line 895
	validate( ship );
	fDatabase->fn_00571018( ship );
}
#line 653
// HYPOTHESIS: the record type is a guess from the assertion text "notify"; fn_0057118e stores it.
// FUNCTION: STARFLEETOP 0x0056df0e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction36( tNotify* notify )
{
#line 905
	validate( notify );
	fDatabase->fn_0057118e( notify );
}
#line 662
// HYPOTHESIS: the record type is a guess from the assertion text "news"; fn_00571304 stores it.
// FUNCTION: STARFLEETOP 0x0056df56
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction37( tNewsStory* news )
{
#line 915
	validate( news );
	fDatabase->fn_00571304( news );
}
#line 675
// HYPOTHESIS: the prepared missions (0x00567270 passes them) are passed through unchecked.
// FUNCTION: STARFLEETOP 0x0056df9e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction38( tPreparedMissions* missions )
{
	fDatabase->fn_0057147a( missions );
}
#line 678
// HYPOTHESIS: the item comes by value (ret 0xa8, the item's size) and is written back as an update.
// FUNCTION: STARFLEETOP 0x0056dfad
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction40( tAuctionItem item )
{
	nDatabase::tDatabaseObjectUpdate update( item );
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the character comes by value (its destructor runs at the end) and is written back as an update.
// FUNCTION: STARFLEETOP 0x0056e006
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction42( tServCharacter character )
{
	nDatabase::tDatabaseObjectUpdate update( character );
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the update comes by value (its destructor runs in the function's unwind funclet) and is applied as it is.
// FUNCTION: STARFLEETOP 0x0056e05f
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction41( nDatabase::tDatabaseObjectUpdate update )
{
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the ship comes by value (its destructor runs at the end) and is written back as an update.
// FUNCTION: STARFLEETOP 0x0056e095
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction44( tShip ship )
{
	nDatabase::tDatabaseObjectUpdate update( ship );
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the same body as vfunction41 in another slot; what tells the two apart is not known.
// FUNCTION: STARFLEETOP 0x0056e0ee
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction43( nDatabase::tDatabaseObjectUpdate update )
{
	fDatabase->UpdateObject( update );
}

#include "unsorted/tAddressMgr.h"

// fn_005d27f1 and the object it returns are declared in unsorted/tObject_005d27f1.h.


#include "unsorted/nSwitch__tAddress.h"


#include "Switch/Switch.h"
#include "unsorted/tObject_005d27f1.h"














// HYPOTHESIS: writes the campaign record back and sends it on to the server.
// FUNCTION: STARFLEETOP 0x0056e124
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction48( tCampaignInfo* campaignInfo )
{
	nDatabase::tDatabaseObjectUpdate update( *campaignInfo );
	fDatabase->UpdateObject( update );
	nSwitch::tSwitch::fn_00713b20()->fn_00714020( fn_005d27f1()->fn_005d3679().Get(), 0, campaignInfo );
}

// HYPOTHESIS: the record comes by pointer and is written back as an update; its type is not known.
// FUNCTION: STARFLEETOP 0x0056e1b3
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction49( nDatabase::tDatabaseObject* object )
{
	nDatabase::tDatabaseObjectUpdate update( *object );
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the assertion text names the record "matrix", so it is taken to be a
// tPoliticalTensionMatrix (declared nowhere yet); it is written back as an update and
// fn_005715f0 is then handed the update's ID and the record.
// FUNCTION: STARFLEETOP 0x0056e1fb
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction45( nDatabase::tDatabaseObject* matrix )
{
#line 997
	validate( matrix );
	nDatabase::tDatabaseObjectUpdate update( *matrix );
	fDatabase->UpdateObject( update );
	fDatabase->fn_005715f0( update.GetUpdateID(), matrix );
}
#line 769
// HYPOTHESIS: the assertion text names the record "description", so it is taken to be a
// tMetaMapDesc (declared only inside unsorted/tMetaMapDesc.cpp, so held here as its base);
// it is written back as an update.
// FUNCTION: STARFLEETOP 0x0056e286
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction46( nDatabase::tDatabaseObject* description )
{
#line 1009
	validate( description );
	nDatabase::tDatabaseObjectUpdate update( *description );
	fDatabase->UpdateObject( update );
}
#line 781

// HYPOTHESIS: the same body as vfunction41 and vfunction43 in another slot.
// FUNCTION: STARFLEETOP 0x0056e2fd
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction47( nDatabase::tDatabaseObjectUpdate update )
{
	fDatabase->UpdateObject( update );
}

// HYPOTHESIS: the record type is a guess from the assertion text "item"; it is removed from the database.
// FUNCTION: STARFLEETOP 0x0056e333
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction50( tAuctionItem* item )
{
#line 1028
	validate( item );
	fDatabase->RemoveObjectFromDB( item );
}
#line 798
// HYPOTHESIS: the record type is a guess from the assertion text "character"; it is removed from the database.
// FUNCTION: STARFLEETOP 0x0056e37b
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction51( tServCharacter* character )
{
#line 1038
	validate( character );
	fDatabase->RemoveObjectFromDB( character );
}
#line 807
// HYPOTHESIS: the record type is a guess; it is removed from the database.
// FUNCTION: STARFLEETOP 0x0056e3c3
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction52( tShip* ship )
{
#line 1048
	validate( ship );
	fDatabase->RemoveObjectFromDB( ship );
}
#line 816
// HYPOTHESIS: reads the ships whose flag fn_00546278 is clear, whose fn_0055658b ID is not set
// and whose fn_005462cc value is below the difference of the first two arguments; each one's ID
// goes to the vector and the ship is removed with vfunction52.
// FUNCTION: STARFLEETOP 0x0056e40b
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction53( long value, long offset, std::vector<nDatabase::tID>* ids )
{
	nDatabase::tID noID;
	long limit = value - offset;
	nDatabase::tQuery<tShip> query;
	nDatabase::tMemberEval<tShip, bool, std::equal_to<bool> > eval1( &tShip::fn_00546278, false );
	nDatabase::tMemberEval<tShip, const nDatabase::tID&, std::equal_to<nDatabase::tID> > eval2( &tShip::fn_0055658b, noID );
	nDatabase::tMemberEval<tShip, long, std::less<long> > eval3( &tShip::fn_005462cc, limit );
	query.AddEval( &eval1 );
	query.AddEval( &eval2 );
	query.AddEval( &eval3 );
	std::vector<tShip> ships;
	fDatabase->fn_0056f2a4( query, &ships, false );
	for( std::vector<tShip>::iterator i = ships.begin(); i != ships.end(); i++ )
	{
		ids->push_back( i->GetID() );
		vfunction52( i );
	}
}
#line 840
// HYPOTHESIS: the record type is a guess from the assertion text "hex"; it is removed from the database.
// FUNCTION: STARFLEETOP 0x0056e562
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction54( tMetaMapHex* hex )
{
#line 1090
	validate( hex );
	fDatabase->RemoveObjectFromDB( hex );
}
#line 849
// FUNCTION: STARFLEETOP 0x0056e5aa
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction55( tNewsStory* newsStory )
{
#line 1100
	validate( newsStory );
	fDatabase->RemoveObjectFromDB( newsStory );
}
#line 857
// FUNCTION: STARFLEETOP 0x0056e5f2
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction56( nDatabase::tID id, bool byCharacterID )
{
	std::vector<tPreparedMissions> missions;
	if( id.IsValid() )
	{
#line 1116
		validate_throw( id.IsValid(), nException::tBaseException( "RemovePreparedMissions: Invalid ID", __FILE__, __LINE__ ) );
		vfunction24( id, byCharacterID, &missions, false );
		for( std::vector<tPreparedMissions>::iterator i = missions.begin(); i != missions.end(); i++ )
		{
			fDatabase->RemoveObjectFromDB( i );
		}
	}
}
#line 872
// FUNCTION: STARFLEETOP 0x0056e6ba
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction57( tAuctionItem* item )
{
#line 1132
	validate( item );
	fDatabase->UnLock( item );
}
#line 880
// FUNCTION: STARFLEETOP 0x0056e702
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction58( tServCharacter* character )
{
#line 1142
	validate( character );
	fDatabase->UnLock( character );
}
#line 889
// FUNCTION: STARFLEETOP 0x0056e74a
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction59( tShip* ship )
{
#line 1152
	validate( ship );
	fDatabase->UnLock( ship );
}
#line 902
// The three functions below follow the one above in the exe and use the same instances of the
// character query's vector members as 0x0056c7c0, which only one unit can define.
// HYPOTHESIS: the queries' accessors are tServCharacter's; they are claimed on
// fn_005430ad_owner, the placeholder class unsorted/fn_00543000.cpp gives the same record, so
// their addresses are cast.
typedef nDatabase::tMemberEval<tServCharacter, std::string, std::equal_to<std::string> > fn_0056e792_eval;
typedef nDatabase::tMemberEval<tServCharacter, tHexPoint, std::equal_to<tHexPoint> > fn_0056e93f_eval;

// FUNCTION: STARFLEETOP 0x0056e792
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction60( std::string value, std::vector<tServCharacter>* characters )
{
	nDatabase::tQuery<tServCharacter> query;
	fn_0056e792_eval eval( (fn_0056e792_eval::iAccessor)&fn_005430ad_owner::fn_005433a7, value );
	query.AddEval( &eval );
	fDatabase->fn_0056f19b( query, characters );
}

// FUNCTION: STARFLEETOP 0x0056e86e
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction61( std::string value, std::vector<tServCharacter>* characters )
{
	nDatabase::tQuery<tServCharacter> query;
	fn_0056e792_eval eval( (fn_0056e792_eval::iAccessor)&fn_005430ad_owner::fn_00543459, value );
	query.AddEval( &eval );
	fDatabase->fn_0056f19b( query, characters );
}

// FUNCTION: STARFLEETOP 0x0056e93f
void nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction62( const std::map<std::pair<int, int>, tHexPoint>& points, std::vector<tServCharacter>* characters )
{
	std::vector<nDatabase::tEval<tServCharacter>*> evals;
	nDatabase::tQuery<tServCharacter> query( nDatabase::tQuery<tServCharacter>::kOr );
	for( std::map<std::pair<int, int>, tHexPoint>::const_iterator point = points.begin(); point != points.end(); point++ )
	{
		fn_0056e93f_eval* eval = new fn_0056e93f_eval( (fn_0056e93f_eval::iAccessor)&fn_005430ad_owner::fn_005434b1, (*point).second );
		evals.push_back( eval );
		query.AddEval( eval );
	}

	fDatabase->fn_0056f19b( query, characters );

	for( std::vector<nDatabase::tEval<tServCharacter>*>::iterator i = evals.begin(); i != evals.end(); i++ )
	{
		delete *i;
	}
}

#include "unsorted/tNotify.h"
#include "unsorted/fn_005717f7_owner.h"

// Whether the database holds a notification equal to the argument in all five fields.
// FUNCTION: STARFLEETOP 0x0056ea61
bool nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction63( tNotify* notify )
{
	nDatabase::tQuery<tNotify> query;
	std::vector<tNotify> notifies;
	nDatabase::tMemberEval<tNotify, eNotifyCategory, std::equal_to<eNotifyCategory> > eval1( &tNotify::fn_00547a1c, notify->fn_00547a1c() );
	nDatabase::tMemberEval<tNotify, int8u, std::equal_to<int8u> > eval2( &tNotify::fn_00547a20, notify->fn_00547a20() );
	nDatabase::tMemberEval<tNotify, long, std::equal_to<long> > eval3( &tNotify::fn_00598b08, notify->fn_00598b08() );
	nDatabase::tMemberEval<tNotify, const nSwitch::tUniqueName&, std::equal_to<nSwitch::tUniqueName> > eval4( &tNotify::fn_00547a24, notify->fn_00547a24() );
	nDatabase::tMemberEval<tNotify, unsigned long, std::equal_to<unsigned long> > eval5( &tNotify::fn_00547a28, notify->fn_00547a28() );
	query.AddEval( &eval1 );
	query.AddEval( &eval2 );
	query.AddEval( &eval3 );
	query.AddEval( &eval4 );
	query.AddEval( &eval5 );
	fDatabase->fn_0056fefb( query, &notifies );
	if( notifies.size() > 0 )
	{
		return true;
	}
	else
	{
		return false;
	}
}

// Whether the database holds prepared missions with that ID, or of that character.
// FUNCTION: STARFLEETOP 0x0056ec23
bool nAsyncDatabaseProcedure::tAsyncDatabaseSingle::vfunction64( nDatabase::tID id, bool byCharacterID )
{
	nDatabase::tMemberEval<tPreparedMissions, nDatabase::tID, std::equal_to<nDatabase::tID> > characterEval( &tPreparedMissions::GetCharacterID, id );
	nDatabase::tMemberEval<tPreparedMissions, const nDatabase::tID&, std::equal_to<nDatabase::tID> > idEval( (const nDatabase::tID& (tPreparedMissions::*)() const)&tNewsStory::fn_00572b2b, id );	// MATCH-ONLY: the shared accessor, by the name of its claim
	nDatabase::tQuery<tPreparedMissions> query;
	if( byCharacterID )
	{
		query.AddEval( &characterEval );
	}
	else
	{
		query.AddEval( &idEval );
	}
	return reinterpret_cast<fn_005717f7_owner*>( fDatabase )->fn_005717f7( reinterpret_cast<fn_005717f7_query&>( query ) ) > 0;
}
