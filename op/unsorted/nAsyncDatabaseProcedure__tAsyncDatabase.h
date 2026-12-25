//	nAsyncDatabaseProcedure__tAsyncDatabase.h
//
//	The database the async database procedures run against (RTTI). Its vftable 0x007b2d30 has
//	66 slots: the destructor (scalar deleting destructor 0x00574455) and 65 pure slots
//	(_purecall). The constructor is 0x0057444c and the destructor 0x00574471; the only derived
//	class, tAsyncDatabaseSingle, calls both (0x0056bfa8, 0x0056c143).
//
#if !defined( nAsyncDatabaseProcedure__tAsyncDatabase_h )
#define nAsyncDatabaseProcedure__tAsyncDatabase_h

#pragma once

#include <map>
#include <string>
#include <vector>

#include "Common/Database/DatabaseObjectUpdate.h"
#include "unsorted/tNewsStory.h"

class tAuctionItem;
class tBattles;
class tCampaignInfo;
class tHexPoint;
class tMetaMapDesc;
class tMetaMapHex;
class tNotify;
class tPoliticalTensionMatrix;
class tPreparedMissions;
class tShip;
class tServCharacter;
struct fn_00556ab0_Member;
struct fn_005717f7_vector;

namespace nAsyncDatabaseProcedure
{

