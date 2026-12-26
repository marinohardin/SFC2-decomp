//	nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h
//
//	The single-player database the async database procedures run against (RTTI; vftable
//	0x007b2954, 66 slots). The constructor 0x0056bfa8 calls tAsyncDatabase's constructor
//	(0x0057444c) and the destructor 0x0056c143 its destructor (0x00574471), so tAsyncDatabase
//	is the base; its own vftable 0x007b2d30 has the destructor and 65 pure slots.
//
#if !defined( nAsyncDatabaseProcedure__tAsyncDatabaseSingle_h )
#define nAsyncDatabaseProcedure__tAsyncDatabaseSingle_h

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/nAsyncDatabaseProcedure__tAsyncDatabase.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tNewsStory.h"

#include "Common/Database/Query.h"

class tAuctionItem;
class tBattles;
class tCampaignInfo;
class tMetaMapDesc;
class tMetaMapHex;
class tNotify;
class tPoliticalTensionMatrix;
class tPreparedMissions;
class tServCharacter;
class tShip;
class tTurn;

// The database held at +4 is an nDatabase::tDatabase (the manager's slot 11 returns it,
// 0x0056bfa8); its virtual slots are tDatabase's. The functions below are instances of its
// member templates (the exe's assertions name Database.h), which Common/Database/Database.h
// does not declare yet; this stand-in holds them until it does.
class fn_0056c414_Database : public nDatabase::tDatabase
{
public:
	// 0x0056ef05, the tTurn query, is declared in unsorted/fn_0056ef05_owner.h.
	void fn_0056f05f( nDatabase::tQuery<tServCharacter>& query, std::vector<tServCharacter>* result, bool lock );
	void fn_0056f19b( nDatabase::tQuery<tServCharacter>& query, std::vector<tServCharacter>* result );
	void fn_0056f2a4( nDatabase::tQuery<tShip>& query, std::vector<tShip>* result, bool lock );
	void fn_0056f3e0( nDatabase::tQuery<tShip>& query, std::vector<tShip>* result );
	void fn_0056f4df( nDatabase::tQuery<tAuctionItem>& query, std::vector<tAuctionItem>* result, bool lock );
	void fn_0056f61b( nDatabase::tQuery<tAuctionItem>& query, std::vector<tAuctionItem>* result );
	void fn_0056f703( nDatabase::tQuery<tMetaMapHex>& query, std::vector<tMetaMapHex>* result, bool lock );
	void fn_0056f83f( nDatabase::tQuery<tMetaMapHex>& query, std::vector<tMetaMapHex>* result );
	void fn_0056f909( const nDatabase::tID& id, tMetaMapHex* hex );
	void fn_0056f961( const nDatabase::tID& id, tShip* ship );
	void fn_0056f9d7( nDatabase::tQuery<tMetaMapDesc>& query, std::vector<tMetaMapDesc>* result, bool lock );
	void fn_0056fb13( nDatabase::tQuery<tMetaMapDesc>& query, std::vector<tMetaMapDesc>* result );
	void fn_0056fbf5( nDatabase::tQuery<tPoliticalTensionMatrix>& query, std::vector<tPoliticalTensionMatrix>* result );
	void fn_0056fcd7( nDatabase::tQuery<tCampaignInfo>& query, std::vector<tCampaignInfo>* result, bool lock );
	void fn_0056fe13( nDatabase::tQuery<tCampaignInfo>& query, std::vector<tCampaignInfo>* result );
	void fn_0056fefb( nDatabase::tQuery<tNotify>& query, std::vector<tNotify>* result );
	void fn_0056ffe3( nDatabase::tQuery<tNewsStory>& query, std::vector<tNewsStory>* result );
	void fn_0057013d( nDatabase::tQuery<tNewsStory>& query, std::vector<tNewsStory>* result, bool lock );
	void fn_00570372( nDatabase::tQuery<tPreparedMissions>& query, std::vector<tPreparedMissions>* result, bool lock );
	void fn_005704ae( nDatabase::tQuery<tPreparedMissions>& query, std::vector<tPreparedMissions>* result );
	void fn_00570578( tServCharacter* character, tServCharacter* characterStore );	// HYPOTHESIS: both pointers are characters (assertion texts "character", "characterStore" at 0x0056dbe5).
	void fn_00570618( nDatabase::tQuery<tPoliticalTensionMatrix>& query, std::vector<tPoliticalTensionMatrix>* result, bool lock );
	void fn_00570754( tCampaignInfo* info );
	void fn_005708ca( tServCharacter* character );
	void fn_00570a40( tAuctionItem* item );
	void fn_00570bb6( tPoliticalTensionMatrix* matrix );
	void fn_00570d2c( tMetaMapHex* hex );
	void fn_00570ea2( tMetaMapDesc* description );
	void fn_00571018( tShip* ship );
	void fn_0057118e( tNotify* notify );
	void fn_00571304( tNewsStory* news );
	void fn_0057147a( tPreparedMissions* missions );	// HYPOTHESIS: the record of slot 38, by the pattern of fn_00570754 to fn_00571304.
	void fn_005715f0( const nDatabase::tID& id, nDatabase::tDatabaseObject* object );	// HYPOTHESIS: handed an update's ID and the record; what it does is not known.
};