	// The slots carry the signatures tAsyncDatabaseSingle defines them with
	// (unsorted/nAsyncDatabaseProcedure__tAsyncDatabaseSingle.h), which agree with the
	// procedures that call them through this class. vfunctionN is slot N - 1.
	class tAsyncDatabase
	{
	public:
		tAsyncDatabase();
		virtual ~tAsyncDatabase();
		virtual void vfunction2( tCampaignInfo* campaignInfo ) = 0;
		// Reads characters by ID (0x00568b2e).
		virtual void vfunction3( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock ) = 0;
		virtual void vfunction4( std::vector<tServCharacter>* characters ) = 0;
		virtual void vfunction5( std::vector<nDatabase::tID> ids, std::vector<tServCharacter>* characters, int lock ) = 0;
		virtual void vfunction6( std::vector<nDatabase::tID>* ids, bool flag ) = 0;
		virtual void vfunction7( std::vector<tServCharacter>* characters ) = 0;
		virtual void vfunction8( std::vector<tServCharacter>* characters, int lock ) = 0;
		// Reads ships by ID (0x005682b2).
		virtual void vfunction9( std::vector<nDatabase::tID> ids, std::vector<tShip>* ships, int lock ) = 0;
		// HYPOTHESIS: reads the ships on auction (0x0056ae26): the request's identifier, float and
		// vector, and the container of the response.
		virtual void vfunction10( nDatabase::tID id, float param_2, fn_005717f7_vector* param_3, fn_00556ab0_Member* ships ) = 0;
		virtual void vfunction11( std::vector<nDatabase::tID> ids, std::vector<tAuctionItem>* items, int lock ) = 0;
		virtual void vfunction12( std::vector<tAuctionItem>* items ) = 0;
		virtual void vfunction13( tHexPoint point, std::vector<tMetaMapHex>* hexes, int lock ) = 0;
		virtual void vfunction14( nDatabase::tID id, tServCharacter* character, int lock ) = 0;
		virtual void vfunction15( nDatabase::tID id, tMetaMapHex* hex, int lock ) = 0;
		virtual bool vfunction16( nDatabase::tID id, tShip* ship ) = 0;
		virtual void vfunction17( std::vector<tMetaMapHex>* hexes ) = 0;
		virtual void vfunction18( std::vector<tMetaMapDesc>* descs, int lock ) = 0;
		virtual void vfunction19( std::vector<tPoliticalTensionMatrix>* matrices ) = 0;
		virtual void vfunction20( std::vector<tCampaignInfo>* campaignInfos, int lock ) = 0;
		virtual void vfunction21( std::vector<tNotify>* notifies ) = 0;
		virtual void vfunction22( nDatabase::tID id, std::vector<tNewsStory>* stories ) = 0;
		virtual void vfunction23( const tNewsStory::tDetailTime& time, std::vector<tNewsStory>* stories ) = 0;
		// Reads prepared missions (0x005676f4).
		virtual void vfunction24( nDatabase::tID id, bool byCharacterID, std::vector<tPreparedMissions>* queryResult, int lock ) = 0;
		virtual void vfunction25( tCampaignInfo* campaignInfo ) = 0;
		virtual void vfunction26( tServCharacter* character, tServCharacter* characterStore ) = 0;
		virtual void vfunction27( std::vector<tMetaMapHex>* hexes ) = 0;
		virtual void vfunction28( std::vector<tPoliticalTensionMatrix>* matrices ) = 0;
		virtual void vfunction29( tServCharacter* character ) = 0;
		virtual void vfunction30( tAuctionItem* item ) = 0;
		virtual void vfunction31( tPoliticalTensionMatrix* matrix ) = 0;
		virtual void vfunction32( tMetaMapHex* hex ) = 0;
		virtual void vfunction33( tMetaMapDesc* description ) = 0;
		virtual void vfunction34( tShip* ship ) = 0;
		virtual void vfunction35( tCampaignInfo* info ) = 0;
		virtual void vfunction36( tNotify* notify ) = 0;
		virtual void vfunction37( tNewsStory* news ) = 0;
		// HYPOTHESIS: stores new prepared missions (0x00567270 passes a tPreparedMissions*).
		virtual void vfunction38( tPreparedMissions* missions ) = 0;
		// HYPOTHESIS: stores the result of a battle (0x00574398 passes the tBattles of its request).
		virtual void vfunction39( tBattles* battle ) = 0;
		virtual void vfunction40( tAuctionItem item ) = 0;
		virtual void vfunction41( nDatabase::tDatabaseObjectUpdate update ) = 0;
		// Writes a character back (0x00569c83), taken by value.
		virtual void vfunction42( tServCharacter character ) = 0;
		virtual void vfunction43( nDatabase::tDatabaseObjectUpdate update ) = 0;
		// Writes a ship back (0x00568b2e), taken by value.
		virtual void vfunction44( tShip ship ) = 0;
		virtual void vfunction45( nDatabase::tDatabaseObject* matrix ) = 0;
		virtual void vfunction46( nDatabase::tDatabaseObject* description ) = 0;
		virtual void vfunction47( nDatabase::tDatabaseObjectUpdate update ) = 0;
		virtual void vfunction48( tCampaignInfo* campaignInfo ) = 0;
		virtual void vfunction49( nDatabase::tDatabaseObject* object ) = 0;
		virtual void vfunction50( tAuctionItem* item ) = 0;
		virtual void vfunction51( tServCharacter* character ) = 0;
		// Kills a ship (0x005682b2).
		virtual void vfunction52( tShip* ship ) = 0;
		virtual void vfunction53( long value, long offset, std::vector<nDatabase::tID>* ids ) = 0;
		virtual void vfunction54( tMetaMapHex* hex ) = 0;
		virtual void vfunction55( tNewsStory* newsStory ) = 0;
		// Removes the prepared missions of a character (0x00567270).
		virtual void vfunction56( nDatabase::tID id, bool byCharacterID ) = 0;
		virtual void vfunction57( tAuctionItem* item ) = 0;
		virtual void vfunction58( tServCharacter* character ) = 0;
		virtual void vfunction59( tShip* ship ) = 0;
		virtual void vfunction60( std::string value, std::vector<tServCharacter>* characters ) = 0;
		virtual void vfunction61( std::string value, std::vector<tServCharacter>* characters ) = 0;
		virtual void vfunction62( const std::map<std::pair<int, int>, tHexPoint>& points, std::vector<tServCharacter>* characters ) = 0;
		virtual bool vfunction63( tNotify* notify ) = 0;
		// Whether prepared missions exist for a character (0x00567270).
		virtual bool vfunction64( nDatabase::tID id, bool byCharacterID ) = 0;
		virtual void vfunction65( nDatabase::tID id, bool value ) = 0;
		virtual bool vfunction66( std::string first, std::string second, std::string third ) = 0;
	};

};

typedef char nAsyncDatabaseProcedure_tAsyncDatabase_size_is_4[ sizeof( nAsyncDatabaseProcedure::tAsyncDatabase ) == 4 ? 1 : -1 ];

#endif