// Slots 1 to 58 carry the signatures the claimed functions of
// Meta/MetaDatabase/AsyncDatabaseProcedures/Single/AsyncDBSingle.cpp compile to (the symbol
// table's claim rows); slots 59 to 65 are read from their functions (0x0056e792 to
// 0x0056edb9: the arguments from each `ret`, the types from the calls they make). The
// namespace opens on the class's line, the form tools/manifest.py reads as qualifying it.


namespace nAsyncDatabaseProcedure { class tAsyncDatabaseSingle : public tAsyncDatabase
	{
	public:
		tAsyncDatabaseSingle();
		virtual ~tAsyncDatabaseSingle();
		virtual void vfunction2( tCampaignInfo* campaignInfo );
		virtual void vfunction3( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock );
		virtual void vfunction4( std::vector<tServCharacter>* characters );
		virtual void vfunction5( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock );
		virtual void vfunction6( std::vector<nDatabase::tID>* ids, bool flag );
		virtual void vfunction7( std::vector<tServCharacter>* characters );
		virtual void vfunction8( std::vector<tServCharacter>* characters, int lock );
		virtual void vfunction9( std::vector<nDatabase::tID> ids, std::vector<tShip>* ships, int lock );
		virtual void vfunction10( nDatabase::tID characterID, float factor, std::vector<float>* rates, std::map<nDatabase::tID, tAuctionItem>* items );
		virtual void vfunction11( std::vector<nDatabase::tID> ids, std::vector<tAuctionItem>* items, int lock );
		virtual void vfunction12( std::vector<tAuctionItem>* items );
		virtual void vfunction13( tHexPoint point, std::vector<tMetaMapHex>* hexes, int lock );
		virtual void vfunction14( nDatabase::tID id, tServCharacter* character, int lock );
		virtual void vfunction15( nDatabase::tID id, tMetaMapHex* hex, int lock );
		virtual bool vfunction16( nDatabase::tID id, tShip* ship );
		virtual void vfunction17( std::vector<tMetaMapHex>* hexes );
		virtual void vfunction18( std::vector<tMetaMapDesc>* descs, int lock );
		virtual void vfunction19( std::vector<tPoliticalTensionMatrix>* matrices );
		virtual void vfunction20( std::vector<tCampaignInfo>* campaignInfos, int lock );
		virtual void vfunction21( std::vector<tNotify>* notifies );
		virtual void vfunction22( nDatabase::tID id, std::vector<tNewsStory>* stories );
		virtual void vfunction23( const tNewsStory::tDetailTime& time, std::vector<tNewsStory>* stories );
		virtual void vfunction24( nDatabase::tID id, bool byCharacterID, std::vector<tPreparedMissions>* queryResult, int lock );
		virtual void vfunction25( tCampaignInfo* campaignInfo );
		virtual void vfunction26( tServCharacter* character, tServCharacter* characterStore );
		virtual void vfunction27( std::vector<tMetaMapHex>* hexes );
		virtual void vfunction28( std::vector<tPoliticalTensionMatrix>* matrices );
		virtual void vfunction29( tServCharacter* character );
		virtual void vfunction30( tAuctionItem* item );
		virtual void vfunction31( tPoliticalTensionMatrix* matrix );
		virtual void vfunction32( tMetaMapHex* hex );
		virtual void vfunction33( tMetaMapDesc* description );
		virtual void vfunction34( tShip* ship );
		virtual void vfunction35( tCampaignInfo* info );
		virtual void vfunction36( tNotify* notify );
		virtual void vfunction37( tNewsStory* news );
		// HYPOTHESIS: the prepared missions to store (0x00567270 passes a tPreparedMissions*).
		virtual void vfunction38( tPreparedMissions* missions );
		// HYPOTHESIS: the battle to store (0x00574398); the slot holds an empty function (ret 4).
		virtual void vfunction39( tBattles* battle );
		virtual void vfunction40( tAuctionItem item );
		virtual void vfunction41( nDatabase::tDatabaseObjectUpdate update );
		virtual void vfunction42( tServCharacter character );
		virtual void vfunction43( nDatabase::tDatabaseObjectUpdate update );
		virtual void vfunction44( tShip ship );
		virtual void vfunction45( nDatabase::tDatabaseObject* matrix );
		virtual void vfunction46( nDatabase::tDatabaseObject* description );
		virtual void vfunction47( nDatabase::tDatabaseObjectUpdate update );
		virtual void vfunction48( tCampaignInfo* campaignInfo );
		virtual void vfunction49( nDatabase::tDatabaseObject* object );
		virtual void vfunction50( tAuctionItem* item );
		virtual void vfunction51( tServCharacter* character );
		virtual void vfunction52( tShip* ship );
		virtual void vfunction53( long value, long offset, std::vector<nDatabase::tID>* ids );
		virtual void vfunction54( tMetaMapHex* hex );
		virtual void vfunction55( tNewsStory* newsStory );
		virtual void vfunction56( nDatabase::tID id, bool byCharacterID );
		virtual void vfunction57( tAuctionItem* item );
		virtual void vfunction58( tServCharacter* character );
		virtual void vfunction59( tShip* ship );
		// 0x0056e792 and 0x0056e86e: a string by value and the characters (ret 0x14); each
		// queries tQuery<tServCharacter> (vftable 0x007b2a78) through fn_0056f19b on fDatabase.
		virtual void vfunction60( std::string value, std::vector<tServCharacter>* characters );
		virtual void vfunction61( std::string value, std::vector<tServCharacter>* characters );
		// 0x0056e93f walks a map of hexes by their two coordinates (its increment is 0x00485d0b;
		// the tHexPoint is at +8 of the value) and queries the characters at any of them (ret 8).
		// HYPOTHESIS: the map is passed by constant reference.
		virtual void vfunction62( const std::map<std::pair<int, int>, tHexPoint>& points, std::vector<tServCharacter>* characters );
		// HYPOTHESIS: 0x0056ea61 takes one pointer (ret 4), reads five of its fields into a
		// tQuery<tNotify> and returns whether the query found any 0x88-byte tNotify.
		virtual bool vfunction63( tNotify* notify );
		// 0x0056ec23: an ID and a flag by value (ret 0x14), the flag choosing between
		// tPreparedMissions::GetCharacterID and fn_00572b2b; returns a bool (setg).
		virtual bool vfunction64( nDatabase::tID id, bool byCharacterID );
		// 0x0056ed17: an ID by value and a flag (ret 0x14); reads the character through slot 13,
		// sets the flag with fn_00543bdd (QAEX_N) and writes it back through slot 41.
		virtual void vfunction65( nDatabase::tID id, bool value );
		// 0x0056edb9: three strings by value (ret 0x30), destroyed; returns false.
		virtual bool vfunction66( std::string first, std::string second, std::string third );

		// 0x0056c1af: creates the database when the manager has none (sets fCreated).
		void fn_0056c1af();

		// +4: the manager's current database (fn_00576475()'s slot 11, 0x0056bfa8 and
		// 0x0056c1af); the queries of AsyncDBSingle.cpp run against it.
		fn_0056c414_Database* fDatabase;
		// +8: the name the database is saved under (0x0056c143 saves it through the manager's
		// slot 5, Save( const std::string& )).
		std::string fField08;
		// +0x18, +0x1c: read from the server settings by tSettings::GetValue (0x0056bfa8);
		// HYPOTHESIS: +0x18 is the save interval in turns (0x0056db2a); +0x1c, when non-zero,
		// makes the destructor save.
		long fField18;
		long fField1C;
		// +0x20: set by fn_0056c1af; the destructor saves only when it is set.
		bool fField20;
	};

};

typedef char nAsyncDatabaseProcedure_tAsyncDatabaseSingle_size_is_0x24[ sizeof( nAsyncDatabaseProcedure::tAsyncDatabaseSingle ) == 0x24 ? 1 : -1 ];

#endif
